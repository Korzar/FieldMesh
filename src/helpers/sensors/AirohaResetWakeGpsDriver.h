#pragma once

#include "NmeaGpsDriver.h"

// Airoha AG3352Q driver for boards without an RTC_INT pin (e.g. Elecrow ThinkNode M8):
//   - 1.8 V rail is always on; PIN_GPS_EN gates only the 0.8 V core supply.
//   - PIN_GPS_SLEEP_INT (idle_int) rests HIGH and is pulled LOW while sending UART commands.
//   - Sleep: send $PAIR650,0 with idle_int LOW, wait for ACK or NMEA silence, then cut EN.
//   - Wake: enable EN, settle 50 ms, then pulse PIN_GPS_RESET (inverted by Q16) to exit backup mode.
class AirohaResetWakeGpsDriver : public NmeaGpsDriver {
    static constexpr uint32_t POWER_SETTLE_MS  = 50;
    static constexpr uint32_t RESET_PULSE_MS   = 10;
    static constexpr uint32_t IDLE_INT_LEAD_MS = 50;
    static constexpr uint32_t SLEEP_ACK_MS     = 100;
    static constexpr uint32_t SLEEP_QUIET_MS   = 1100;
    static constexpr uint32_t SLEEP_SETTLE_MS  = 50;
    static constexpr uint8_t  SLEEP_ATTEMPTS   = 2;

    int  _enPin;
    int  _rstPin;
    int  _sleepIntPin;
    int  _enActive;
    int  _rstActive;
    bool _active = false;
    bool _justReset = false;

    void pulseReset() {
        if (_rstPin == -1) return;
        pinMode(_rstPin, OUTPUT);
        digitalWrite(_rstPin, _rstActive);
        delay(RESET_PULSE_MS);
        digitalWrite(_rstPin, !_rstActive);
    }

    bool waitFor(const char* prefix, uint32_t timeout_ms) {
        char sentence[100];
        size_t length = 0;
        const size_t prefixLength = strlen(prefix);
        const uint32_t deadline = millis() + timeout_ms;

        while ((int32_t)(millis() - deadline) < 0) {
            if (available() <= 0) {
                yield();
                continue;
            }
            const char c = (char)read();
#ifdef GPS_NMEA_DEBUG
            Serial.print(c);
#endif
            if (c == '$') length = 0;
            if (length < sizeof(sentence) - 1) {
                sentence[length++] = c;
                sentence[length] = '\0';
                if (length >= prefixLength && strncmp(sentence, prefix, prefixLength) == 0) {
                    return true;
                }
            }
        }
        return false;
    }

    // True if no NMEA sentence starts for longer than one 1 Hz cycle ($PAIR650 may not ACK).
    bool wentQuiet(uint32_t timeout_ms) {
        const uint32_t deadline = millis() + timeout_ms;
        int prev = 0;
        while ((int32_t)(millis() - deadline) < 0) {
            while (available() > 0) {
                const int c = read();
                if (prev == '$' && c == 'G') return false;
                prev = c;
            }
            delay(10);
        }
        return true;
    }

    void enterBackupSleep() {
        for (uint8_t attempt = 0; attempt < SLEEP_ATTEMPTS; attempt++) {
            drain();
            sendNmeaSentence("$PAIR650,0");
            const bool acked = waitFor("$PAIR001,650,0", SLEEP_ACK_MS);
            if (acked || wentQuiet(SLEEP_QUIET_MS)) {
#ifdef GPS_NMEA_DEBUG
                Serial.printf("AG3352 backup sleep %s (attempt %u)\r\n",
                              acked ? "acked" : "quiet", attempt + 1);
#endif
                delay(SLEEP_SETTLE_MS);
                return;
            }
        }
    }

public:
    AirohaResetWakeGpsDriver(UART_TYPE& serial,
                             int txPin = PIN_GPS_TX,
                             int rxPin = PIN_GPS_RX,
                             int resetPin = GPS_RESET,
                             int enablePin = GPS_EN,
                             int sleepIntPin = PIN_GPS_SLEEP_INT,
                             int enableActive = GPS_EN_ACTIVE,
                             int resetActive = GPS_RESET_ACTIVE,
                             uint32_t baudRate = GPS_BAUD_RATE)
        : NmeaGpsDriver(serial, txPin, rxPin, -1, -1, nullptr, enableActive, resetActive, baudRate),
          _enPin(enablePin), _rstPin(resetPin), _sleepIntPin(sleepIntPin),
          _enActive(enableActive), _rstActive(resetActive) {
        if (_sleepIntPin != -1) {
            pinMode(_sleepIntPin, OUTPUT);
            digitalWrite(_sleepIntPin, HIGH);
        }
        if (_rstPin != -1) {
            pinMode(_rstPin, OUTPUT);
            digitalWrite(_rstPin, !_rstActive);
        }
        if (_enPin != -1) {
            pinMode(_enPin, OUTPUT);
            digitalWrite(_enPin, !_enActive);
        }
#ifdef PIN_GPS_PPS
        if (PIN_GPS_PPS >= 0) {
            pinMode(PIN_GPS_PPS, INPUT);
        }
#endif
    }

    void begin() override {
        if (_active) return;

        if (_sleepIntPin != -1) {
            pinMode(_sleepIntPin, OUTPUT);
            digitalWrite(_sleepIntPin, HIGH);
        }
        if (_rstPin != -1) {
            pinMode(_rstPin, OUTPUT);
            digitalWrite(_rstPin, !_rstActive);
        }
        if (_enPin != -1) {
            pinMode(_enPin, OUTPUT);
            digitalWrite(_enPin, _enActive);
        }

        NmeaGpsDriver::begin();

        // Core supply must settle before RESETB pulse, or AG3352 boots and stalls.
        delay(POWER_SETTLE_MS);
        pulseReset();
        drain();

        _active = true;
        _justReset = true;
    }

    void reset() override {
        if (!_active) return;
        if (_justReset) {
            _justReset = false;
            return;
        }
        pulseReset();
    }

    void sendNmeaSentence(const char* sentence) override {
        if (_sleepIntPin != -1) {
            digitalWrite(_sleepIntPin, LOW);
            delay(IDLE_INT_LEAD_MS);
        }
        NmeaGpsDriver::sendNmeaSentence(sentence);
        flush();
        if (_sleepIntPin != -1) {
            digitalWrite(_sleepIntPin, HIGH);
        }
    }

    void stop() override {
        _justReset = false;
        if (_active) {
            enterBackupSleep();
            if (_enPin != -1) {
                digitalWrite(_enPin, !_enActive);
            }
            if (_sleepIntPin != -1) {
                digitalWrite(_sleepIntPin, HIGH);
            }
            if (_rstPin != -1) {
                digitalWrite(_rstPin, !_rstActive);
            }
            _active = false;
        }
        NmeaGpsDriver::stop();
    }

    bool isActive() const override {
        return _active;
    }
};
