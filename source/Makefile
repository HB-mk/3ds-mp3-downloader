TARGET		:= 3ds-mp3-downloader
SOURCES		:= source
BUILD		:= build

export INCLUDE	:= -I$(CURDIR)
export LIBS	:= -lctru -lm

include $(DEVKITARM)/3ds_rules

.PHONY: clean all

all: $(TARGET).3dsx

$(TARGET).3dsx: $(TARGET).elf

$(TARGET).elf: $(foreach dir,$(SOURCES),$(wildcard $(dir)/*.cpp))
	@mkdir -p $(BUILD)
	arm-none-eabi-g++ -g -Wall -O2 -mword-relocations -fomit-frame-pointer -ffunction-sections -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -DARM11 -D_3DS -fno-rtti -fno-exceptions -std=gnu++11 $(INCLUDE) $^ $(LIBS) -specs=3dsx.specs -o $@

clean:
	@rm -rf $(BUILD) *.3dsx *.elf
