# compile multiple programs separately from src

INCS := -I include

CC ?= gcc
CFLAGS ?= -Wall -Wno-unused-result -Wno-unused-function -ggdb

SRC_DIR := src
BUILD_DIR := build

SRCS := $(wildcard $(SRC_DIR)/*.c)
TRGS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%,$(SRCS))



default: clear $(TRGS)


$(BUILD_DIR)/%: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCS) -o $@ $<

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)



.PHONY: default clean gf2 clear gdb full
clear:
	clear


clean:
	rm -rf $(BUILD_DIR) $(TRGS) 


full: clear clean $(TRGS)
