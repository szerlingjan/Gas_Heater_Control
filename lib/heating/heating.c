#include "heating.h"
#include <math.h>

bool heating_update(heating_t *h, float temp, float target, uint32_t now_ms)
{
    if(temp<0 || temp>40 || isnan(temp)){
        h->state = FAULT;
        return false;
    }
    if(h->state == FAULT){
        h->state = IDLE;//h->state points at state stored in h
    }
    if(temp>25){
        h->state = IDLE;
        return false;
    }
    return false;
}
