# TARGET=sitl (host gcc: unit tests + flight simulation) | fc_v5 (Cortex-M4) | fc_v6 (Cortex-M7)
TARGET ?= sitl
BUILD  := build/$(TARGET)
SRCS   := src/pid.c src/failsafe.c
WARN   := -std=c99 -Wall -Wextra -Werror -Iinclude

ifeq ($(TARGET),sitl)
  CC     := gcc
  CFLAGS := $(WARN) -O2
  LDLIBS := -lm
else ifeq ($(TARGET),fc_v5)
  CC     := arm-none-eabi-gcc
  CFLAGS := $(WARN) -Os -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -ffunction-sections -fdata-sections -DFC_V5
  FLASH_BUDGET ?= 1024
else ifeq ($(TARGET),fc_v6)
  CC     := arm-none-eabi-gcc
  CFLAGS := $(WARN) -O2 -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 -ffunction-sections -fdata-sections -DFC_V6
  FLASH_BUDGET ?= 4096
endif

OBJS := $(patsubst src/%.c,$(BUILD)/%.o,$(SRCS))
.PHONY: all test sim size clean
all: $(OBJS)

$(BUILD)/%.o: src/%.c include/fc.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@
$(BUILD):
	mkdir -p $@

test: $(OBJS)            # sitl only
	$(CC) $(CFLAGS) tests/test_fc.c $(OBJS) -o $(BUILD)/run_tests $(LDLIBS)
	./$(BUILD)/run_tests $(BUILD)/test-results.xml

sim: $(OBJS)             # sitl only
	$(CC) $(CFLAGS) sitl/sim_flight.c $(OBJS) -o $(BUILD)/sim_flight $(LDLIBS)
	./$(BUILD)/sim_flight

size: $(OBJS)            # firmware size gate (text + data) for ARM targets
	@arm-none-eabi-size -t $(OBJS)
	@used=$$(arm-none-eabi-size -t $(OBJS) | tail -1 | awk '{print $$1+$$2}'); \
	 echo "Flash used: $$used bytes  budget: $(FLASH_BUDGET) bytes"; \
	 if [ $$used -gt $(FLASH_BUDGET) ]; then echo "FAIL: over flash budget"; exit 1; fi; \
	 echo "PASS: within flash budget"

clean:
	rm -rf build
