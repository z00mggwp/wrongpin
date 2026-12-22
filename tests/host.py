"""Compiles one line at a time for each chip with g++ and looks at what the compiler says."""
import concurrent.futures as cf, re, subprocess, sys

CHIPS = {"esp32": "CONFIG_IDF_TARGET_ESP32", "s2": "CONFIG_IDF_TARGET_ESP32S2", "s3": "CONFIG_IDF_TARGET_ESP32S3",
         "c3": "CONFIG_IDF_TARGET_ESP32C3", "c6": "CONFIG_IDF_TARGET_ESP32C6", "h2": "CONFIG_IDF_TARGET_ESP32H2", "8266": "ESP8266"}
GOOD = None
# Names that the cores define as macros
CORE = ["-DANALOG=0xC0", "-DOUTPUT=3", "-DINPUT=1", "-DTOUCH=1", "-DUSB=1", "-DBOOT=1"]
# chip, line, a part of the message (GOOD: it compiles)
CASES = [
    ("esp32", "PIN_FOR_OUTPUT(LED)", 34, "LED: this pin can only read"),
    ("esp32", "PIN_FOR_OUTPUT(LED)", 25, GOOD),
    ("esp32", "PIN_FOR_OUTPUT(LED)", 2, GOOD),  # the LED on many boards
    ("esp32", "PIN_FOR_OUTPUT(LED)", 24, "the ESP32 has no pin with this number"),
    ("esp32", "PIN_FOR_OUTPUT(LED)", -1, "has no pin with this number"),
    ("esp32", "PIN_FOR_OUTPUT(LED)", 99, "has no pin with this number"),
    ("esp32", "PIN_FOR_OUTPUT(LED)", 7, "wired to the memory"),
    ("esp32", "PIN_FOR_OUTPUT_ANYWAY(LED)", 7, "wired to the memory"),
    ("esp32", "PIN_FOR_OUTPUT(LED)", 1, "the serial port"),
    ("esp32", "PIN_FOR_OUTPUT_ANYWAY(LED)", 1, GOOD),
    ("esp32", "PIN_FOR_BUTTON(LED)", 35, "no pull-up resistor"),
    ("esp32", "PIN_FOR_BUTTON(LED)", 12, "keep the board from starting"),
    ("esp32", "PIN_FOR_BUTTON(LED)", 0, "write PIN_FOR_BUTTON_ANYWAY"),
    ("esp32", "PIN_FOR_BUTTON_ANYWAY(LED)", 0, GOOD),
    ("esp32", "PIN_FOR_INPUT(LED)", 35, GOOD),
    ("esp32", "PIN_FOR_ANALOG(LED)", 4, GOOD),
    ("esp32", "PIN_FOR_ANALOG(LED)", 5, "cannot measure. analogRead()"),
    ("esp32", "PIN_FOR_ANALOG_WITH_WIFI(LED)", 4, "while Wi-Fi is on"),
    ("esp32", "PIN_FOR_ANALOG_WITH_WIFI(LED)", 34, GOOD),
    ("esp32 -DWiFi_h", "PIN_FOR_ANALOG(LED)", 4, "and you use WiFi.h"),
    ("esp32 -DWiFiMode_t=1", "PIN_FOR_ANALOG(LED)", 4, "and you use WiFi.h"),
    ("esp32", "PIN_FOR_OUTPUT(LED)", 16, GOOD),
    ("esp32 -DBOARD_HAS_PSRAM", "PIN_FOR_OUTPUT(LED)", 16, "wired to the memory"),
    ("esp32", "PIN_FOR_TOUCH(LED)", 5, "touchRead() does not work"),
    ("esp32", "PIN_FOR_TOUCH(LED)", 32, GOOD),
    ("esp32", "PIN_FOR_WAKEUP(LED)", 5, "cannot wake the ESP32"),
    ("esp32", "PIN_FOR_RELAY(LED)", 14, "switches on by itself"),
    ("esp32", "PIN_FOR_RELAY(LED)", 26, GOOD),
    ("esp32", "PIN_FOR_PWM(LED)", 34, "can only read"),
    ("s2", "PIN_FOR_OUTPUT(LED)", 46, "can only read"),
    ("s2", "PIN_FOR_OUTPUT(LED)", 23, "has no pin"),
    ("s3", "PIN_FOR_OUTPUT(LED)", 35, GOOD),
    ("s3 -DCONFIG_SPIRAM_MODE_OCT", "PIN_FOR_OUTPUT(LED)", 35, "wired to the memory"),
    ("s3", "PIN_FOR_OUTPUT(LED)", 19, "the USB port"),
    ("s3", "PIN_FOR_ANALOG(LED)", 34, "cannot measure"),
    ("c3", "PIN_FOR_BUTTON(LED)", 9, "keep the board from starting"),
    ("c3", "PIN_FOR_OUTPUT(LED)", 8, GOOD),
    ("c3", "PIN_FOR_OUTPUT(LED)", 14, "wired to the memory"),
    ("c3", "PIN_FOR_OUTPUT(LED)", 22, "has no pin"),
    ("c3", "PIN_FOR_TOUCH(LED)", 4, "touchRead() does not work"),
    ("c6", "PIN_FOR_ANALOG(LED)", 7, "cannot measure"),
    ("h2", "PIN_FOR_ANALOG(LED)", 0, "cannot measure"),
    ("8266", "PIN_FOR_BUTTON(LED)", 16, "no pull-up"),
    ("8266", "PIN_FOR_BUTTON(LED)", 15, "keep the board from starting"),
    ("8266", "PIN_FOR_INTERRUPT(LED)", 16, "attachInterrupt() does not work"),
    ("8266", "PIN_FOR_RELAY(LED)", 14, "switches on by itself"),
    ("8266", "PIN_FOR_RELAY(LED)", 5, GOOD),
    ("8266", "PIN_FOR_OUTPUT(LED)", 17, "can only measure"),
    ("8266", "PIN_FOR_ANALOG(LED)", 17, GOOD),
    ("8266", "PIN_FOR_ANALOG(LED)", 5, "cannot measure"),
    ("esp32", "PINS_ALL_DIFFERENT(LED, 5, 6, 7)", 4, GOOD),
    ("esp32", "PINS_ALL_DIFFERENT(LED, 5, 6, 4)", 4, "same pin: LED, 5, 6, 4"),
    ("esp32", "PINS_ALL_DIFFERENT(LED, 5, 6, 5)", 4, "same pin"),
]


def one(job):
    (chip, line, number, want), std, how = job
    name, *more = chip.split()
    head = f"#define LED {number}\n" if how else f"const int LED = {number};\n"
    code = f'#include "WrongPin.h"\n{head}{line};\nint main() {{ {line}; }}\n'
    r = subprocess.run(["g++", f"-std={std}", "-fsyntax-only", "-Isrc", "-Wall", "-Wextra", f"-D{CHIPS[name]}", *CORE, *more, "-x", "c++", "-"],
                       input=code, capture_output=True, text=True)
    said = re.findall(r"static assertion failed: (.*)", r.stderr)
    errors = r.stderr.count("error:")
    if want is GOOD:
        ok = r.returncode == 0 and not r.stderr
    else:
        # Exactly one reason, once in each place, and it names the pin as the user did
        ok = len(set(said)) == 1 and want in said[0] and errors == 2
        ok = ok and (line.startswith("PINS") or said[0].startswith("LED: "))
    return ok, f"{chip} {line} LED={number} {std}: {r.stderr[:400]}"


jobs = [(c, std, how) for c in CASES for std in ("c++11", "c++17", "c++20") for how in (0, 1)]
with cf.ThreadPoolExecutor() as pool:
    results = list(pool.map(one, jobs))
bad = [text for ok, text in results if not ok]
print("\n".join(bad))
# A chip that is not known: a warning, and nothing else
r = subprocess.run(["g++", "-std=c++11", "-fsyntax-only", "-Isrc", "-x", "c++", "-"], input='#include "WrongPin.h"\nPIN_FOR_OUTPUT(99);\nPIN_FOR_RELAY(1);\n', capture_output=True, text=True)
if r.returncode or "does not know this chip" not in r.stderr:
    bad.append("unknown chip"); print("unknown chip:", r.stderr)
print(f"{len(jobs) + 1} compiled, {len(bad)} wrong")
sys.exit(bool(bad))
