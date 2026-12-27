#pragma once

typedef enum { BTN_NONE, BTN_UP, BTN_DOWN, BTN_OK, BTN_BACK } button_t;

void     buttons_init(void);
button_t buttons_read(void);