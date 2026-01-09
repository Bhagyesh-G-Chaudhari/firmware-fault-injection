#include "hal/hal_flash.h"
#include "platform/platform.h"
#include "platform/plat_log.h"
#include "fi/fi_points.h"
#include <string.h>
#include <stdlib.h>

#define SIM_FLASH_SIZE (256 * 1024u)
static uint8_t g_flash[SIM_FLASH_SIZE];

void flash_init(void) {
    memset(g_flash, 0xFF, sizeof(g_flash));
}

static bool in_range(uint32_t addr, size_t len) {
    return (addr + len) <= SIM_FLASH_SIZE;
}

flash_status_t flash_read(uint32_t addr, void* out, size_t len) {
    platform_ctx_t* p = platform_get();
    if (fi_should_fault(&p->fi, FI_FLASH_READ)) {
        plat_log_warn("Fault injected: FLASH_READ IO error");
        return FLASH_ERR_IO;
    }
    if (!in_range(addr, len)) return FLASH_ERR_RANGE;
    memcpy(out, &g_flash[addr], len);
    return FLASH_OK;
}

flash_status_t flash_write(uint32_t addr, const void* data, size_t len) {
    platform_ctx_t* p = platform_get();
    if (fi_should_fault(&p->fi, FI_FLASH_WRITE)) {
        plat_log_warn("Fault injected: FLASH_WRITE IO error");
        return FLASH_ERR_IO;
    }
    if (!in_range(addr, len)) return FLASH_ERR_RANGE;

    // Simulate NOR-style "1->0 only" by AND-ing
    const uint8_t* src = (const uint8_t*)data;
    for (size_t i = 0; i < len; i++) {
        g_flash[addr + i] &= src[i];
    }
    return FLASH_OK;
}

flash_status_t flash_erase(uint32_t addr, size_t len) {
    platform_ctx_t* p = platform_get();
    if (fi_should_fault(&p->fi, FI_FLASH_ERASE)) {
        plat_log_warn("Fault injected: FLASH_ERASE IO error");
        return FLASH_ERR_IO;
    }
    if (!in_range(addr, len)) return FLASH_ERR_RANGE;
    memset(&g_flash[addr], 0xFF, len);
    return FLASH_OK;
}
