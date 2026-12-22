#!/bin/bash
# board.sh FQBN CORE GOOD_SKETCH... : on a real core the example compiles and a wrong pin is explained
set -eo pipefail
fqbn=$1; core=$2; bad=0; T=$(mktemp -d)
build() { arduino-cli compile -b "$fqbn" --library . --warnings all "$1" > "$T/log" 2>&1; }
good() { if build "$1"; then echo "ok   $1"; else echo "FAIL $1"; grep -E "error|warning" "$T/log" | head -20; bad=1; fi; }
# line, part of the message
wrong() {
  mkdir -p "$T/Wrong"; printf '%s\n#include <WrongPin.h>\nconst int MY_PIN = %s;\n%s;\nvoid setup() {}\nvoid loop() {}\n' "$4" "$1" "$2" > "$T/Wrong/Wrong.ino"
  if build "$T/Wrong"; then echo "FAIL $2 $1 compiled"; bad=1
  elif grep -q "MY_PIN: .*$3" "$T/log"; then echo "ok   $2 $1"; grep "static assertion" "$T/log" | head -1
  else echo "FAIL $2 $1"; tail -20 "$T/log"; bad=1; fi
}
good examples/CheckMyPins
case $core in
  esp32*) python3 tests/agree.py "$core" "$T/Agree"; good "$T/Agree" ;;
esac
case $core in
  esp32) printf "#include <WiFi.h>\n#include <WrongPin.h>\nPIN_FOR_ANALOG(34);\nvoid setup() {}\nvoid loop() {}\n" > "$T/Wifi.ino"; mkdir -p "$T/Wifi"; mv "$T/Wifi.ino" "$T/Wifi"; good "$T/Wifi"; wrong 34 "PIN_FOR_OUTPUT(MY_PIN)" "can only read"; wrong 4 "PIN_FOR_ANALOG(MY_PIN)" "you use WiFi.h" "#include <WiFi.h>" ;;
  esp8266) wrong D0 "PIN_FOR_BUTTON(MY_PIN)" "no pull-up" ;;
  uno) wrong 1 "PIN_FOR_OUTPUT(MY_PIN)" "serial port"; wrong 4 "PIN_FOR_PWM(MY_PIN)" "no PWM"; wrong 7 "PIN_FOR_INTERRUPT(MY_PIN)" "attachInterrupt"; wrong 20 "PIN_FOR_OUTPUT(MY_PIN)" "has no pin"; wrong 5 "PIN_FOR_ANALOG(MY_PIN)" "cannot measure" ;;
  nano) wrong A6 "PIN_FOR_BUTTON(MY_PIN)" "can only measure" ;;
  mega) wrong 20 "PIN_FOR_PWM(MY_PIN)" "no PWM"; wrong 70 "PIN_FOR_OUTPUT(MY_PIN)" "has no pin" ;;
  leonardo) wrong 4 "PIN_FOR_INTERRUPT(MY_PIN)" "attachInterrupt" ;;
esac
exit $bad
