#pragma once
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { IDLE, HEATING, FAULT } state_t;

typedef struct {
    state_t  state;
    uint32_t last_change_ms;   // when heating last turned on or off
} heating_t;

// Returns true if the boiler should be on
bool heating_update(heating_t *h, float temp, float target,
                    uint32_t sensor_age_ms, uint32_t now_ms);

#ifdef __cplusplus
}
#endif