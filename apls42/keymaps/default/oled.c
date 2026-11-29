// keymaps/default/oled.c
#include QMK_KEYBOARD_H

// Dichiarazione dell'enumerazione dei layer, deve corrispondere a quella in keymap.c
// Se keymap.c ha già un'enumerazione, assicurarsi che i nomi siano coerenti
enum layer_names {
    _BL,
    _ML,
    _AL,
    _FL,
};

#ifdef OLED_ENABLE

// Inizializzazione della rotazione: qui impostata a 90°
// Se dopo il flashing il display appare capovolto, modificare in OLED_ROTATION_270
oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_90;
}

// Visualizzazione dello stato sul lato master
static void render_status(void) {
    // Visualizzazione del nome del layer corrente (in verticale, larghezza caratteri limitata)
    oled_set_cursor(0, 0);
    oled_write_P(PSTR("Layer:\n"), false);

    switch (get_highest_layer(layer_state)) {
        case _BASE:
            oled_write_P(PSTR("BASE\n"), false);
            break;
        case _LOWER:
            oled_write_P(PSTR("LOWER\n"), false);
            break;
        case _RAISE:
            oled_write_P(PSTR("RAISE\n"), false);
            break;
        default:
            oled_write_P(PSTR("???\n"), false);
            break;
    }

    // Visualizzazione dello stato dei LED host (Bloc Maiusc, Bloc Num, Bloc Scorr)
    led_t led_state = host_keyboard_led_state();
    oled_set_cursor(0, 3);
    oled_write_P(led_state.caps_lock ? PSTR("CAPS\n") : PSTR("    \n"), false);
    oled_set_cursor(0, 4);
    oled_write_P(led_state.num_lock ? PSTR("NUM \n") : PSTR("    \n"), false);
    oled_set_cursor(0, 5);
    oled_write_P(led_state.scroll_lock ? PSTR("SCR \n") : PSTR("    \n"), false);

    // Visualizzazione dello stato dei modificatori (se è abilitato SPLIT_MODS_ENABLE)
    // Nota: richiede l'aggiunta di #define SPLIT_MODS_ENABLE in config.h
    oled_set_cursor(0, 6);
    oled_write_P(PSTR("Mods:\n"), false);
    oled_set_cursor(0, 7);
    uint8_t mods = get_mods();
    oled_write_P(mods & MOD_MASK_CTRL ? PSTR("CTL ") : PSTR("    "), false);
    oled_write_P(mods & MOD_MASK_SFT ? PSTR("SFT ") : PSTR("    "), false);
    oled_write_P(mods & MOD_MASK_ALT ? PSTR("ALT ") : PSTR("    "), false);
    oled_write_P(mods & MOD_MASK_GUI ? PSTR("GUI") : PSTR("   "), false);
}

// Visualizzazione sul lato slave: informazioni statiche o logo
static void render_slave(void) {
    oled_set_cursor(0, 0);
    oled_write_P(PSTR("Split\n"), false);
    oled_write_P(PSTR("3x6+3\n"), false);
    oled_write_P(PSTR("OLED\n"), false);
    oled_write_P(PSTR("Vertical\n"), false);
    // È possibile aggiungere un semplice pattern o logo
    oled_set_cursor(0, 6);
    oled_write_P(PSTR(":)\n"), false);
}

// Funzione principale del task OLED
bool oled_task_user(void) {
    if (is_keyboard_master()) {
        render_status();
    } else {
        render_slave();
    }
    return false;
}

#endif // OLED_ENABLE
