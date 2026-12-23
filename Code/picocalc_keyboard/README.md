# picocalc stm32 keyboard
 * STM32F103R8T6
 
## Libraries
* https://github.com/stm32duino/Arduino_Core_STM32/
* https://github.com/cuu/XPowersLib.git branch: stm32f103r8t6

To learn how to compile and flash, please visit [wiki](https://github.com/clockworkpi/PicoCalc/wiki/Setting-Up-Arduino-Development-for-PicoCalc-keyboard)

## Software shutdown

Save your work before shutting down. The host writes the delay in seconds
to `REG_ID_OFF` (I²C register `0x0e`). Requests for zero or one second
still wait two seconds. Longer delays are honored. The controller ignores
further requests during the countdown. This minimum applies only to
software requests. A long press of ON/OFF still shuts down the PicoCalc.
