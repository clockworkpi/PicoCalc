# picocalc stm32 keyboard
 * STM32F103R8T6

## LCD backlight

Press `Alt+,` to dim the LCD backlight. Repeat to turn it off.
Press `Alt+.` to turn it back on at level 16. Host firmware can also
turn the backlight off by writing zero to `REG_ID_BKL`.
 
## Libraries
* https://github.com/stm32duino/Arduino_Core_STM32/
* https://github.com/cuu/XPowersLib.git branch: stm32f103r8t6

To learn how to compile and flash, please visit [wiki](https://github.com/clockworkpi/PicoCalc/wiki/Setting-Up-Arduino-Development-for-PicoCalc-keyboard)
