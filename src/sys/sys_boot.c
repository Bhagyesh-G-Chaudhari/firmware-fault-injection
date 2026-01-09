#include "sys/sys_boot.h"
#include "sys/sys_crc32.h"
#include "sys/sys_events.h"
#include "platform/platform.h"
#include "platform/plat_log.h"
#include "hal/hal_flash.h"
#include "fi/fi_points.h"
#include <string.h>

#define FLASH_SLOT_A_ADDR  (0x0000u)
#define FLASH_SLOT_B_ADDR  (0x8000u)
#define FLASH_SLOT_MAX     (0x7000u)

// Slot image format: [payload bytes...] (CRC computed over payload)
static uint32_t slot_addr(slot_t s) { return (s == SLOT_A) ? FLASH_SLOT_A_ADDR : FLASH_SLOT_B_ADDR; }

void boot_init(boot_meta_t* m) {
    memset(m, 0, sizeof(*m));
    m->active = SLOT_A;
    m->confirmed = SLOT_A;
    m->pending_update = false;
}

static bool validate_image_bytes(uint32_t addr, uint32_t size, uint32_t expect_crc) {
    platform_ctx_t* p = platform_get();
    if (fi_should_fault(&p->fi, FI_IMAGE_VALIDATE)) {
        plat_log_warn("Fault injected: IMAGE_VALIDATE forced failure");
        return false;
    }

    if (size == 0 || size > FLASH_SLOT_MAX) return false;
    uint8_t buf[256];
    uint32_t crc = 0xFFFFFFFFu;

    uint32_t remaining = size;
    uint32_t a = addr;
    while (remaining) {
        uint32_t n = (remaining > sizeof(buf)) ? (uint32_t)sizeof(buf) : remaining;
        if (flash_read(a, buf, n) != FLASH_OK) return false;

        // incremental crc32 (same poly as sys_crc32 but incremental)
        for (uint32_t i = 0; i < n; i++) {
            crc ^= buf[i];
            for (int b = 0; b < 8; b++) {
                uint32_t mask = -(crc & 1u);
                crc = (crc >> 1) ^ (0xEDB88320u & mask);
            }
        }
        a += n;
        remaining -= n;
    }
    crc = ~crc;
    return (crc == expect_crc);
}

bool boot_validate_slot(slot_t s, const boot_meta_t* m) {
    uint32_t addr = slot_addr(s);
    uint32_t size = (s == SLOT_A) ? m->size_a : m->size_b;
    uint32_t crc  = (s == SLOT_A) ? m->crc_a  : m->crc_b;

    bool ok = validate_image_bytes(addr, size, crc);
    if (s == SLOT_A) events_inc(ok ? EVT_VALIDATE_A_OK : EVT_VALIDATE_A_FAIL);
    else             events_inc(ok ? EVT_VALIDATE_B_OK : EVT_VALIDATE_B_FAIL);
    return ok;
}

slot_t boot_select_slot(boot_meta_t* m, bool* did_rollback) {
    events_inc(EVT_BOOT_START);
    *did_rollback = false;

    if (boot_validate_slot(m->active, m)) {
        return m->active;
    }

    // rollback to confirmed
    if (m->active != m->confirmed && boot_validate_slot(m->confirmed, m)) {
        m->active = m->confirmed;
        m->pending_update = false;
        *did_rollback = true;
        events_inc(EVT_RECOVERY_ROLLBACK);
        return m->active;
    }

    // try other as last resort
    slot_t other = (m->confirmed == SLOT_A) ? SLOT_B : SLOT_A;
    if (boot_validate_slot(other, m)) {
        m->active = other;
        m->confirmed = other;
        m->pending_update = false;
        *did_rollback = true;
        events_inc(EVT_RECOVERY_ROLLBACK);
        return m->active;
    }

    return m->active; // both bad, caller will handle
}

void boot_confirm_active(boot_meta_t* m) {
    m->confirmed = m->active;
    m->pending_update = false;
}

bool boot_install_image(slot_t s, const uint8_t* img, uint32_t size, boot_meta_t* m) {
    if (!img || size == 0 || size > FLASH_SLOT_MAX) return false;
    uint32_t addr = slot_addr(s);

    if (flash_erase(addr, FLASH_SLOT_MAX) != FLASH_OK) return false;
    if (flash_write(addr, img, size) != FLASH_OK) return false;

    uint32_t crc = sys_crc32(img, size);

    if (s == SLOT_A) { m->size_a = size; m->crc_a = crc; }
    else             { m->size_b = size; m->crc_b = crc; }

    return true;
}
