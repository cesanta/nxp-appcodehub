# Mongoose NXP MCUXpresso/CMake integration

## Generating a MCUXpresso IDE / CMake-based MCUXpresso VSCode project

Open the MCUXpresso IDE / VSCode extension and create an empty project by clicking
"New Project Wizard". Select the board, specify the project name and destination
folder, then click "Create Project".

Copy the `.mex` file to the project folder. Open it with MCUXpresso Config Tools,
then click "Generate Code". This will create a `board` directory with the
generated hardware initialization code.

From the project root folder, locate following files created by default:

```text
clock_config.c
clock_config.h
pin_mux.c
pin_mux.h
peripherals.c
peripherals.h
```

And replace them with the files generated in `board` folder.

### Update hardware initialization routine

Update the hardware initialization routine. Open `hardware_init.c` and replace
`BOARD_InitHardware()` with the following code:

```c
#include "peripherals.h"
void BOARD_InitHardware(void)
{
    SYSMPU->CESR &= ~SYSMPU_CESR_VLD(1); // disable MPU
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitDebugConsole();
    BOARD_InitBootPeripherals();

    CLOCK_EnableClock(kCLOCK_Enet);
    GPIO_PinWrite(BOARD_INITPINS_MII_RMII_PHY_RST_GPIO, BOARD_INITPINS_MII_RMII_PHY_RST_PIN, 0U);
    SDK_DelayAtLeastUs(100000, CLOCK_GetFreq(kCLOCK_CoreSysClk));
    GPIO_PinWrite(BOARD_INITPINS_MII_RMII_PHY_RST_GPIO, BOARD_INITPINS_MII_RMII_PHY_RST_PIN, 1U);
}
```

Create a folder called `mongoose` and link all Mongoose source files to the ones
found in the desktop root directory.

Additionally, create `mongoose/mongoose_config.h` with the following contents:

```c
#pragma once
#define MG_ARCH MG_ARCH_ARMGCC

#define MG_ENABLE_TCPIP 1
#define MG_ENABLE_DRIVER_MCXE 1
#define MG_ENABLE_CUSTOM_MILLIS 1

#define MG_DRIVER_MDC_CR 15  // RMII MDC clock divider
#define MG_TCPIP_PHY_ADDR 0  // PHY address
```

### Add Mongoose source files, include paths, stack size, and heap size

If you are using VSCode, update the `CMakeLists.txt` file found in the `armgcc/` folder.

Add the following lines to include the newly created directories and set the stack
and heap sizes:

```cmake
file(GLOB MONGOOSE_SOURCES "${ProjDirPath}/../mongoose/*.c")

target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE
    ${ProjDirPath}/../mongoose
    ${ProjDirPath}/../board
)

target_link_options(${MCUX_SDK_PROJECT_NAME} PRIVATE
    -Wl,--defsym=__stack_size__=0x2000
    -Wl,--defsym=__heap_size__=0x1A000
)
```

Next, add this line to the `add_executable(${MCUX_SDK_PROJECT_NAME}` section to include the
Mongoose source files.

```cmake
${MONGOOSE_SOURCES}
```

If you are using MCUXpresso IDE, add the `mongoose/` folder and source files to the project manually.

Right-click the project and select **New > Folder**, then create a folder named `mongoose`.
Copy the Mongoose source files, such as `mongoose.c` and `mongoose.h`, into this folder.

Next, add the required include paths:

1. Right-click the project and select **Properties**.
2. Go to **C/C++ Build > Settings**.
3. Open **MCU C Compiler > Includes**.
4. Add the path to `mongoose` folder.

Then update the stack and heap sizes:

1. In the same **Properties** window, go to **C/C++ Build > Settings**.
2. Open **MCU Linker > Miscellaneous**.
3. Add the following linker options:

```text
-Wl,--defsym=__stack_size__=0x2000
-Wl,--defsym=__heap_size__=0x1A000
```

### Inject Mongoose in the main file

Open the main source file. It might not necessarily be named `main.c`.

At the top of the file, add:

```c
#include "fsl_debug_console.h"
#include "mongoose_glue.h"
```

Update `SysTick_Handler()`:

```c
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
  data->led1 = GPIO_PinRead(BOARD_LED_BLUE_GPIO, BOARD_LED_BLUE_GPIO_PIN) == LOGIC_LED_ON;
  data->led2 = GPIO_PinRead(BOARD_LED_RED_GPIO, BOARD_LED_RED_GPIO_PIN) == LOGIC_LED_ON;
  data->led3 = GPIO_PinRead(BOARD_LED_GREEN_GPIO, BOARD_LED_GREEN_GPIO_PIN) == LOGIC_LED_ON;
}

void my_set_leds(struct leds *data) {
  GPIO_PinWrite(BOARD_LED_BLUE_GPIO, BOARD_LED_BLUE_GPIO_PIN, data->led1 ? LOGIC_LED_ON : LOGIC_LED_OFF);
  GPIO_PinWrite(BOARD_LED_RED_GPIO, BOARD_LED_RED_GPIO_PIN, data->led2 ? LOGIC_LED_ON : LOGIC_LED_OFF);
  GPIO_PinWrite(BOARD_LED_GREEN_GPIO, BOARD_LED_GREEN_GPIO_PIN, data->led3 ? LOGIC_LED_ON : LOGIC_LED_OFF);
}
```

Replace the `main()` function with the following:

```c
int main(void)
{
    /* Board pin init */
    BOARD_InitHardware();
    MG_INFO(("HAL initialised, starting firmware..."));

    /* Set systick reload value to generate 1ms interrupt */
    SysTick_Config(SystemCoreClock / 1000U);

    // This function blocks forever. Call it at the end of main(), or in a
    // separate RTOS task. Give that task 8k stack space.
    mongoose_init();
    mongoose_set_http_handlers("leds", my_get_leds, my_set_leds);
    for (;;) {
        mongoose_poll();
    }
}
```

Build the firmware. See the [top level README](../../README.md) on how to test it.