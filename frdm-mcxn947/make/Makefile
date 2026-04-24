# Copyright (c) 2026 Cesanta Software Limited
# Environment setup: https://mongoose.ws/docs/getting-started/build-environment/

CFLAGS  = -W -Wall -Wextra -Wundef -Wshadow -Wdouble-promotion
CFLAGS += -Wformat-truncation -fno-common -Wconversion -Wno-sign-conversion
CFLAGS += -g3 -Os -ffunction-sections -fdata-sections
CFLAGS += -Wno-cast-function-type
CFLAGS += -I. -Icmsis_core/CMSIS/Core/Include/ -Icmsis_mcxn947/devices/ -Icmsis_mcxn947/devices/MCXN947/ -Icmsis_mcxn947/devices/MCXN947/drivers/
CFLAGS += -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0
CFLAGS += -mcpu=cortex-m33 -mthumb -mfloat-abi=hard -mfpu=fpv5-sp-d16 $(CFLAGS_EXTRA)
CFLAGS += -Wno-old-style-declaration -Wno-unused-parameter # due to NXP FSL code
LDFLAGS ?= -Tlink.ld -nostdlib -nostartfiles --specs nano.specs -lc -lgcc -Wl,--gc-sections -Wl,-Map=$@.map

DRIVERS_DIR = ./cmsis_mcxn947/devices/MCXN947/drivers
SOURCES = main.c hal.c startup.c
SOURCES += $(DRIVERS_DIR)/fsl_clock.c $(DRIVERS_DIR)/fsl_spc.c $(DRIVERS_DIR)/fsl_common_arm.c

MONGOOSE_DIR = ../../desktop/mongoose
CFLAGS += -I$(MONGOOSE_DIR)
SOURCES += $(MONGOOSE_DIR)/mongoose.c
SOURCES += $(MONGOOSE_DIR)/mongoose_glue.c
SOURCES += $(MONGOOSE_DIR)/mongoose_impl.c
SOURCES += $(MONGOOSE_DIR)/mongoose_fs.c

all: firmware.bin

firmware.elf: cmsis_core cmsis_mcxn947 hal.h link.ld Makefile $(SOURCES)
	arm-none-eabi-gcc $(SOURCES) $(CFLAGS) $(CFLAGS_EXTRA) $(LDFLAGS) -o $@

firmware.bin: firmware.elf
	arm-none-eabi-objcopy -O binary $< $@

cmsis_core:
	git clone -q -c advice.detachedHead=false --depth 1 -b 5.9.0 https://github.com/ARM-software/CMSIS_5 $@

cmsis_mcxn947:
	mkdir -p cmsis_mcxn947 && curl -sL https://mcuxpresso.nxp.com/cmsis_pack/repo/NXP.MCXN947_DFP.17.0.0.pack -o cmsis_mcxn947/x.zip
	cd cmsis_mcxn947 && unzip -q x.zip && rm -f x.zip
clean:
	rm -rf firmware.*
