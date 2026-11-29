#pragma once

// Comunicazione seriale full-duplex (RP2040)
#define SERIAL_USART_FULL_DUPLEX
#define SERIAL_USART_TX_PIN GP0
#define SERIAL_USART_RX_PIN GP1
// Se il master è a sinistra e TX/RX sono incrociati, potrebbe non essere necessario PIN_SWAP
// #define SERIAL_USART_PIN_SWAP

// Rilevamento automatico del lato master
#define SPLIT_USB_DETECT

// Sincronizzazione dello stato dei layer (utile per OLED/LED)
#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_MODS_ENABLE

// --- Configurazione I2C per OLED su GP12/GP13 ---
#define I2C_DRIVER I2CD0
#define I2C1_SDA_PIN GP12
#define I2C1_SCL_PIN GP13
#define I2C1_CLOCK_SPEED 400000

#define OLED_BRIGHTNESS 128
#define OLED_TIMEOUT 60000  // spegne dopo 60s di inattività

// Pulsante dell'encoder (premendo l'albero rotante si attiva)
#define ENCODER_BUTTON_PIN GP26
