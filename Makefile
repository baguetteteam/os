CC := x86_64-elf-gcc
BUILD := build
KERNEL := $(BUILD)/kernel.elf

CFLAGS := -std=gnu11 -O2 -Wall -Wextra -Werror \
          -ffreestanding -fno-stack-protector -fno-pic -fno-pie \
          -m64 -mcmodel=kernel -mno-red-zone -mno-mmx -mno-sse -mno-sse2
LDFLAGS := -T linker.ld -nostdlib -static -Wl,--build-id=none \
           -Wl,-z,max-page-size=0x1000

.PHONY: all clean check

all: $(KERNEL)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/main.o: kernel/main.c include/limine.h | $(BUILD)
	$(CC) $(CFLAGS) -Iinclude -c $< -o $@

$(KERNEL): $(BUILD)/main.o linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(BUILD)/main.o

check: $(KERNEL)
	x86_64-elf-readelf -h $(KERNEL)

clean:
	rm -rf $(BUILD)
