# picocalc stm32 keyboard
 * STM32F103R8T6
 
## Standby

With compatible host firmware, tap ON/OFF to wake the PicoCalc from
standby. Other keys cannot wake it. The controller mutes the speakers
during standby and checks the headphone jack again on wake. Holding
ON/OFF shuts down the PicoCalc and discards unsaved work.

On battery, the front light stays on while awake and flashes once a
second in standby. It is green above 20% and yellow from 2% to 20%.
At 1% or less it flashes yellow four times a second in both modes.
While charging, green stays on and yellow flashes once a second.

### Host firmware

By default, a short press of ON/OFF still goes to the keyboard FIFO.
To use standby, request zero for both backlights and check that I²C
register `0x0f` returns `0f d0` before sending standby commands.
See [standby.h](standby.h) for the PC10/GP9 wake handshake and the I²C
polling option.

## Libraries
* https://github.com/stm32duino/Arduino_Core_STM32/
* https://github.com/cuu/XPowersLib.git branch: stm32f103r8t6

To learn how to compile and flash, please visit [wiki](https://github.com/clockworkpi/PicoCalc/wiki/Setting-Up-Arduino-Development-for-PicoCalc-keyboard)
