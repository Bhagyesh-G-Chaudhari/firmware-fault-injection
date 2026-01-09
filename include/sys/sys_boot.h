#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef enum { SLOT_A = 0, SLOT_B = 1 } slot_t;

typedef struct {
    slot_t active;
    slot_t confirmed;
    uint32_t size_a;
    uint32_t crc_a;
    uint32_t size_b;
    uint32_t crc_b;
    bool pending_update;
} boot_meta_t;

void boot_init(boot_meta_t* m);

// Validate slot image (CRC-only)
bool boot_validate_slot(slot_t s, const boot_meta_t* m);

// Boot decision (try active, else rollback to confirmed)
slot_t boot_select_slot(boot_meta_t* m, bool* did_rollback);

// Commit "confirmed" after successful boot self-test
void boot_confirm_active(boot_meta_t* m);

// Helpers to build demo images into flash sim
bool boot_install_image(slot_t s, const uint8_t* img, uint32_t size, boot_meta_t* m);
