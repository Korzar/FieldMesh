#include "RotaryInputGPIO.h"

RotaryInputGPIO* RotaryInputGPIO::_instance = nullptr;

// Gray-code quadrature transition table: index = (prev_ab << 2) | curr_ab
// Valid +1 cycle (Next): 11 -> 01 -> 00 -> 10 -> 11
// Valid -1 cycle (Prev): 11 -> 10 -> 00 -> 01 -> 11
// Contact bounce oscillates (+1 / -1) and cancels to 0 instead of emitting false steps.
static const int8_t QEM_TABLE[16] = {
   0, -1,  1,  0,
   1,  0,  0, -1,
  -1,  0,  0,  1,
   0,  1, -1,  0
};

void RotaryInputGPIO::samplePins() {
  uint8_t curr = (digitalRead(_pin_a) ? 2 : 0) | (digitalRead(_pin_b) ? 1 : 0);
  if (curr == _prev_ab) return;
  int8_t d = QEM_TABLE[(_prev_ab << 2) | curr];
  _prev_ab = curr;
  _accum += d;
  if (_accum >= 4) {
    _detents++;
    _accum = 0;
  } else if (_accum <= -4) {
    _detents--;
    _accum = 0;
  } else if (curr == 3 && (_accum == 1 || _accum == -1)) {
    // Back at resting detent state after a 1-step glitch -> resync
    _accum = 0;
  }
}

void RotaryInputGPIO::onEdge() {
  if (_instance != nullptr) {
    _instance->samplePins();
  }
}

bool RotaryInputGPIO::begin() {
  if (_pin_a >= 0) {
    pinMode(_pin_a, _pull_a ? INPUT_PULLUP : INPUT);
  }
  if (_pin_b >= 0) {
    pinMode(_pin_b, _pull_b ? INPUT_PULLUP : INPUT);
  }

  _prev_ab = (digitalRead(_pin_a) ? 2 : 0) | (digitalRead(_pin_b) ? 1 : 0);
  _accum = 0;
  _detents = 0;
  _instance = this;

  if (_pin_a >= 0) {
    attachInterrupt(digitalPinToInterrupt(_pin_a), onEdge, CHANGE);
  }
  if (_pin_b >= 0) {
    attachInterrupt(digitalPinToInterrupt(_pin_b), onEdge, CHANGE);
  }

  return true;
}

RotaryInputEvent RotaryInputGPIO::poll() {
  RotaryInputEvent ev = RotaryInputEvent::None;
  noInterrupts();
  samplePins();
  if (_detents > 0) {
    _detents--;
    ev = RotaryInputEvent::Next;
  } else if (_detents < 0) {
    _detents++;
    ev = RotaryInputEvent::Prev;
  }
  interrupts();
  return ev;
}
