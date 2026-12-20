
#include "backlight.h"

#define KBD_BACKLIGHT_SEG 4
uint8_t kbd_backlight_segs[KBD_BACKLIGHT_SEG] = {20,40,80,110};
uint8_t kbd_backlight_offset = 0;

void lcd_backlight_update_reg() {

  uint8_t val;

  val = reg_get_value(REG_ID_BKL);
  val = val & 0xff;
  
  analogWriteFrequency(10000); 
  analogWrite(PA8, val);

}

void lcd_backlight_update(int v) {
  int val;

  val = reg_get_value(REG_ID_BKL);
  val += v;
  // Zero is a real off level. Preserve the old quantisation for nonzero
  // requests, including 1..15, and saturate repeated Alt+, at zero.
  if (val <= 0) val = 0;
  else if (val < LCD_BACKLIGHT_STEP) val = LCD_BACKLIGHT_STEP;
  else val = (val / LCD_BACKLIGHT_STEP) * LCD_BACKLIGHT_STEP;
  if(val > 240) val = 240;
 
  analogWriteFrequency(10000); 
  analogWrite(PA8, val);  
  reg_set_value(REG_ID_BKL,val);
}

void kbd_backlight_update(int v){
  int val;

  val = reg_get_value(REG_ID_BK2);
  val += v;
  val = ( val / KBD_BACKLIGHT_STEP ) * KBD_BACKLIGHT_STEP;
  if(val < KBD_BACKLIGHT_STEP) val = 0;
  if(val > 240) val = 0;
 
  analogWriteFrequency(10000); 
  analogWrite(PC8, val);  
  reg_set_value(REG_ID_BK2,val);
}

void kbd_backlight_update_offset(){
  int val;
  kbd_backlight_offset++;
  kbd_backlight_offset =  kbd_backlight_offset % KBD_BACKLIGHT_SEG;
  
  val = reg_get_value(REG_ID_BK2);
  val += kbd_backlight_segs[kbd_backlight_offset];
  if(val < 0x20) val = 0;
  if(val > 0xf0) val = 0;
 
  analogWriteFrequency(10000); 
  analogWrite(PC8, val);  
  reg_set_value(REG_ID_BK2,val);
}
