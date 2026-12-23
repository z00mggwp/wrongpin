> **Note:** This project is no longer actively developed. The code and releases stay available.

# WrongPin

**Your ESP32 does not start with the button connected? The sensor reads nonsense as soon as Wi-Fi is on? The relay clicks at every reset? Wrong pin.**

WrongPin is an Arduino library that tells you so while compiling, and why:

```cpp
#include <WrongPin.h>

const int BUTTON = 34;
PIN_FOR_BUTTON(BUTTON);
```

```
error: static assertion failed: BUTTON: this pin has no pull-up resistor, INPUT_PULLUP does nothing.
Take another pin, or add a resistor of 10k to 3.3 V and write PIN_FOR_INPUT.
```

It takes no memory and no time on the board. The compiler does all of it.

## Install

Download `WrongPin.zip` from the [newest release](https://github.com/z00mggwp/wrongpin/releases/latest). In the Arduino IDE: **Sketch > Include Library > Add .ZIP Library**.

PlatformIO: `lib_deps = https://github.com/z00mggwp/wrongpin.git`

## Say what the pin is for

| Write | For | Also checks |
| --- | --- | --- |
| `PIN_FOR_OUTPUT(LED)` | an LED, a data line | that the pin can switch something on |
| `PIN_FOR_RELAY(PUMP)` | a relay, a motor | that it does not switch on by itself at the start (ESP32 and ESP8266) |
| `PIN_FOR_PWM(LED)` | `analogWrite()` | that the pin has PWM |
| `PIN_FOR_INPUT(DOOR)` | a sensor that says HIGH or LOW | that it cannot keep the board from starting |
| `PIN_FOR_BUTTON(BUTTON)` | a button to GND | the same, and the pull-up resistor |
| `PIN_FOR_INTERRUPT(WHEEL)` | `attachInterrupt()` | the same as INPUT, and the interrupt |
| `PIN_FOR_ANALOG(LIGHT)` | `analogRead()` | that it measures, also with Wi-Fi when `WiFi.h` is included above |
| `PIN_FOR_ANALOG_WITH_WIFI(LIGHT)` | the same, for ESP-NOW and others | that it measures while Wi-Fi is on |
| `PIN_FOR_TOUCH(PAD)` | `touchRead()` | |
| `PIN_FOR_WAKEUP(PIR)` | waking from deep sleep | |
| `PINS_ALL_DIFFERENT(LED, BUTTON, PUMP)` | all your pins | that no pin is used twice |

Each of them also finds pins that do not exist and pins that are wired to the flash memory.

The pin must be a `const int`, a `constexpr` or a `#define`.

**You know what you do?** The boot button on GPIO 0 is a fine button. Write `PIN_FOR_BUTTON_ANYWAY(0)`, and only what is impossible stays an error. The same goes for `PIN_FOR_OUTPUT_ANYWAY` and `PIN_FOR_INPUT_ANYWAY`.

## Boards

ESP32, ESP32-S2, S3, C3, C6 and H2, ESP8266, Arduino Uno, Nano, Mega and Leonardo. On any other chip you get one warning, and nothing is checked.

The tables come from Espressif's programming guide and datasheets. For the ESP32 family, every change compares them pin by pin with the ESP32 core: which pins exist, can switch, measure, feel a touch and wake the chip.

## What it does not know

- **Your board.** A pin can exist on the chip and still be missing on your board, or be taken by its camera, display or LED.
- **Pins that change while the sketch runs**, such as `int pins[] = {4, 5}` in a loop.
- **PSRAM, unless the board says so.** On an ESP32 with PSRAM, choose it in the Tools menu. Then pins 16 and 17 are checked too.

MIT
