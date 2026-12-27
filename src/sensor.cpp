#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include "sensor.h"
#include "config.h"

static uint32_t last_good_ms = 0;

void sensor_init(void)
{
    // TODO
}

float sensor_read(void)
{
    // TODO
    return NAN;
}

uint32_t sensor_age_ms(void)
{
    return millis() - last_good_ms;
}