#include "heating.h"
#include <math.h>

bool heating_update(heating_t *h, float temp, float target, uint32_t now_ms)
{
    if (temp < 0 || temp > 40 || isnan(temp))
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
    }
    if (temp > 25)
    {
        if (h->state == HEATING)
        {
            h->last_change_ms = now_ms; // save the time
        }
        h->state = IDLE;
        return false;
    }
    if ((h->state == IDLE) && (temp < (target - 0.3)) && (now_ms - h->last_change_ms >= 300000))
    {
        h->state = HEATING;
        h->last_change_ms = now_ms;
    }
    if ((h->state == HEATING) && (temp > (target + 0.3)) && (now_ms - h->last_change_ms >= 300000))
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
