#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <nrf_soc.h>

#include "ThinkNodeM8Board.h"

#ifdef THINKNODE_M8

static constexpr uint8_t DFU_MAGIC_SKIP = 0x6D;

void ThinkNodeM8Board::begin() {
  NRF52Board::begin();

  Wire.begin();

#ifdef P_LORA_TX_LED
  pinMode(P_LORA_TX_LED, OUTPUT);
  digitalWrite(P_LORA_TX_LED, LOW);
#endif

#ifdef SX126X_POWER_EN
  pinMode(SX126X_POWER_EN, OUTPUT);
  digitalWrite(SX126X_POWER_EN, HIGH);
  delay(10); // give sx1262 some time to power up
#endif
}

uint16_t ThinkNodeM8Board::getBattMilliVolts() {
  int adcvalue = 0;

  digitalWrite(ADC_EN, HIGH);
  analogReference(AR_INTERNAL_2_4);
  analogReadResolution(12);
  delay(10);

  // ADC range is 0..3000mV and resolution is 12-bit (0..4095)
  adcvalue = analogRead(PIN_VBAT_READ);
  // Convert the raw value to compensated mv, taking the resistor-
  // divider into account (providing the actual LIPO voltage)
  digitalWrite(ADC_EN, LOW);
  return (uint16_t)((float)adcvalue * REAL_VBAT_MV_PER_LSB);
}

void ThinkNodeM8Board::shutdownPeripherals() {
  // Power off display (if still on), LoRa radio, and GPS driver (AG3352 backup sleep)
  NRF52Board::shutdownPeripherals();

  // Release PWM and turn off frontlight before cutting power rails
#ifdef DISP_BACKLIGHT
  analogWrite(DISP_BACKLIGHT, 0);
  digitalWrite(DISP_BACKLIGHT, LOW);
#endif

  // Stop active serial/bus peripherals before entering System OFF
  Wire.end();
  SPI.end();
#if SPI_INTERFACES_COUNT > 1
  SPI1.end();
#endif
  Serial1.end();

  // Close power gates; keep AG3352 idle_int HIGH and RESETB released through System OFF
  digitalWrite(DISP_EN, LOW);
  digitalWrite(PIN_PWR_EN, LOW);
  digitalWrite(PIN_GPS_EN, LOW);
  pinMode(PIN_GPS_SLEEP_INT, OUTPUT);
  digitalWrite(PIN_GPS_SLEEP_INT, HIGH);
  pinMode(PIN_GPS_RESET, OUTPUT);
  digitalWrite(PIN_GPS_RESET, LOW);
  digitalWrite(SX126X_ANT_SW, LOW);
  digitalWrite(ADC_EN, LOW);

  // Wait for side function button (PIN_BUTTON2) to be released before arming SENSE_LOW.
  // Only arm PIN_BUTTON2 (matching Elecrow/Meshtastic): PIN_BUTTON1 is not used as a
  // System OFF wake source and can pull low when switched rails drop.
#ifdef PIN_BUTTON2
  pinMode(PIN_BUTTON2, INPUT_PULLUP);
  uint32_t wait_start = millis();
  while ((millis() - wait_start) < 5000 && digitalRead(PIN_BUTTON2) == LOW) {
    delay(20);
  }
  delay(100);
  nrf_gpio_cfg_sense_input(PIN_BUTTON2, NRF_GPIO_PIN_PULLUP, NRF_GPIO_PIN_SENSE_LOW);
#endif

  // Tell Adafruit nRF52 bootloader to skip DFU/UF2 entry when waking from System OFF
  // via button press (otherwise holding/pressing the wake button can drop into UF2 mode).
  uint8_t sd_enabled = 0;
  sd_softdevice_is_enabled(&sd_enabled);
  if (sd_enabled) {
    sd_power_gpregret_clr(0, 0xFF);
    sd_power_gpregret_set(0, DFU_MAGIC_SKIP);
  } else {
    NRF_POWER->GPREGRET = DFU_MAGIC_SKIP;
  }
}

void ThinkNodeM8Board::powerOff() {
  shutdownPeripherals();

  uint8_t sd_enabled = 0;
  sd_softdevice_is_enabled(&sd_enabled);
  if (sd_enabled) {
    uint32_t err = sd_power_system_off();
    if (err != NRF_SUCCESS) {
      NRF_POWER->SYSTEMOFF = POWER_SYSTEMOFF_SYSTEMOFF_Enter;
    }
  } else {
    NRF_POWER->SYSTEMOFF = POWER_SYSTEMOFF_SYSTEMOFF_Enter;
  }

  while (1) {
    __WFE();
  }
}
#endif
