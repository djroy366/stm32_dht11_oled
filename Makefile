PREFIX	?= arm-none-eabi
CC		= $(PREFIX)-gcc
LD		= $(PREFIX)-gcc
OBJCOPY	= $(PREFIX)-objcopy
OBJDUMP	= $(PREFIX)-objdump
GDB		= $(PREFIX)-gdb

OPENCM3_DIR = ./libopencm3
OPENCM3_LIB = $(OPENCM3_DIR)/lib/libopencm3_stm32f1.a
OPENCM3_DEFS = -DSTM32F1

FREERTOS_DIR = ./FreeRTOS
FREERTOS_SRC = $(FREERTOS_DIR)
FREERTOS_INC = $(FREERTOS_DIR)

CFLAGS		= -Os -g \
			-mcpu=cortex-m3 -mthumb \
			-DSTM32F1 \
			-I$(OPENCM3_DIR)/include \
			-I$(FREERTOS_INC)/include \
			-I$(FREERTOS_INC) \
			-I$(FREERTOS_SRC)/portable/GCC/ARM_CM3 \
			--std=gnu99 -Wall -Wextra -Wundef -Wshadow -Wimplicit-function-declaration \
			-Wredundant-decls -Wstrict-prototypes -Wmissing-prototypes

LDFLAGS		= --static -nostartfiles -Tstm32f103c8t6.ld \
			-L$(OPENCM3_DIR)/lib -lopencm3_stm32f1 \
			-mcpu=cortex-m3 -mthumb \
			-Wl,-Map=main.map -Wl,--gc-sections

SOURCES = src/main.c src/dht11.c src/ssd1306.c \
		  $(FREERTOS_SRC)/tasks.c \
		  $(FREERTOS_SRC)/queue.c \
		  $(FREERTOS_SRC)/list.c \
		  $(FREERTOS_SRC)/portable/MemMang/heap_4.c \
		  $(FREERTOS_SRC)/portable/GCC/ARM_CM3/port.c

OBJS = $(SOURCES:.c=.o)

.PHONY: all clean flash

all: main.elf

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.elf: $(OBJS) $(OPENCM3_LIB) stm32f103c8t6.ld
	$(LD) -o $@ $(OBJS) $(LDFLAGS)

$(OPENCM3_LIB):
	$(MAKE) -C $(OPENCM3_DIR) TARGETS=stm32/f1

flash: main.elf
	openocd -f interface/stlink-v2.cfg -f target/stm32f1x.cfg -c "program main.elf verify reset exit"

clean:
	rm -f *.o *.elf *.map
	rm -f src/*.o
	rm -f $(FREERTOS_SRC)/*.o
	rm -f $(FREERTOS_SRC)/portable/MemMang/*.o
	rm -f $(FREERTOS_SRC)/portable/GCC/ARM_CM3/*.o
