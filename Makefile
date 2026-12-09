MCU     = atmega8
F_CPU   = 1000000UL
BUILD   = build
TARGET  = $(BUILD)/relaydelay

AVR_SRC = src/main.c src/hal.c src/logic.c src/status.c
AVR_CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -std=gnu99 \
             -Wall -Wextra -Wshadow -Wstrict-prototypes \
             -ffunction-sections -fdata-sections
AVR_LDFLAGS = -mmcu=$(MCU) -Wl,--gc-sections

# Wersja wydania - jedno miejsce: plik VERSION (czyta go tez RelayDelay.cproj)
VERSION     := $(strip $(shell cat VERSION))
RELEASE_HEX  = RelayDelay_Release_v$(VERSION).hex

AVRDUDE = avrdude -p m8 -c usbasp -P usb -B 1500

.PHONY: all test size flash release flash-release fuses clean

all: $(TARGET).hex size

$(TARGET).elf: $(AVR_SRC) $(wildcard src/*.h) | $(BUILD)
	avr-gcc $(AVR_CFLAGS) $(AVR_LDFLAGS) -o $@ $(AVR_SRC)

$(TARGET).hex: $(TARGET).elf
	avr-objcopy -O ihex -R .eeprom $< $@

size: $(TARGET).elf
	avr-size -C --mcu=$(MCU) $<

$(BUILD):
	mkdir -p $(BUILD)

# Testy logiki na PC (zwykly gcc, bez sprzetu)
test: | $(BUILD)
	gcc -std=c99 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
	    -o $(BUILD)/test_logic tests/test_logic.c src/logic.c src/status.c
	$(BUILD)/test_logic

flash: $(TARGET).hex
	$(AVRDUDE) -U flash:w:$(TARGET).hex:i

# Plik wydania w katalogu glownym: RelayDelay_Release_v<VERSION>.hex
release: $(TARGET).hex
	cp $< $(RELEASE_HEX)
	@echo "Wydanie: $(RELEASE_HEX)"

flash-release:
	$(AVRDUDE) -U flash:w:$(RELEASE_HEX):i

# lfuse 0xE1 = wewnetrzny RC 1 MHz; hfuse 0xD9 = ustawienia fabryczne (WDTON niezaprogramowany)
fuses:
	$(AVRDUDE) -U lfuse:w:0xE1:m -U hfuse:w:0xD9:m

clean:
	rm -rf $(BUILD)
