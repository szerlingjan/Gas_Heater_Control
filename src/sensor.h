#pragma once

void     sensor_init(void);
float    sensor_read(void);     // °C, or NAN if it fails