# BOARD=host (unit tests on the build agent) | stm32 (Cortex-M0+ sensor node)
BOARD ?= host
BUILD := build/$(BOARD)
WARN  := -std=c99 -Wall -Wextra -Werror -Iinclude
ifeq ($(BOARD),stm32)
  CC := arm-none-eabi-gcc
  CFLAGS := $(WARN) -Os -mcpu=cortex-m0plus -mthumb -ffunction-sections -fdata-sections
else
  CC := gcc
  CFLAGS := $(WARN) -O2
endif
.PHONY: all test clean
all: $(BUILD)/sensor_node.o
$(BUILD)/sensor_node.o: src/sensor_node.c include/sensor_node.h
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@
test: all
	$(CC) $(CFLAGS) tests/test_node.c $(BUILD)/sensor_node.o -o $(BUILD)/run_tests
	./$(BUILD)/run_tests $(BUILD)/test-results.xml
clean:
	rm -rf build
