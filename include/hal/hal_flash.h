#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef enum {
    FLASH_OK = 0,
    FLASH_ERR_IO = -1,
    FLASH_ERR_RANGE = -2
} flash_status_t;

typedef struct {
    uint32_t base;
    uint32_t size;
} flash_region_t;

void flash_init(void);

flash_status_t flash_read(uint32_t addr, void* out, size_t len);
flash_status_t flash_write(uint32_t addr, const void* data, size_t len);
flash_status_t flash_erase(uint32_t addr, size_t len);
