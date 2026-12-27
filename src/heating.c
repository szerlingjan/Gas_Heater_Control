#include "heating.h"
#include <math.h>

#define TEMP_MIN_C         0.0f
#define TEMP_MAX_C         40.0f
#define OVERHEAT_C         25.0f
#define HYSTERESIS_C       0.3f
#define SENSOR_TIMEOUT_MS  120000u   // 2 minutes
#define MIN_CHANGE_MS      300000u   // 5 minutes

bool heating_update(heating_t *h, float temp, float target,
                    uint32_t sensor_age_ms, uint32_t now_ms)
{
    // 1. Bad sensor? Go to FAULT and return false.
    //    If it was HEATING, save now_ms in last_change_ms.

    // 2. Sensor OK but still in FAULT? Go to IDLE.

    // 3. Too hot? If HEATING, go to IDLE and save the time.
    //    Return false.

    // 4. Less than MIN_CHANGE_MS since the last change?
    //    Keep the current state and return.

    // 5. IDLE and too cold? Go to HEATING and save the time.
    //    HEATING and warm enough? Go to IDLE and save the time.

    return h->state == HEATING;
}