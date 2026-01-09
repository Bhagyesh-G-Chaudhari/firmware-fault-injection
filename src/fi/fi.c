#include "fi/fi.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

static uint32_t xorshift32(uint32_t* s) {
    uint32_t x = *s;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *s = x;
    return x;
}

const char* fi_point_name(fi_point_t p) {
    switch (p) {
        case FI_FLASH_READ: return "FLASH_READ";
        case FI_FLASH_WRITE: return "FLASH_WRITE";
        case FI_FLASH_ERASE: return "FLASH_ERASE";
        case FI_UART_TX: return "UART_TX";
        case FI_WATCHDOG_KICK: return "WATCHDOG_KICK";
        case FI_IMAGE_VALIDATE: return "IMAGE_VALIDATE";
        case FI_BOOT_JUMP: return "BOOT_JUMP";
        case FI_UPDATE_APPLY: return "UPDATE_APPLY";
        default: return "UNKNOWN";
    }
}

int fi_point_from_name(const char* s) {
    for (int i = 0; i < (int)FI_POINT_COUNT; i++) {
        if (strcmp(s, fi_point_name((fi_point_t)i)) == 0) return i;
    }
    return -1;
}

void fi_init(fi_ctx_t* ctx, uint32_t seed) {
    if (!ctx) return;
    ctx->seed = seed ? seed : 0xC0FFEEu;
    for (int i = 0; i < (int)FI_POINT_COUNT; i++) {
        ctx->rules[i].mode = FI_MODE_OFF;
        ctx->rules[i].remaining = 0;
        ctx->rules[i].prob = 0.0f;
    }
}

void fi_set_off(fi_ctx_t* ctx, fi_point_t p) {
    ctx->rules[p] = (fi_rule_t){ .mode = FI_MODE_OFF, .remaining = 0, .prob = 0.0f };
}
void fi_set_once(fi_ctx_t* ctx, fi_point_t p) {
    ctx->rules[p] = (fi_rule_t){ .mode = FI_MODE_ONCE, .remaining = 1, .prob = 0.0f };
}
void fi_set_count(fi_ctx_t* ctx, fi_point_t p, uint32_t n) {
    ctx->rules[p] = (fi_rule_t){ .mode = FI_MODE_COUNT, .remaining = n, .prob = 0.0f };
}
void fi_set_prob(fi_ctx_t* ctx, fi_point_t p, float prob) {
    if (prob < 0.0f) prob = 0.0f;
    if (prob > 1.0f) prob = 1.0f;
    ctx->rules[p] = (fi_rule_t){ .mode = FI_MODE_PROB, .remaining = 0, .prob = prob };
}

bool fi_should_fault(fi_ctx_t* ctx, fi_point_t p) {
    fi_rule_t* r = &ctx->rules[p];
    switch (r->mode) {
        case FI_MODE_OFF:
            return false;
        case FI_MODE_ONCE:
            if (r->remaining > 0) { r->remaining = 0; r->mode = FI_MODE_OFF; return true; }
            return false;
        case FI_MODE_COUNT:
            if (r->remaining > 0) { r->remaining--; if (r->remaining == 0) r->mode = FI_MODE_OFF; return true; }
            return false;
        case FI_MODE_PROB: {
            uint32_t v = xorshift32(&ctx->seed);
            float f = (float)(v & 0xFFFFFFu) / (float)0x1000000u;
            return f < r->prob;
        }
        default:
            return false;
    }
}

static char* trim(char* s) {
    while (*s && isspace((unsigned char)*s)) s++;
    char* end = s + strlen(s);
    while (end > s && isspace((unsigned char)end[-1])) end--;
    *end = '\0';
    return s;
}

bool fi_load_scenario_file(fi_ctx_t* ctx, const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) return false;

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        char* t = trim(line);
        if (t[0] == '\0' || t[0] == '#') continue;

        char p_name[64] = {0};
        char mode[64] = {0};
        char arg[64] = {0};

        int n = sscanf(t, "%63s %63s %63s", p_name, mode, arg);
        if (n < 2) continue;

        int pi = fi_point_from_name(p_name);
        if (pi < 0) continue;

        if (strcmp(mode, "off") == 0) {
            fi_set_off(ctx, (fi_point_t)pi);
        } else if (strcmp(mode, "once") == 0) {
            fi_set_once(ctx, (fi_point_t)pi);
        } else if (strcmp(mode, "count") == 0 && n >= 3) {
            fi_set_count(ctx, (fi_point_t)pi, (uint32_t)strtoul(arg, NULL, 10));
        } else if (strcmp(mode, "prob") == 0 && n >= 3) {
            fi_set_prob(ctx, (fi_point_t)pi, (float)atof(arg));
        }
    }

    fclose(f);
    return true;
}
