#include "heating.h"
#include <math.h>

#define MIN_CHANGE_MS 300000
#define MIN_TEMP_ERROR 0
#define MAX_TEMP_ERROR 40
#define MAX_TEMP_HEAT 25
#define HYSTERESIS_BAND 0.6f

bool heating_update(heating_t *h, float temp, float target, uint32_t now_ms)
{
    if (temp < (MIN_TEMP_ERROR) || temp > (MAX_TEMP_ERROR) || isnan(temp))
    {
        if (h->state == HEATING)
        {
            h->last_change_ms = now_ms; // save the time
        }
        h->state = FAULT;
        return false;
    }
    if (h->state == FAULT)
    {
        h->state = IDLE; // h->state points at state stored in h
        return false;
    }
    if (temp > MAX_TEMP_HEAT)
    {
        if (h->state == HEATING)
        {
            h->last_change_ms = now_ms; // save the time
        }
        h->state = IDLE;
        return false;
    }
    if ((h->state == IDLE) && (temp < (target - (HYSTERESIS_BAND/2.0f))) && (now_ms - h->last_change_ms >= MIN_CHANGE_MS))
    {
        h->state = HEATING;
        h->last_change_ms = now_ms;
    }
    if ((h->state == HEATING) && (temp > (target + (HYSTERESIS_BAND/2.0f))) && (now_ms - h->last_change_ms >= MIN_CHANGE_MS))
    {
        h->state = IDLE;
        h->last_change_ms = now_ms;
    }
    if (h->state == HEATING)
    {
        return true;
    }
    else
    {
        return false;
    }
}
