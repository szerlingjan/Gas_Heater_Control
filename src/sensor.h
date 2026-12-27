#pragma once
#include <stdint.h>

void     sensor_init(void);
float    sensor_read(void);     // °C, or NAN if it fails
uint32_t sensor_age_ms(void);   // time since the last good reading