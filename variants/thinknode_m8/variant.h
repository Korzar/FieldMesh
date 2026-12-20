/*
 * variant.h
 * Copyright (C) 2023 Seeed K.K.
 * MIT License
 */

#pragma once

#include "WVariant.h"

////////////////////////////////////////////////////////////////////////////////
// Low frequency clock source

#define USE_LFXO    // 32.768 kHz crystal oscillator
#define VARIANT_MCK (64000000ul)

#define WIRE_INTERFACES_COUNT   (1)
#define PIN_TXCO                (21)
////////////////////////////////////////////////////////////////////////////////
// Power

#define PIN_PWR_EN              (13) // I2C

#define BATTERY_PIN             (4)
#define ADC_MULTIPLIER          (1.75F)

#define ADC_RESOLUTION          (14)
#define BATTERY_SENSE_RES       (12)

#define AREF_VOLTAGE            (2.4)

#define ADC_EN                  (40)

////////////////////////////////////////////////////////////////////////////////
// Number of pins

#define PINS_COUNT              (48)
#define NUM_DIGITAL_PINS        (48)
#define NUM_ANALOG_INPUTS       (1)
#define NUM_ANALOG_OUTPUTS      (0)

////////////////////////////////////////////////////////////////////////////////
// UART pin definition

#define PIN_SERIAL1_RX          PIN_GPS_TX
#define PIN_SERIAL1_TX          PIN_GPS_RX
////////////////////////////////////////////////////////////////////////////////
// I2C pin definition

#define PIN_WIRE_SDA            (26)             // P0.26
#define PIN_WIRE_SCL            (27)             // P0.27

////////////////////////////////////////////////////////////////////////////////
// SPI pin definition

#define SPI_INTERFACES_COUNT    (2)

#define PIN_SPI_MISO            (22)
#define PIN_SPI_MOSI            (20)
#define PIN_SPI_SCK             (19)
#define PIN_SPI_NSS             (21)

////////////////////////////////////////////////////////////////////////////////
// Builtin LEDs
#define LED_BLUE                (-1)

#define LED_BUILTIN             LED_BLUE
#define LED_PIN                 LED_BUILTIN
#define LED_STATE_ON            HIGH

////////////////////////////////////////////////////////////////////////////////
// Builtin buttons

#define PIN_BUTTON1             (6)
#define PIN_BUTTON1_A           (8)             // Rotary button/Encoder
#define PIN_BUTTON1_B           (41)
#define BUTTON_PIN              PIN_BUTTON1

#define PIN_BUTTON2             (12)
#define BUTTON_PIN2             PIN_BUTTON2

#define PIN_USER_BTN            PIN_BUTTON1

////////////////////////////////////////////////////////////////////////////////
// Lora

#define USE_SX1262
#define LORA_CS                 (21)
#define SX126X_DIO1             (25)
#define SX126X_BUSY             (32)
#define SX126X_RESET            (24)
#define SX126X_ANT_SW           (23)
#define SX126X_DIO2_AS_RF_SWITCH
#define SX126X_DIO3_TCXO_VOLTAGE 3.3

////////////////////////////////////////////////////////////////////////////////
// SPI1
#define PIN_SPI1_NSS            (30)
#define PIN_SPI1_SCK            (31)
#define PIN_SPI1_MOSI           (29)
// Entry 0 in g_ADigitalPinMap is 0xff (NRFX_SPIM_PIN_NOT_USED). Using -1 indexes
// past the table as uint8_t(255) and can let SPIM2 claim an unrelated pin.
#define PIN_SPI1_MISO           (0)

// GxEPD2 needs that for a panel that is not even used !
extern const int MISO;
extern const int MOSI;
extern const int SCK;

////////////////////////////////////////////////////////////////////////////////
// QSPI
#define EXTERNAL_FLASH_DEVICES MX25R1635F
#define EXTERNAL_FLASH_USE_QSPI
#define PIN_QSPI_SCK (46)
#define PIN_QSPI_CS  (47)
#define PIN_QSPI_IO0 (44)  // MOSI if using two bit interface
#define PIN_QSPI_IO1 (45)  // MISO if using two bit interface
#define PIN_QSPI_IO2 (7)   // WP if using two bit interface (i.e. not used)
#define PIN_QSPI_IO3 (5)   // HOLD if using two bit interface (i.e. not used)

////////////////////////////////////////////////////////////////////////////////
// Display

#define DISP_MISO               PIN_SPI1_MISO
#define DISP_MOSI               PIN_SPI1_MOSI
#define DISP_SCLK               PIN_SPI1_SCK
#define PIN_DISPLAY_CS          PIN_SPI1_NSS
#define PIN_DISPLAY_DC          (28)
#define PIN_DISPLAY_RST         (2)
#define PIN_DISPLAY_BUSY        (3)
#define DISP_BACKLIGHT          (43)
#define DISP_EN                 (42)
#define PIN_PWM_BACKLIGHT       DISP_BACKLIGHT
#define PWM_BACKLIGHT_DEFAULT   128
#define PWM_BACKLIGHT_MIN       8
#define PWM_BACKLIGHT_MAX       248
#define PWM_BACKLIGHT_STEP      20

////////////////////////////////////////////////////////////////////////////////
// GPS (Airoha AG3352Q)
// 1.8 V rail is always on; PIN_GPS_EN gates the 0.8 V core supply.
// Sleep: pull PIN_GPS_SLEEP_INT (idle_int) LOW around $PAIR650,0, then EN LOW.
// Wake: EN HIGH, settle 50 ms, then pulse PIN_GPS_RESET HIGH (inverted by Q16).

#define PIN_GPS_RX              (36)  // P1.04 (MCU TX -> GPS RX)
#define PIN_GPS_TX              (34)  // P1.02 (GPS TX -> MCU RX)
#define PIN_GPS_EN              (16)  // P0.16 (0.8 V core supply enable, active HIGH)
#define PIN_GPS_RESET           (17)  // P0.17 (RESETB through Q16: HIGH asserts reset)
#define GPS_RESET_ACTIVE        HIGH
#define PIN_GPS_SLEEP_INT       (39)  // P1.07 (idle_int: rests HIGH, LOW to send commands)
#define PIN_GPS_PPS             (14)  // P0.14
#define GPS_BAUD_RATE           115200
#define GPS_AIROHA_RESET_WAKE   1
