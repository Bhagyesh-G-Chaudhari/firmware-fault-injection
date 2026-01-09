#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "fi_points.h"

// Fault modes
typedef enum {
    FI_MODE_OFF = 0,
    FI_MODE_ONCE,
    FI_MODE_COUNT,
    FI_MODE_PROB
} fi_mode_t;

typedef struct {
    fi_mode_t mode;
    uint32_t  remaining;  // for COUNT
    float     prob;       // for PROB
} fi_rule_t;

typedef struct {
    fi_rule_t rules[FI_POINT_COUNT];
    uint32_t  seed;
} fi_ctx_t;

void fi_init(fi_ctx_t* ctx, uint32_t seed);
void fi_set_off(fi_ctx_t* ctx, fi_point_t p);
void fi_set_once(fi_ctx_t* ctx, fi_point_t p);
void fi_set_count(fi_ctx_t* ctx, fi_point_t p, uint32_t n);
void fi_set_prob(fi_ctx_t* ctx, fi_point_t p, float prob);

// Returns true if the fault should trigger NOW at this point.
bool fi_should_fault(fi_ctx_t* ctx, fi_point_t p);

// Simple scenario loader from text file
bool fi_load_scenario_file(fi_ctx_t* ctx, const char* path);
