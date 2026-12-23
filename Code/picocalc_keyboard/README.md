# picocalc stm32 keyboard
 * STM32F103R8T6

## LCD backlight

Press `Alt+,` to dim the LCD backlight one step at a time until it turns
off. Press `Alt+.` to turn it back on at level 16. At power-on the
controller starts at 16 until the host applies its settings.
The host can also write zero to `REG_ID_BKL` over I²C. The keyboard
backlight is independent.
 
## Libraries
* https://github.com/stm32duino/Arduino_Core_STM32/
* https://github.com/cuu/XPowersLib.git branch: stm32f103r8t6

To learn how to compile and flash, please visit [wiki](https://github.com/clockworkpi/PicoCalc/wiki/Setting-Up-Arduino-Development-for-PicoCalc-keyboard)
