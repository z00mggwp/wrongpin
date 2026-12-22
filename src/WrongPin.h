// WrongPin: tells you while compiling that a pin cannot do what you want.
// https://github.com/z00mggwp/wrongpin, MIT license
//
//   const int BUTTON = 34;
//   PIN_FOR_BUTTON(BUTTON);   // error: BUTTON: this pin has no pull-up resistor ...
//
// It uses no memory and no time on the board: everything happens in the compiler.
#pragma once

#ifdef ARDUINO
#include <Arduino.h>
#endif

namespace wrongpin {

typedef unsigned long long Set;
constexpr Set pin(int p) { return p < 0 || p > 63 ? 0 : 1ULL << p; }
constexpr Set range(int a, int b) { return a > b ? 0 : pin(a) | range(a + 1, b); }

// The tables come from the ESP-IDF programming guide (GPIO, for each chip) and the datasheets
// (boot configuration). The tests compare them with the definitions in the ESP32 core.

#if defined(CONFIG_IDF_TARGET_ESP32)
#define WRONGPIN_CHIP "the ESP32"
constexpr Set WP_EXISTS = range(0, 19) | range(21, 23) | range(25, 27) | range(32, 39);
#ifdef BOARD_HAS_PSRAM
constexpr Set WP_FLASH = range(6, 11) | pin(16) | pin(17);
#else
constexpr Set WP_FLASH = range(6, 11);
#endif
constexpr Set WP_INPUT_ONLY = range(34, 39), WP_NO_PULLUP = range(34, 39);
constexpr Set WP_ANALOG = range(32, 39), WP_ANALOG_NO_WIFI = pin(0) | pin(2) | pin(4) | range(12, 15) | range(25, 27);
constexpr Set WP_TOUCH = pin(0) | pin(2) | pin(4) | range(12, 15) | pin(27) | pin(32) | pin(33);
constexpr Set WP_WAKEUP = pin(0) | pin(2) | pin(4) | range(12, 15) | range(25, 27) | range(32, 39);
constexpr Set WP_BOOT = pin(0) | pin(2) | pin(12), WP_SERIAL_PINS = pin(1) | pin(3), WP_USB = 0;
constexpr Set WP_LOUD = pin(0) | pin(1) | pin(3) | pin(5) | pin(14) | pin(15);
#define WRONGPIN_LOUD 1

#elif defined(CONFIG_IDF_TARGET_ESP32S2)
#define WRONGPIN_CHIP "the ESP32-S2"
constexpr Set WP_EXISTS = range(0, 21) | range(26, 46), WP_FLASH = range(26, 32);
constexpr Set WP_INPUT_ONLY = pin(46), WP_NO_PULLUP = pin(46);
constexpr Set WP_ANALOG = range(1, 10), WP_ANALOG_NO_WIFI = range(11, 20);
constexpr Set WP_TOUCH = range(1, 14), WP_WAKEUP = range(0, 21);
constexpr Set WP_BOOT = pin(0) | pin(45) | pin(46), WP_SERIAL_PINS = pin(43) | pin(44), WP_USB = pin(19) | pin(20), WP_LOUD = 0;

#elif defined(CONFIG_IDF_TARGET_ESP32S3)
#define WRONGPIN_CHIP "the ESP32-S3"
constexpr Set WP_EXISTS = range(0, 21) | range(26, 48);
#if defined(CONFIG_SPIRAM_MODE_OCT) || defined(CONFIG_ESPTOOLPY_OCT_FLASH)
constexpr Set WP_FLASH = range(26, 37);
#else
constexpr Set WP_FLASH = range(26, 32);
#endif
constexpr Set WP_INPUT_ONLY = 0, WP_NO_PULLUP = 0;
constexpr Set WP_ANALOG = range(1, 10), WP_ANALOG_NO_WIFI = range(11, 20);
constexpr Set WP_TOUCH = range(1, 14), WP_WAKEUP = range(0, 21);
constexpr Set WP_BOOT = pin(0) | pin(45) | pin(46), WP_SERIAL_PINS = pin(43) | pin(44), WP_USB = pin(19) | pin(20), WP_LOUD = 0;

#elif defined(CONFIG_IDF_TARGET_ESP32C3)
#define WRONGPIN_CHIP "the ESP32-C3"
constexpr Set WP_EXISTS = range(0, 21), WP_FLASH = range(12, 17), WP_INPUT_ONLY = 0, WP_NO_PULLUP = 0;
constexpr Set WP_ANALOG = range(0, 4), WP_ANALOG_NO_WIFI = pin(5), WP_TOUCH = 0, WP_WAKEUP = range(0, 5);
constexpr Set WP_BOOT = pin(2) | pin(8) | pin(9), WP_SERIAL_PINS = pin(20) | pin(21), WP_USB = pin(18) | pin(19), WP_LOUD = 0;

#elif defined(CONFIG_IDF_TARGET_ESP32C6)
#define WRONGPIN_CHIP "the ESP32-C6"
constexpr Set WP_EXISTS = range(0, 30), WP_FLASH = range(24, 30), WP_INPUT_ONLY = 0, WP_NO_PULLUP = 0;
constexpr Set WP_ANALOG = range(0, 6), WP_ANALOG_NO_WIFI = 0, WP_TOUCH = 0, WP_WAKEUP = range(0, 7);
constexpr Set WP_BOOT = pin(8) | pin(9), WP_SERIAL_PINS = pin(16) | pin(17), WP_USB = pin(12) | pin(13), WP_LOUD = 0;

#elif defined(CONFIG_IDF_TARGET_ESP32H2)
#define WRONGPIN_CHIP "the ESP32-H2"
constexpr Set WP_EXISTS = range(0, 27), WP_FLASH = range(15, 21), WP_INPUT_ONLY = 0, WP_NO_PULLUP = 0;
constexpr Set WP_ANALOG = range(1, 5), WP_ANALOG_NO_WIFI = 0, WP_TOUCH = 0, WP_WAKEUP = range(7, 14);
constexpr Set WP_BOOT = pin(8) | pin(9), WP_SERIAL_PINS = pin(23) | pin(24), WP_USB = pin(26) | pin(27), WP_LOUD = 0;

#elif defined(ARDUINO_ARCH_ESP8266) || defined(ESP8266)
#define WRONGPIN_CHIP "the ESP8266"
// 17 is A0, which can only measure
constexpr Set WP_EXISTS = range(0, 17), WP_FLASH = range(6, 11), WP_INPUT_ONLY = 0, WP_NO_PULLUP = pin(16);
constexpr Set WP_ANALOG = pin(17), WP_ANALOG_NO_WIFI = 0, WP_TOUCH = 0, WP_WAKEUP = pin(16);
constexpr Set WP_BOOT = pin(0) | pin(2) | pin(15), WP_SERIAL_PINS = pin(1) | pin(3), WP_USB = 0;
constexpr Set WP_LOUD = range(0, 3) | range(12, 16);
#define WRONGPIN_LOUD 1
constexpr bool analogOnly(int p) { return p == 17; }
constexpr bool interrupt(int p) { return p != 16; }
#define WRONGPIN_OWN 1

#elif defined(__AVR_ATmega328P__) || defined(__AVR_ATmega168__) || defined(__AVR_ATmega2560__) || defined(__AVR_ATmega1280__) || defined(__AVR_ATmega32U4__)
#define WRONGPIN_CHIP "this Arduino"
#define WRONGPIN_AVR 1

#else
#define WRONGPIN_UNKNOWN 1
#warning "WrongPin does not know this chip yet, so it checks nothing. Please tell: https://github.com/z00mggwp/wrongpin/issues"
#endif

#if defined(WRONGPIN_AVR)
#if defined(__AVR_ATmega328P__) || defined(__AVR_ATmega168__)
// The Nano has two more pins, A6 and A7, that can only measure
constexpr bool analogOnly(int p) { return NUM_ANALOG_INPUTS > 6 && (p == 20 || p == 21); }
#else
constexpr bool analogOnly(int) { return false; }
#endif
constexpr bool exists(int p) { return (p >= 0 && p < NUM_DIGITAL_PINS) || analogOnly(p); }
constexpr bool analog(int p) { return exists(p) && p >= PIN_A0; }
constexpr bool pwm(int p) { return exists(p) && !analogOnly(p) && digitalPinHasPWM(p); }
constexpr bool interrupt(int p) { return digitalPinToInterrupt(p) != NOT_AN_INTERRUPT; }
#ifdef __AVR_ATmega32U4__
constexpr bool serial(int) { return false; }
#else
constexpr bool serial(int p) { return p == 0 || p == 1; }
#endif
constexpr bool flash(int) { return false; }
constexpr bool inputOnly(int) { return false; }
constexpr bool pullup(int) { return true; }
constexpr bool analogNoWifi(int) { return false; }
constexpr bool touch(int) { return false; }
constexpr bool wakeup(int p) { return interrupt(p); }
constexpr bool boot(int) { return false; }
constexpr bool usb(int) { return false; }
constexpr bool loud(int) { return false; }
#elif !defined(WRONGPIN_UNKNOWN)
constexpr bool in(Set s, int p) { return (s & pin(p)) != 0; }
constexpr bool exists(int p) { return in(WP_EXISTS, p); }
constexpr bool flash(int p) { return in(WP_FLASH, p); }
constexpr bool inputOnly(int p) { return in(WP_INPUT_ONLY, p); }
constexpr bool pullup(int p) { return !in(WP_NO_PULLUP, p); }
constexpr bool analog(int p) { return in(WP_ANALOG | WP_ANALOG_NO_WIFI, p); }
constexpr bool analogNoWifi(int p) { return in(WP_ANALOG_NO_WIFI, p); }
constexpr bool touch(int p) { return in(WP_TOUCH, p); }
constexpr bool wakeup(int p) { return in(WP_WAKEUP, p); }
constexpr bool boot(int p) { return in(WP_BOOT, p); }
constexpr bool serial(int p) { return in(WP_SERIAL_PINS, p); }
constexpr bool usb(int p) { return in(WP_USB, p); }
constexpr bool loud(int p) { return in(WP_LOUD, p); }
constexpr bool pwm(int) { return true; }
#ifndef WRONGPIN_OWN
constexpr bool analogOnly(int) { return false; }
constexpr bool interrupt(int) { return true; }
#endif
#endif

constexpr bool different() { return true; }
constexpr bool notIn(int) { return true; }
template <class... More> constexpr bool notIn(int a, int b, More... more) { return a != b && notIn(a, more...); }
template <class... More> constexpr bool different(int a, More... more) { return notIn(a, more...) && different(more...); }

// Was WiFi.h included before this file? Then every analog pin is checked for it.
#if defined(WiFi_h) || defined(WiFiMode_t)  // core 2, core 3 and newer
constexpr bool WP_WIFI = true;
#else
constexpr bool WP_WIFI = false;
#endif

}  // namespace wrongpin

#define PINS_ALL_DIFFERENT(...) static_assert(wrongpin::different(__VA_ARGS__), "Two of these have the same pin: " #__VA_ARGS__)

#ifdef WRONGPIN_UNKNOWN
#define WRONGPIN_NOTHING static_assert(true, "")
#define PIN_FOR_OUTPUT(p) WRONGPIN_NOTHING
#define PIN_FOR_OUTPUT_ANYWAY(p) WRONGPIN_NOTHING
#define PIN_FOR_INPUT(p) WRONGPIN_NOTHING
#define PIN_FOR_INPUT_ANYWAY(p) WRONGPIN_NOTHING
#define PIN_FOR_BUTTON(p) WRONGPIN_NOTHING
#define PIN_FOR_BUTTON_ANYWAY(p) WRONGPIN_NOTHING
#define PIN_FOR_ANALOG(p) WRONGPIN_NOTHING
#define PIN_FOR_ANALOG_WITH_WIFI(p) WRONGPIN_NOTHING
#define PIN_FOR_PWM(p) WRONGPIN_NOTHING
#define PIN_FOR_INTERRUPT(p) WRONGPIN_NOTHING
#define PIN_FOR_TOUCH(p) WRONGPIN_NOTHING
#define PIN_FOR_WAKEUP(p) WRONGPIN_NOTHING
#define PIN_FOR_RELAY(p) WRONGPIN_NOTHING
#else

// p is the pin, n its name as you wrote it
#define WRONGPIN_REAL(p, n) \
  static_assert(wrongpin::exists(p), n ": " WRONGPIN_CHIP " has no pin with this number."); \
  static_assert(!wrongpin::flash(p), n ": this pin is wired to the memory with your program. The board crashes when you use it.")
#define WRONGPIN_DIGITAL(p, n) \
  WRONGPIN_REAL(p, n); \
  static_assert(!wrongpin::analogOnly(p), n ": this pin can only measure with analogRead(), it is never HIGH or LOW.")
#define WRONGPIN_FREE(p, n, again) \
  static_assert(!wrongpin::serial(p), n ": this pin is the serial port. Uploads and Serial.print() get in the way. If you want that, write " again "."); \
  static_assert(!wrongpin::usb(p), n ": this pin is the USB port of the chip. Uploads over USB may stop working. If you want that, write " again ".")
#define WRONGPIN_BOOTS(p, n, again) \
  static_assert(!wrongpin::boot(p), n ": the chip reads this pin while it starts. A button or sensor here can keep the board from starting. If you know that yours does not, write " again ".")
#define WRONGPIN_OUT(p, n) \
  WRONGPIN_DIGITAL(p, n); \
  static_assert(!wrongpin::inputOnly(p), n ": this pin can only read. It cannot switch anything on.")
#define WRONGPIN_PULL(p, n) \
  WRONGPIN_DIGITAL(p, n); \
  static_assert(wrongpin::pullup(p), n ": this pin has no pull-up resistor, INPUT_PULLUP does nothing. Take another pin, or add a resistor of 10k to 3.3 V and write PIN_FOR_INPUT.")
#define WRONGPIN_MEASURE(p, n) \
  WRONGPIN_REAL(p, n); \
  static_assert(!wrongpin::exists(p) || wrongpin::flash(p) || wrongpin::analog(p), n ": this pin cannot measure. analogRead() needs an analog pin.")

// An LED, a relay, the data line of a display ...
#define PIN_FOR_OUTPUT(p) WRONGPIN_OUT(p, #p); WRONGPIN_FREE(p, #p, "PIN_FOR_OUTPUT_ANYWAY")
#define PIN_FOR_OUTPUT_ANYWAY(p) WRONGPIN_OUT(p, #p)
// A sensor that says HIGH or LOW
#define PIN_FOR_INPUT(p) WRONGPIN_DIGITAL(p, #p); WRONGPIN_FREE(p, #p, "PIN_FOR_INPUT_ANYWAY"); WRONGPIN_BOOTS(p, #p, "PIN_FOR_INPUT_ANYWAY")
#define PIN_FOR_INPUT_ANYWAY(p) WRONGPIN_DIGITAL(p, #p)
// A button to GND, with INPUT_PULLUP
#define PIN_FOR_BUTTON(p) WRONGPIN_PULL(p, #p); WRONGPIN_FREE(p, #p, "PIN_FOR_BUTTON_ANYWAY"); WRONGPIN_BOOTS(p, #p, "PIN_FOR_BUTTON_ANYWAY")
#define PIN_FOR_BUTTON_ANYWAY(p) WRONGPIN_PULL(p, #p)
// analogRead()
#define PIN_FOR_ANALOG_WITH_WIFI(p) \
  WRONGPIN_MEASURE(p, #p); \
  static_assert(!wrongpin::analogNoWifi(p), #p ": this pin cannot measure while Wi-Fi is on.")
#define PIN_FOR_ANALOG(p) \
  WRONGPIN_MEASURE(p, #p); \
  static_assert(!wrongpin::WP_WIFI || !wrongpin::analogNoWifi(p), #p ": this pin cannot measure while Wi-Fi is on, and you use WiFi.h.")
// analogWrite()
#define PIN_FOR_PWM(p) \
  WRONGPIN_OUT(p, #p); WRONGPIN_FREE(p, #p, "PIN_FOR_OUTPUT_ANYWAY"); \
  static_assert(!wrongpin::exists(p) || wrongpin::analogOnly(p) || wrongpin::pwm(p), #p ": this pin has no PWM. analogWrite() only switches it on or off. Take a pin with a ~ on the board.")
// attachInterrupt()
#define PIN_FOR_INTERRUPT(p) \
  WRONGPIN_DIGITAL(p, #p); WRONGPIN_FREE(p, #p, "PIN_FOR_INPUT_ANYWAY"); WRONGPIN_BOOTS(p, #p, "PIN_FOR_INPUT_ANYWAY"); \
  static_assert(!wrongpin::exists(p) || wrongpin::analogOnly(p) || wrongpin::interrupt(p), #p ": attachInterrupt() does not work with this pin.")
// touchRead()
#define PIN_FOR_TOUCH(p) \
  WRONGPIN_REAL(p, #p); \
  static_assert(!wrongpin::exists(p) || wrongpin::touch(p), #p ": touchRead() does not work with this pin of " WRONGPIN_CHIP ".")
// Waking the chip from deep sleep
#define PIN_FOR_WAKEUP(p) \
  WRONGPIN_REAL(p, #p); \
  static_assert(!wrongpin::exists(p) || wrongpin::wakeup(p), #p ": this pin cannot wake " WRONGPIN_CHIP " from deep sleep.")
// Something that must not twitch while the board starts
#ifdef WRONGPIN_LOUD
#define PIN_FOR_RELAY(p) \
  WRONGPIN_OUT(p, #p); WRONGPIN_FREE(p, #p, "PIN_FOR_OUTPUT_ANYWAY"); \
  static_assert(!wrongpin::loud(p), #p ": this pin is HIGH for a moment while the board starts. A relay or motor here switches on by itself.")
#else
#define PIN_FOR_RELAY(p) WRONGPIN_OUT(p, #p); WRONGPIN_FREE(p, #p, "PIN_FOR_OUTPUT_ANYWAY")
#endif

#endif
