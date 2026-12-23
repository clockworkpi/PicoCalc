# picocalc stm32 keyboard
 * STM32F103R8T6
 
## Libraries
* https://github.com/stm32duino/Arduino_Core_STM32/
* https://github.com/cuu/XPowersLib.git branch: stm32f103r8t6

To learn how to compile and flash, please visit [wiki](https://github.com/clockworkpi/PicoCalc/wiki/Setting-Up-Arduino-Development-for-PicoCalc-keyboard)

## Software shutdown

In one I²C write to address `0x1f`, send `0x8e` followed by the delay
in seconds. The controller waits at least two seconds and ignores
further shutdown requests during the countdown.
