// Say what each pin is for. If one cannot do it, the sketch does not compile and tells you why.
// Try it: set LED_PIN to 34 on an ESP32, or to 1 on an Uno.
#include <WrongPin.h>

#if defined(ARDUINO_ARCH_ESP8266)
const int LED_PIN = 5, BUTTON_PIN = 14, SENSOR_PIN = A0;
#elif defined(CONFIG_IDF_TARGET_ESP32)
const int LED_PIN = 25, BUTTON_PIN = 27, SENSOR_PIN = 34;
#elif defined(ARDUINO_ARCH_ESP32)
const int LED_PIN = 4, BUTTON_PIN = 10, SENSOR_PIN = 3;
#else
const int LED_PIN = 9, BUTTON_PIN = 2, SENSOR_PIN = A0;
#endif

PIN_FOR_PWM(LED_PIN);
PIN_FOR_BUTTON(BUTTON_PIN);
PIN_FOR_ANALOG(SENSOR_PIN);
PINS_ALL_DIFFERENT(LED_PIN, BUTTON_PIN, SENSOR_PIN);

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  analogWrite(LED_PIN, pressed ? 255 : analogRead(SENSOR_PIN) / 16);
  delay(20);
}
