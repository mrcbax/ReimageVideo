CFLAGS = -m
CC = sdcc
AARCH = mcs51
BUILD_DIR = ./target/at89s8253/build
BIN_DIR = ./target/at89s8253
SRC_DIR = ./src

default: build

clean:
	rm -rf $(BUILD_DIR)/*
	rm -f $(BIN_DIR)/main.hex

build: clean
	mkdir -p $(BUILD_DIR)
	cd $(SRC_DIR) && $(CC) $(CFLAGS)$(AARCH) -c delay.c
	cd $(SRC_DIR) && $(CC) $(CFLAGS)$(AARCH) -c utils.c
	cd $(SRC_DIR) && $(CC) $(CFLAGS)$(AARCH) -c column.c
	cd $(SRC_DIR) && $(CC) $(CFLAGS)$(AARCH) -c display.c
	cd $(SRC_DIR) && $(CC) $(CFLAGS)$(AARCH) -c display_interface.c
	cd $(SRC_DIR) && $(CC) $(CFLAGS)$(AARCH) -c serial_io.c
	cd $(SRC_DIR) && $(CC) $(CFLAGS)$(AARCH) -c ./disp_modes/text.c
	#cd $(SRC_DIR) && $(CC) $(CFLAGS)$(AARCH) -c ./disp_modes/bar.c
	cd $(SRC_DIR) && $(CC) $(CFLAGS)$(AARCH) main.c delay.rel serial_io.rel utils.rel column.rel display.rel display_interface.rel text.rel
	cd $(SRC_DIR) && mv *.ihx *.sym *.rst *.rel *.mem *.map *.lst *.lk *.asm ../$(BUILD_DIR)
	packihx $(BUILD_DIR)/main.ihx > $(BIN_DIR)/main.hex
