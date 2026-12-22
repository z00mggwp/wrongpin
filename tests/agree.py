"""Writes a sketch that compares the tables pin by pin with the ESP32 core: agree.py CHIP FOLDER"""
import pathlib, sys

chip, folder = sys.argv[1], pathlib.Path(sys.argv[2])
rtc = chip in ("esp32", "esp32s2", "esp32s3")
out = ["#include <WrongPin.h>", '#include "soc/soc_caps.h"', '#include "soc/adc_channel.h"']
if rtc:
    out += ['#include "soc/rtc_io_channel.h"', "#if __has_include(<hal/touch_sensor_channel.h>)  // since core 4", "#include <hal/touch_sensor_channel.h>",
            "#else", "#include <soc/touch_sensor_channel.h>", "#endif"]
elif chip == "esp32h2":
    out.append('#include "soc/rtc_io_channel.h"')
else:
    out += ["#ifdef SOC_GPIO_HP_PERIPH_PD_SLEEP_WAKEABLE_MASK  // since core 4", "#define WAKES SOC_GPIO_HP_PERIPH_PD_SLEEP_WAKEABLE_MASK",
            "#else", "#define WAKES SOC_GPIO_DEEP_SLEEP_WAKE_VALID_GPIO_MASK", "#endif"]
out += ['#define SAME(a, b, what) static_assert((a) == (b), what)', "#define HAS(mask, p) ((((unsigned long long)(mask)) >> (p) & 1) != 0)"]


def defined(p, names, ours, what):
    test = " || ".join(f"defined({n})" for n in names)
    out.extend([f"#if {test}", f'SAME({ours}, true, "{what} {p}: the core has it");', "#else", f'SAME({ours}, false, "{what} {p}: the core does not have it");', "#endif"])


for p in range(64):
    # The core counts pin 20 of the ESP32, which only one rare package has
    if not (chip == "esp32" and p == 20):
        out.append(f'SAME(wrongpin::exists({p}), HAS(SOC_GPIO_VALID_GPIO_MASK, {p}), "exists {p}");')
        out.append(f'SAME(wrongpin::exists({p}) && !wrongpin::inputOnly({p}), HAS(SOC_GPIO_VALID_OUTPUT_GPIO_MASK, {p}), "output {p}");')
    defined(p, [f"ADC1_GPIO{p}_CHANNEL"], f"wrongpin::analog({p}) && !wrongpin::analogNoWifi({p})", "adc1")
    defined(p, [f"ADC2_GPIO{p}_CHANNEL"], f"wrongpin::analogNoWifi({p})", "adc2")
    if chip == "esp32h2":
        defined(p, [f"RTCIO_GPIO{p}_CHANNEL"], f"wrongpin::wakeup({p})", "wakeup")
    elif rtc:
        defined(p, [f"TOUCH_PAD_GPIO{p}_CHANNEL"], f"wrongpin::touch({p})", "touch")
        defined(p, [f"RTCIO_GPIO{p}_CHANNEL"], f"wrongpin::wakeup({p})", "wakeup")
    else:
        out.append(f'SAME(wrongpin::wakeup({p}), HAS(WAKES, {p}), "wakeup {p}");')
out += ['SAME(wrongpin::serial(TX) && wrongpin::serial(RX), true, "serial");', "void setup() {}", "void loop() {}"]
folder.mkdir(parents=True, exist_ok=True)
(folder / f"{folder.name}.ino").write_text("\n".join(out) + "\n")
