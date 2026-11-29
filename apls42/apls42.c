#include "quantum.h"

void keyboard_pre_init_kb(void) {
    // Abilita il pull-up interno per i pin A e B dell'encoder
    gpio_set_pin_input_high(GP14);
    gpio_set_pin_input_high(GP15);

    // Abilita il pull-up interno anche per il pin del pulsante
    gpio_set_pin_input_high(GP26);

    keyboard_pre_init_user();
}
