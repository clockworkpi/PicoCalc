#include "battery.h"

static unsigned int low_bat_count = 0;
static bool chargingIndicator;
static bool criticalBattery;

// Called in the foreground only. CHGLED is on the PMU's I2C bus, while the
// green LED is active-low on PC13. Both share the same light pipe.
static void updateIndicators(bool refresh) {
  static uint8_t lastMode = XPOWERS_CHG_LED_CTRL_CHG;
  static bool greenOn = true;
  const bool asleep = standbyActive();
  uint8_t mode = XPOWERS_CHG_LED_OFF;
  bool green = true;
  if (chargingIndicator) {
    mode = XPOWERS_CHG_LED_BLINK_1HZ;
  } else if (low_bat_count) {
    green = false;
    if (criticalBattery) mode = XPOWERS_CHG_LED_BLINK_4HZ;
    else mode = asleep ? XPOWERS_CHG_LED_BLINK_1HZ : XPOWERS_CHG_LED_ON;
  } else if (asleep) {
    // Two 100 ms ticks per second. No delay in the power-button path.
    green = (millis() - standbySince) % 1000U < 200U;
  }
  if (refresh || green != greenOn) {
    digitalWrite(PC13, green ? LOW : HIGH);
    greenOn = green;
  }
  if (pmu_online && (refresh || mode != lastMode)) {
    PMU.setChargingLedMode(mode);
    lastMode = mode;
  }
}

void indicator_led_on(){
    digitalWrite(PC13, LOW);
}

void indicator_led_off(){
    digitalWrite(PC13, HIGH);
}

void flash_one_time(int ts,int restore_status) {
    for(int i=0;i<ts;i++) {
      indicator_led_on();
      delay(400);
      indicator_led_off();
      delay(200);
    }
    digitalWrite(PC13,restore_status);
}

void show_bat_segs(){
  if(!PMU.isBatteryConnect()) return;

  int pcnt =  PMU.getBatteryPercent();
  int last_d201_status = digitalRead(PC13);
  
  if(pcnt >0 && pcnt < 33) {
    //show one time
    flash_one_time(1,last_d201_status);
  }else if(pcnt >= 33 && pcnt <66){
    //show 2 times
     flash_one_time(2,last_d201_status);   
  }else if(pcnt >=66 && pcnt <= 100){
    //show 3 times
     flash_one_time(3,last_d201_status);
  }
  
  if(PMU.isCharging()){
    start_chg();
  }

}

void low_bat() {
  // Use one sample for the host, the indicator and the cutoff counter.
  const int pcnt = PMU.getBatteryPercent();
  chargingIndicator = pcnt >= 0 && PMU.isCharging();
  reg_set_value(REG_ID_BAT, pcnt < 0 ? 0 : pcnt | (chargingIndicator ? 0x80 : 0));
  criticalBattery = pcnt >= 0 && pcnt <= 1;
  if (pcnt >= 0 && pcnt <= LOW_BAT_VAL) {
    ++low_bat_count;
    // Keep the original shutdown policy independent of the indicator.
    if (pcnt == 0 && low_bat_count >= 4) PMU.shutdown();
  } else {
    low_bat_count = 0;
  }
  updateIndicators(true);
}

void start_chg() {
  chargingIndicator = true;
  updateIndicators(true);
}

void stop_chg() {
  low_bat();
}
