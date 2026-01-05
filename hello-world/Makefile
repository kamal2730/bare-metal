# Toolchain
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy

# Flags (Cortex-M4 for F401. Use -mcpu=cortex-m3 for F103)
CFLAGS = -mcpu=cortex-m4 -mthumb -g -O0 -Wall
LDFLAGS = -T linker.ld -nostdlib

# Files
SRCS = main.c startup.c
OBJS = $(SRCS:.c=.o)
ELF = firmware.elf
BIN = firmware.bin

all: $(BIN)

$(ELF): $(OBJS)
	$(CC) $(LDFLAGS) $(CFLAGS) -o $@ $^

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

flash: $(BIN)
	st-flash write $(BIN) 0x8000000

clean:
	rm -f *.o *.elf *.bin