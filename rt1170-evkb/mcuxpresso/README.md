# Mongoose NXP MCUXpresso/CMake integration

## Generating a MCUXpresso IDE / CMake-based MCUXpresso VSCode project

Open the MCUXpresso IDE / VSCode extension and create an empty project by clicking
"New Project Wizard". Select the board, specify the project name and destination
folder, then click "Create Project". When prompted, select the `CM7 Core` option.

Copy the `.mex` file to the project folder. Open it with MCUXpresso Config Tools,
then click "Generate Code". This will create a `board` directory with the
generated hardware initialization code.

In the project directory, locate the following files created by default:

```text
clock_config.c
clock_config.h
pin_mux.c
pin_mux.h
```

And replace them with the files from the `board` directory generated earlier.

### Update hardware initialization routine

Update the hardware initialization routine. Open `hardware_init.c` and replace
`BOARD_InitHardware()` with the following code:

```c
void BOARD_InitHardware(void)
{
    BOARD_ConfigMPU();
    BOARD_InitPins();
    BOARD_BootClockRUN();
    BOARD_InitDebugConsole();

    /* Update the core clock */
    SystemCoreClockUpdate();
    SysTick_Config(SystemCoreClock / 1000);

    /* initialize Ethernet and PHY */
    const clock_sys_pll1_config_t sysPll1Config = {
        .pllDiv2En = true,
    };
    CLOCK_InitSysPll1(&sysPll1Config);
    clock_root_config_t rootCfg = {.mux = 4, .div = 10}; /* Generate 50M root clock. */
    CLOCK_SetRootClock(kCLOCK_Root_Enet1, &rootCfg);
    IOMUXC_GPR->GPR4 |= IOMUXC_GPR_GPR4_ENET_REF_CLK_DIR_MASK;
    IOMUXC_GPR->GPR28 &= (~IOMUXC_GPR_GPR28_CACHE_ENET_MASK);
    SDK_DelayAtLeastUs(10000, CLOCK_GetFreq(kCLOCK_CpuClk));
    GPIO_WritePinOutput(GPIO12, 12, 1);
    SDK_DelayAtLeastUs(150000, CLOCK_GetFreq(kCLOCK_CpuClk));
    CLOCK_EnableClock(kCLOCK_Enet);
    NVIC_EnableIRQ(ENET_IRQn);
}
```

Create a folder called `mongoose` and link all Mongoose source files to the ones
found in the desktop root directory.

Additionally, create `mongoose/mongoose_config.h` with the following contents:

```c
#define MG_ARCH MG_ARCH_ARMGCC

#define MG_ENABLE_TCPIP 1
#define MG_ENABLE_DRIVER_IMXRT11 1
#define MG_IO_SIZE 256
#define MG_ENABLE_CUSTOM_MILLIS 1
#define MG_OTA MG_OTA_RT1170
// #define MG_ENABLE_TCPIP_PRINT_DEBUG_STATS 1
#define MG_TCPIP_PHY_ADDR 3
#define MG_DRIVER_MDC_CR 24
#define MG_IRAM __attribute__((noinline, section(".data_RAM2")))
```

### Add Mongoose source files, include paths, stack size, and heap size

If you are using VSCode, update the `CMakeLists.txt` file found in the root directory.

Add the following lines to include the newly created directories and set the stack
and heap sizes:

```cmake
file(GLOB MONGOOSE_SOURCES CONFIGURE_DEPENDS
    RELATIVE ${CMAKE_CURRENT_LIST_DIR}
    "${CMAKE_CURRENT_LIST_DIR}/mongoose/*.c"
)
mcux_add_source(
    SOURCES ${MONGOOSE_SOURCES}
)
mcux_add_include(
    INCLUDES mongoose
)

target_link_options(${MCUX_SDK_PROJECT_NAME} PRIVATE
    -Wl,--defsym=__stack_size__=0x2000
    -Wl,--defsym=__heap_size__=0x1A000
)

target_compile_definitions(${MCUX_SDK_PROJECT_NAME} PRIVATE
    XIP_BOOT_HEADER_ENABLE=1
    XIP_BOOT_HEADER_DCD_ENABLE=1
)
```

If you are using MCUXpresso IDE, add the `mongoose/` folder and source files to the project manually.

Right-click the project and select **New > Folder**, then create a folder named `mongoose`.
Copy the Mongoose source files, such as `mongoose.c` and `mongoose.h`, into this folder.

Next, add the required include paths:

1. Right-click the project and select **Properties**.
2. Go to **C/C++ Build > Settings**.
3. Open **MCU C Compiler > Includes**.
4. Add the path to mongoose folder.

Then update the stack and heap sizes:

1. In the same **Properties** window, go to **C/C++ Build > Settings**.
2. Open **MCU Linker > Miscellaneous**.
3. Add the following linker options:

```text
-Wl,--defsym=__stack_size__=0x2000
-Wl,--defsym=__heap_size__=0x1A000
```

### Inject Mongoose in the main file

Open the main source file containing the `main()` function.

At the top of the file, add:

```c
#include "fsl_debug_console.h"
#include "mongoose_glue.h"
```

Update `SysTick_Handler()`:

```c
uint64_t g_systickCounter;
void SysTick_Handler(void)
{
    g_systickCounter++;
}
```

Before the `main()` function, add:

```c
uint64_t mg_millis(void) {  // Return number of milliseconds since boot
  // handle architectures with non-atomic 64-bit access, see #3041
  uint64_t ticks = g_systickCounter;            // first read
  if (ticks == g_systickCounter) return ticks;  // second read, same value => OK
  return g_systickCounter;                      // changed while reading, read again
}

int _write(int fd, char *ptr, int len) {
  (void) fd, (void) ptr, (void) len;
  if (fd == 1) {
    for (int i = 0; i < len; i++) {
      DbgConsole_Putchar(ptr[i]);
    }
  }
  return -1;
}

void my_get_leds(struct leds *data) {
  data->led1 = GPIO_PinRead(BOARD_INITPINS_LED_GPIO, BOARD_INITPINS_LED_GPIO_PIN) == LOGIC_LED_ON;
}

void my_set_leds(struct leds *data) {
  GPIO_PinWrite(BOARD_INITPINS_LED_GPIO, BOARD_INITPINS_LED_GPIO_PIN, data->led1 ? LOGIC_LED_ON : LOGIC_LED_OFF);
}
```

Replace the `main()` function with the following:

```c
int main(void)
{
    /* Board pin init */
    BOARD_InitHardware();
    MG_INFO(("HAL initialised, starting firmware..."));

    // This function blocks forever. Call it at the end of main(), or in a
    // separate RTOS task. Give that task 8k stack space.
    mongoose_init();
    mongoose_set_http_handlers("leds", my_get_leds, my_set_leds);
    for (;;) {
        mongoose_poll();
    }
}
```

In the VSCode sidebar, in the `MCUXpresso for VSCode` extension, go to `Build Configurations` and make sure the `flexspi_nor_debug` configuration is selected.

Build the firmware. See the [top level README](../../README.md) on how to test it.