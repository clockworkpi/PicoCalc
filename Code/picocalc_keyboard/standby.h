#ifndef PICOCALC_STANDBY_H
#define PICOCALC_STANDBY_H

// Register 0x0f is read-only until the host explicitly opts in (write 0x8f).
// On older boards an unknown register returns 00 00, never 0f d0.
enum StandbyState : uint8_t {
  ST_READY = 0xd0, ST_TEST_LOW, ST_TEST_HIGH, ST_GPIO, ST_WAKE, ST_BUS
};
enum StandbyCommand : uint8_t {
  ST_CANCEL = 0x50, ST_PULL, ST_RELEASE, ST_ARM, ST_POLL
};
static volatile StandbyState standbyState = ST_READY;
static volatile uint32_t standbySince;
static volatile bool standbyDrain;

// The stock LCD driver clamps an explicit zero to the first step.
static bool standbyDimmed() {
  return reg_get_value(REG_ID_BKL) <= LCD_BACKLIGHT_STEP && !reg_get_value(REG_ID_BK2);
}

static bool standbyActive() {
  StandbyState state = standbyState;
  return state == ST_GPIO || state == ST_BUS || state == ST_WAKE;
}

// PC10 is shared with UART. It must never source current into the host.
// A pull-up on the Pico keeps wake asserted even if the STM32 releases PC10
// before the host enters its wait instruction.
static void standbyLow() {
  digitalWrite(PC10, LOW);
  pinMode(PC10, OUTPUT_OPEN_DRAIN);
}

static void standbyRelease() {
  if (standbyState == ST_TEST_LOW || standbyState == ST_GPIO)
    pinMode(PC10, INPUT);
}

static void standbyCancel() {
  standbyRelease();
  standbyState = ST_READY;
}

// Called in Wire's receive handler. An interrupted probe cannot leave the
// output enabled indefinitely. Only a completed low/high test permits ARM.
static uint8_t standbyRegister(bool write, uint8_t command) {
  uint32_t now = millis();
  if ((standbyState == ST_TEST_LOW || standbyState == ST_TEST_HIGH) &&
      now - standbySince >= 250)
    standbyCancel();
  if (!write) return standbyState;
  switch (command) {
    case ST_CANCEL:
      standbyCancel();
      break;
    case ST_PULL:
      if (standbyState == ST_READY && standbyDimmed()) {
        standbySince = now;
        standbyLow();
        standbyState = ST_TEST_LOW;
      }
      break;
    case ST_RELEASE:
      if (standbyState == ST_TEST_LOW) {
        standbyRelease();
        standbyState = ST_TEST_HIGH;
      }
      break;
    case ST_ARM:
    case ST_POLL:
      if (command == ST_POLL && standbyState == ST_GPIO) {
        standbyRelease();
        standbyState = ST_BUS;
        break;
      }
      if (standbyState != (command == ST_ARM ? ST_TEST_HIGH : ST_READY)) break;
      if (!standbyDimmed()) break;
      standbyDrain = true;
      standbySince = now;
      // A short press between the host's last FIFO read and ARM is a wake.
      if (fifoPowerPending()) standbyState = ST_WAKE;
      else if (command == ST_ARM) {
        standbyLow();
        standbyState = ST_GPIO;
      } else standbyState = ST_BUS;
      fifo_flush();
      break;
  }
  return standbyState;
}

// Called with interrupts disabled by the PMU short-press path. The wake is
// latched until ACK. Never put the same press back into the keyboard FIFO.
static bool standbyPress() {
  if (!standbyActive()) return false;
  standbyRelease();
  standbyState = ST_WAKE;
  return true;
}

static void standbyExpireProbe() {
  if (standbyState != ST_TEST_LOW && standbyState != ST_TEST_HIGH) return;
  noInterrupts();
  standbyRegister(false, 0);
  interrupts();
}
#endif
