# picocalc stm32 keyboard
 * STM32F103R8T6
 
## Libraries
* https://github.com/stm32duino/Arduino_Core_STM32/
* https://github.com/cuu/XPowersLib.git branch: stm32f103r8t6

To learn how to compile and flash, please visit [wiki](https://github.com/clockworkpi/PicoCalc/wiki/Setting-Up-Arduino-Development-for-PicoCalc-keyboard)

## Software shutdown

In one I²C write to address `0x1f`, send `0x8e` followed by the delay
in seconds. As before, the controller waits at least six seconds and
uses the last requested delay received before the countdown starts.

For a two-second delay, save your work first. Select `28` and check
for the exact reply `28 A2`. Only then send `A8 02` once in a single
write (reply `28 02`). A pending request cannot be shortened or restarted
by this command. If the probe fails, use the original command. If the
write result is uncertain, do not send a second request. All wire values
are hexadecimal.
