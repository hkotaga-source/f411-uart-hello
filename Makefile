CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CFLAGS  = -mcpu=cortex-m4 -mthumb -O1 -g -Wall -Wextra -ffreestanding -nostdlib
LDFLAGS = -T linker.ld -nostdlib -Wl,--gc-sections

SRC = src/main.c src/startup.c
BUILD = build

all: $(BUILD)/firmware.bin

$(BUILD)/firmware.elf: $(SRC) linker.ld
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -o $@
	$(SIZE) $@

$(BUILD)/firmware.bin: $(BUILD)/firmware.elf
	$(OBJCOPY) -O binary $< $@

flash: $(BUILD)/firmware.bin
	dfu-util -a 0 -s 0x08000000:leave -D $<

clean:
	rm -rf $(BUILD)

.PHONY: all flash clean
