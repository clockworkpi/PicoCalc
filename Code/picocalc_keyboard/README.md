# picocalc stm32 keyboard
 * STM32F103R8T6

## LCD backlight

Press `Alt+,` to dim the LCD backlight. Repeat to turn it off.
Press `Alt+.` to turn it back on at level 16. The LCD starts at 16
and the keyboard backlight starts off.

At I²C address `0x1f`, read register `05` for the actual LCD level.
Writing `85 00` still selects 16 so older hosts can restore saved levels.
To turn only the LCD backlight off, select `29` and check for the exact
reply `29 B0` first. Then write `A9 00` in one transaction (reply `29 00`).
Use `85` with a visible level to restore it. All wire values are hexadecimal.
 
## Libraries
* https://github.com/stm32duino/Arduino_Core_STM32/
* https://github.com/cuu/XPowersLib.git branch: stm32f103r8t6

To learn how to compile and flash, please visit [wiki](https://github.com/clockworkpi/PicoCalc/wiki/Setting-Up-Arduino-Development-for-PicoCalc-keyboard)
