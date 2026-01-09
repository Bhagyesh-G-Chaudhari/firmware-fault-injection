#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "platform/platform.h"
#include "platform/plat_log.h"
#include "platform/plat_watchdog.h"
#include "platform/plat_time.h"
#include "hal/hal_flash.h"
#include "sys/sys_boot.h"
#include "sys/sys_update.h"
#include "sys/sys_recovery.h"
#include "sys/sys_events.h"

static platform_ctx_t g_plat;
platform_ctx_t* platform_get(void) { return &g_plat; }

static void dump_events(void) {
    const event_counters_t* e = events_all();
    plat_log_info("==== Event counters ====");
    for (int i = 0; i < EVT_COUNT; i++) {
        if (e->counts[i] != 0) {
            plat_log_info("%-20s : %u", event_name((event_id_t)i), e->counts[i]);
        }
    }
}

static void usage(const char* argv0) {
    printf("Usage: %s --scenario <path>\n", argv0);
}

static void make_demo_images(uint8_t* imgA, uint32_t* szA, uint8_t* imgB, uint32_t* szB) {
    // Just deterministic bytes (in real firmware this would be real binaries)
    *szA = 4096;
    *szB = 4096;
    for (uint32_t i = 0; i < *szA; i++) imgA[i] = (uint8_t)(i & 0xFFu);
    for (uint32_t i = 0; i < *szB; i++) imgB[i] = (uint8_t)((i * 7u) & 0xFFu);
}

int main(int argc, char** argv) {
    const char* scenario = NULL;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--scenario") == 0 && i + 1 < argc) {
            scenario = argv[++i];
        } else {
            usage(argv[0]);
            return 2;
        }
    }
    if (!scenario) { usage(argv[0]); return 2; }

    plat_log_init();
    fi_init(&g_plat.fi, 0x12345678u);
    if (!fi_load_scenario_file(&g_plat.fi, scenario)) {
        plat_log_err("Failed to load scenario file: %s", scenario);
        return 1;
    }
    plat_log_info("Scenario loaded: %s", scenario);

    events_init();
    flash_init();
    plat_watchdog_init(250); // 250ms simulated watchdog

    // Install initial images (A is good; B is good by default)
    boot_meta_t meta;
    boot_init(&meta);

    uint8_t imgA[4096], imgB[4096];
    uint32_t szA, szB;
    make_demo_images(imgA, &szA, imgB, &szB);

    // Start with slot A installed & confirmed
    if (!boot_install_image(SLOT_A, imgA, szA, &meta)) {
        plat_log_err("Failed to install slot A");
        return 1;
    }
    meta.active = SLOT_A;
    meta.confirmed = SLOT_A;
    boot_confirm_active(&meta);

    // Simulate “apply an update” to inactive slot
    // This will activate slot B and mark pending_update.
    update_apply_to_inactive(imgB, szB, &meta);

    recovery_cfg_t rec;
    recovery_init(&rec, 2); // retry twice before rollback

    // Firmware “boot cycles”
    for (int cycle = 0; cycle < 5; cycle++) {
        plat_log_info("---- Boot cycle %d ----", cycle);

        // watchdog tick
        (void)plat_watchdog_kick();
        if (plat_watchdog_expired()) {
            plat_log_err("Watchdog expired -> reset");
            events_inc(EVT_WATCHDOG_RESET);
            // on real MCU: reboot. Here we just continue.
            plat_watchdog_init(250);
        }

        bool did_rb = false;
        slot_t selected = boot_select_slot(&meta, &did_rb);

        // If both invalid, recovery
        bool valid = boot_validate_slot(selected, &meta);
        if (!valid) {
            recovery_result_t r = recovery_handle_failure(&meta, &rec);
            plat_log_warn("Boot validation failed. Recovery=%d", (int)r);
            continue;
        }

        // Simulated "self-test" of new firmware:
        // If it’s a pending update and boot succeeded, confirm.
        if (meta.pending_update) {
            plat_log_info("Pending update booted; confirming...");
            boot_confirm_active(&meta);
        } else {
            plat_log_info("Normal boot OK (slot %s)", selected == SLOT_A ? "A" : "B");
        }
    }

    dump_events();
    return 0;
}
