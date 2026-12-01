# Brake ECU firmware - host build (gcc) for CI and local testing
#   make            -> build the simulator for OEM A
#   make OEM=B      -> build another variant (A, B or C)
#   make test       -> build and run the unit tests
#   make clean      -> remove build outputs

CC     ?= gcc
OEM    ?= A
CFLAGS := -std=c99 -Wall -Wextra -Werror -Iinc -DOEM_$(OEM)
BUILD  := build

SRC    := src/brake_ctrl.c src/sensor_plaus.c
APP    := $(BUILD)/brake_ecu_$(OEM)
TEST   := $(BUILD)/test_runner_$(OEM)

.PHONY: all test run clean

all: $(APP)

$(APP): src/main.c $(SRC) $(wildcard inc/*.h) | $(BUILD)
	$(CC) $(CFLAGS) -o $@ src/main.c $(SRC)

$(TEST): test/test_sensor_plaus.c $(SRC) $(wildcard inc/*.h) | $(BUILD)
	$(CC) $(CFLAGS) -o $@ test/test_sensor_plaus.c $(SRC)

run: $(APP)
	./$(APP)

test: $(TEST)
	./$(TEST)

$(BUILD):
	mkdir -p $(BUILD)

clean:
	rm -rf $(BUILD)
