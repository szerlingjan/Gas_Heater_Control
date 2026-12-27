#include <Arduino.h>
#include "config.h"
#include "heating.h"
#include "relay.h"
#include "sensor.h"
#include "buttons.h"

static heating_t heating = { IDLE, 0 };
static float     target  = DEFAULT_TARGET_C;

void setup()
{
    // TODO: start Serial, then call each _init()
}

void loop()
{
    // TODO: read buttons, read sensor,
    //       call heating_update(), set the relay
}