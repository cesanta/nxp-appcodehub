# Copyright (c) 2026 Cesanta Software Limited
# Environment setup: https://mongoose.ws/docs/getting-started/build-environment/

CFLAGS  = -W -Wall -Wextra -Wundef -Wshadow -Wdouble-promotion
CFLAGS += -Wformat-truncation -fno-common -Wconversion -Wno-sign-conversion
CFLAGS += -g3 -Os -ffunction-sections -fdata-sections
CFLAGS += -Wno-cast-function-type
CFLAGS += -D__ATOLLIC__ -D__STARTUP_CLEAR_BSS
CFLAGS += -I. -Icmsis_core/CMSIS/Core/Include/ -Icmsis_mcxe247/devices/ -Icmsis_mcxe247/devices/MCXE247/ -Icmsis_mcxe247/devices/MCXE247/drivers/
CFLAGS += -Icmsis_mcxe247/devices/MCXE247/periph0/
CFLAGS += -DCPU_MCXE247VLQ -DCPU_MCXE247VLQ_cm4
CFLAGS += -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb $(CFLAGS_EXTRA)
CFLAGS += -Wno-old-style-declaration -Wno-unused-parameter # due to NXP FSL code
LDFLAGS ?= -Tlink.ld -nostdlib -nostartfiles --specs nano.specs -lc -lgcc -Wl,--gc-sections -Wl,-Map=$@.map

DRIVERS_DIR = ./cmsis_mcxe247/devices/MCXE247/drivers
SOURCES = main.c hal.c
SOURCES += cmsis_mcxe247/devices/MCXE247/gcc/startup_MCXE247.S $(DRIVERS_DIR)/fsl_clock.c

MONGOOSE_DIR = ../../desktop/mongoose
CFLAGS += -I$(MONGOOSE_DIR)
SOURCES += $(MONGOOSE_DIR)/mongoose.c
SOURCES += $(MONGOOSE_DIR)/mongoose_glue.c
SOURCES += $(MONGOOSE_DIR)/mongoose_impl.c
SOURCES += $(MONGOOSE_DIR)/mongoose_fs.c

all: firmware.bin

firmware.elf: cmsis_core cmsis_mcxe247 hal.h link.ld Makefile $(SOURCES)
	arm-none-eabi-gcc $(SOURCES) $(CFLAGS) $(CFLAGS_EXTRA) $(LDFLAGS) -o $@

firmware.bin: firmware.elf
	arm-none-eabi-objcopy -O binary $< $@

cmsis_core:
	git clone -q -c advice.detachedHead=false --depth 1 -b 5.9.0 https://github.com/ARM-software/CMSIS_5 $@

cmsis_mcxe247:
	mkdir -p cmsis_mcxe247 && curl -sL https://mcuxpresso.nxp.com/cmsis_pack/repo/NXP.MCXE247_DFP.25.09.00.pack -o cmsis_mcxe247/x.zip
	cd cmsis_mcxe247 && unzip -q x.zip && rm -f x.zip
clean:
	rm -rf firmware.*
