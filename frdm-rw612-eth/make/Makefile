# Copyright (c) 2026 Cesanta Software Limited
# Environment setup: https://mongoose.ws/docs/getting-started/build-environment/

CFLAGS  = -W -Wall -Wextra -Wundef -Wshadow -Wdouble-promotion
CFLAGS += -Wformat-truncation -fno-common -Wconversion -Wno-sign-conversion
CFLAGS += -g3 -Os -ffunction-sections -fdata-sections
CFLAGS += -I. -Icmsis_core/CMSIS/Core/Include/ -Icmsis_rw612/devices/ -Icmsis_rw612/devices/RW612/ -Icmsis_rw612/devices/RW612/drivers/ -DCPU_RW612ETA2I -DCPU_RW612ETA2I_cm33_no_dsp
CFLAGS += -mcpu=cortex-m33+nodsp -mthumb -mfloat-abi=hard -mfpu=fpv5-sp-d16 $(CFLAGS_EXTRA)
CFLAGS += -DBOOT_HEADER_ENABLE=1
CFLAGS += -Wno-old-style-declaration -Wno-unused-parameter # due to NXP FSL code
LDFLAGS ?= -Tlink.ld -nostdlib -nostartfiles --specs nano.specs -lc -lgcc -Wl,--gc-sections -Wl,-Map=$@.map

DRIVERS_DIR = ./cmsis_rw612/devices/RW612/drivers
FLASH_CONF_DIR = ./cmsis_rw612/boards/frdmrw612/flash_config
SOURCES = main.c hal.c
SOURCES += startup.c flexspi.c $(FLASH_CONF_DIR)/flash_config.c $(DRIVERS_DIR)/fsl_clock.c $(DRIVERS_DIR)/fsl_trng.c $(DRIVERS_DIR)/fsl_reset.c

MONGOOSE_DIR = ../../desktop/mongoose
CFLAGS += -I$(MONGOOSE_DIR)
SOURCES += $(MONGOOSE_DIR)/mongoose.c
SOURCES += $(MONGOOSE_DIR)/mongoose_glue.c
SOURCES += $(MONGOOSE_DIR)/mongoose_impl.c
SOURCES += $(MONGOOSE_DIR)/mongoose_fs.c

all: firmware.bin

firmware.elf: cmsis_core cmsis_rw612 hal.h link.ld Makefile $(SOURCES)
	arm-none-eabi-gcc $(SOURCES) $(CFLAGS) $(CFLAGS_EXTRA) $(LDFLAGS) -o $@

firmware.bin: firmware.elf
	arm-none-eabi-objcopy -O binary $< $@

cmsis_core:
	git clone -q -c advice.detachedHead=false --depth 1 -b 5.9.0 https://github.com/ARM-software/CMSIS_5 $@

cmsis_rw612:
	mkdir -p cmsis_rw612 && curl -sL https://mcuxpresso.nxp.com/cmsis_pack/repo/NXP.RW612_DFP.19.0.0.pack -o cmsis_rw612/x.zip
	cd cmsis_rw612 && unzip -q x.zip && rm -f x.zip
clean:
	rm -rf firmware.*
