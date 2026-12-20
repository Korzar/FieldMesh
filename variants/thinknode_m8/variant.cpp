#include "variant.h"
#include "wiring_constants.h"
#include "wiring_digital.h"

const int MISO = PIN_SPI1_MISO;
const int MOSI = PIN_SPI1_MOSI;
const int SCK = PIN_SPI1_SCK;

const uint32_t g_ADigitalPinMap[] = {
  0xff, 0xff, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,
  14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26,
  27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39,
  40, 41, 42, 43, 44, 45, 46, 47
};

void initVariant() {
  pinMode(PIN_PWR_EN, OUTPUT);
  digitalWrite(PIN_PWR_EN, HIGH);
  pinMode(DISP_EN, OUTPUT);
  digitalWrite(DISP_EN, HIGH);

  pinMode(PIN_BUTTON1, INPUT_PULLUP);
  pinMode(PIN_BUTTON1_A, INPUT_PULLUP);
  pinMode(PIN_BUTTON1_B, INPUT_PULLUP);
  pinMode(PIN_BUTTON2, INPUT_PULLUP);

  // AG3352Q: keep idle_int HIGH, RESETB released (LOW through Q16), core supply OFF until driver starts
  pinMode(PIN_GPS_SLEEP_INT, OUTPUT);
  digitalWrite(PIN_GPS_SLEEP_INT, HIGH);
  pinMode(PIN_GPS_RESET, OUTPUT);
  digitalWrite(PIN_GPS_RESET, LOW);
  pinMode(PIN_GPS_EN, OUTPUT);
  digitalWrite(PIN_GPS_EN, LOW);

  pinMode(SX126X_ANT_SW, OUTPUT); // PE4259 /CTRL (single-pin mode, DIO2 selects TX/RX)
  digitalWrite(SX126X_ANT_SW, HIGH);

  pinMode(ADC_EN, OUTPUT);
  digitalWrite(ADC_EN, LOW);
}
