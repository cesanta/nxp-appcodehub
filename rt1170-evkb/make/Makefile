# Copyright (c) 2026 Cesanta Software Limited
# Environment setup: https://mongoose.ws/docs/getting-started/build-environment/

CFLAGS  = -W -Wall -Wextra -Wundef -Wshadow -Wdouble-promotion
CFLAGS += -Wformat-truncation -fno-common -Wconversion -Wno-sign-conversion
CFLAGS += -g3 -Os -ffunction-sections -fdata-sections
CFLAGS += -Wno-cast-function-type
CFLAGS += -I. -Icmsis_core/CMSIS/Core/Include/ -Icmsis_rt1170/devices/ -Icmsis_rt1170/devices/MIMXRT1176/ -Icmsis_rt1170/devices/MIMXRT1176/drivers/
CFLAGS += -DCPU_MIMXRT1176DVMAA_cm7
CFLAGS += -D__ATOLLIC__ -D__STARTUP_CLEAR_BSS	# Make startup code work as expected
CFLAGS += -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 $(CFLAGS_EXTRA)
CFLAGS += -Wno-old-style-declaration -Wno-unused-parameter # due to NXP FSL code
LDFLAGS ?= -Tlink.ld -nostdlib -nostartfiles --specs nano.specs -lc -lgcc -Wl,--gc-sections -Wl,-Map=$@.map

DRIVERS_DIR = ./cmsis_rt1170/devices/MIMXRT1176/drivers
SOURCES = main.c hal.c flash_image.c cmsis_rt1170/devices/MIMXRT1176/gcc/startup_MIMXRT1176_cm7.S
SOURCES += $(DRIVERS_DIR)/fsl_clock.c $(DRIVERS_DIR)/fsl_anatop_ai.c $(DRIVERS_DIR)/fsl_pmu.c $(DRIVERS_DIR)/fsl_dcdc.c $(DRIVERS_DIR)/fsl_common_arm.c

MONGOOSE_DIR = ../../desktop/mongoose
CFLAGS += -I$(MONGOOSE_DIR)
SOURCES += $(MONGOOSE_DIR)/mongoose.c
SOURCES += $(MONGOOSE_DIR)/mongoose_glue.c
SOURCES += $(MONGOOSE_DIR)/mongoose_impl.c
SOURCES += $(MONGOOSE_DIR)/mongoose_fs.c

all: firmware.bin

firmware.elf: cmsis_core cmsis_rt1170 hal.h link.ld Makefile $(SOURCES)
	arm-none-eabi-gcc $(SOURCES) $(CFLAGS) $(CFLAGS_EXTRA) $(LDFLAGS) -o $@

firmware.bin: firmware.elf
	arm-none-eabi-objcopy -O binary $< $@

cmsis_core:
	git clone -q -c advice.detachedHead=false --depth 1 -b 5.9.0 https://github.com/ARM-software/CMSIS_5 $@

cmsis_rt1170:
	mkdir -p cmsis_rt1170 && curl -sL https://mcuxpresso.nxp.com/cmsis_pack/repo/NXP.MIMXRT1176_DFP.18.0.0.pack -o cmsis_rt1170/x.zip
	cd cmsis_rt1170 && unzip -q x.zip && rm -f x.zip
clean:
	rm -rf firmware.*
