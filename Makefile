CC ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Iinclude

BUILD_DIR := build
TARGET := $(BUILD_DIR)/fw_fault_injection

SRCS := \
  src/main.c \
  src/fi/fi.c \
  src/platform/plat_log_stdio.c \
  src/platform/plat_time_posix.c \
  src/platform/plat_watchdog_sim.c \
  src/hal/hal_flash_sim.c \
  src/sys/sys_crc32.c \
  src/sys/sys_events.c \
  src/sys/sys_boot.c \
  src/sys/sys_update.c \
  src/sys/sys_recovery.c

all: $(TARGET)

$(TARGET): $(SRCS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRCS) -o $@

clean:
	rm -rf $(BUILD_DIR)
