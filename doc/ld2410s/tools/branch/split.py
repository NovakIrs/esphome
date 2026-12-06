#!/usr/bin/env python3
"""Build one ld2410s feature branch tree from the ld2410s-dev-2 tree.

Usage: split.py SRC_WORKTREE DST_WORKTREE BASE_REF FEATURES   (FEATURES: v4 or a set like v4,v6,v7)
FEATURE: v4 (factory reset), v5 (auto calibration), v6 (standard output, per-frame energy, detection state and
target gate), v7 (manual calibration: all four threshold tables, wake-up range extension), v8 (energy limits)

C++ files go through unifdef with the other features' defines undefined; Python platform files that a
feature does not touch are taken from BASE_REF (the v3 commit), the shared ones are cut down here.
"""

import os
import pathlib
import re
import subprocess
import sys

UNIFDEF = os.environ.get("UNIFDEF", str(pathlib.Path(__file__).resolve().parents[1] / "work/unifdef/usr/bin/unifdef"))
ALL = {
    "USE_LD2410S_FACTORY_RESET",
    "USE_LD2410S_CALIBRATION",
    "USE_LD2410S_ENERGY_LIMITS",
    "USE_LD2410S_STANDARD_OUTPUT",
    "USE_LD2410S_THRESHOLD_NUMBERS",
    "USE_LD2410S_THRESHOLDS",
    "USE_LD2410S_WAKE_UP_EXTENSION",
}
KEEP = {
    "v4": {"USE_LD2410S_FACTORY_RESET", "USE_LD2410S_THRESHOLDS"},
    "v5": {"USE_LD2410S_CALIBRATION"},
    "v6": {"USE_LD2410S_STANDARD_OUTPUT"},
    "v7": {"USE_LD2410S_THRESHOLD_NUMBERS", "USE_LD2410S_THRESHOLDS", "USE_LD2410S_WAKE_UP_EXTENSION"},
    "v8": {"USE_LD2410S_ENERGY_LIMITS"},  # needs v6: generate with v6,v8
}
COMP = "esphome/components/ld2410s"
TESTS = "tests/components/ld2410s"


def cut(text: str, start: str, end: str, keep_end: bool = False) -> str:
    """Remove text from the start marker through the end marker (or up to it)."""
    i = text.index(start)
    j = text.index(end, i + len(start))
    j = j if keep_end else j + len(end)
    return text[:i] + text[j:]


def main() -> None:
    src, dst, base = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2]), sys.argv[3]
    features = set(sys.argv[4].split(","))
    undef = sorted(ALL - set().union(*(KEEP[f] for f in features)))

    def base_file(path: str) -> str:
        return subprocess.run(
            ["git", "-C", str(dst), "show", f"{base}:{path}"], capture_output=True, text=True, check=True
        ).stdout

    def write(path: str, text: str | None) -> None:
        p = dst / path
        if text is None:
            p.unlink(missing_ok=True)
        else:
            p.write_text(text)

    # C++: drop the other features' code
    for path in (f"{COMP}/ld2410s.h", f"{COMP}/ld2410s.cpp", f"{TESTS}/ld2410s_parameter_write.cpp"):
        args = [UNIFDEF, "-B"] + [f"-U{m}" for m in undef] + [str(src / path)]
        result = subprocess.run(args, capture_output=True, text=True)
        if result.returncode not in (0, 1):
            raise SystemExit(result.stderr)
        text = result.stdout
        # unifdef leaves partly known conditions alone; drop the undefined features from them
        for m in undef:
            text = text.replace(f" || defined({m})", "").replace(f"defined({m}) || ", "")
        text = re.sub(r"\((defined\(\w+\))\)", r"\1", text)
        text = re.sub(r"^#if +defined\((\w+)\)$", r"#ifdef \1", text, flags=re.M)
        write(path, text)

    # defines.h and the unit test platform stub list only this branch's defines
    for path in ("esphome/core/defines.h", f"{TESTS}/number/__init__.py"):
        lines = (src / path).read_text().splitlines(keepends=True)
        write(path, "".join(line for line in lines if not any(f"{m}\n" in line or f'{m}")' in line for m in undef)))
    stub = (dst / f"{TESTS}/number/__init__.py").read_text()
    parts = ["version"]
    if features & {"v4", "v7"}:
        parts.append("threshold")
    parts += [n for f, n in (("v4", "factory reset"), ("v5", "calibration"), ("v6", "standard output"), ("v8", "energy limits"), ("v7", "wake-up range extension")) if f in features]
    names = "parameter,\n    # " + (", ".join(parts[:-1]) + " and " + parts[-1] if len(parts) > 1 else parts[0])
    stub = stub.replace("parameter,\n    # version, threshold, factory reset, calibration, standard output, energy limits and wake-up range extension", names)
    if "v6" not in features:  # only the energy sensors need the sensor platform in the unit test build
        stub = stub.replace('        CORE.testing_ensure_platform_registered("sensor")\n', "")
        stub = stub.replace('["text_sensor", "sensor"]', '["text_sensor"]')
    write(f"{TESTS}/number/__init__.py", stub)

    # Platforms this feature does not touch stay as they were
    touched = set().union(
        *(
            {
                "v4": {"button.py"},
                "v5": {"button.py", "sensor.py", "binary_sensor.py"},
                "v6": {"switch.py", "sensor.py", "text_sensor.py"},
                "v7": {"number.py", "__init__.py"},
                "v8": {"sensor.py"},
            }[f]
            for f in features
        )
    )
    for name in ("__init__.py", "sensor.py", "binary_sensor.py", "text_sensor.py", "number.py"):
        if name not in touched:
            write(f"{COMP}/{name}", base_file(f"{COMP}/{name}"))
        else:
            write(f"{COMP}/{name}", (src / COMP / name).read_text())
    write(f"{COMP}/switch.py", (src / COMP / "switch.py").read_text() if "switch.py" in touched else None)

    # sensor.py carries calibration progress (v5), the gate energy (v6) and its limits (v8); ruff drops unused imports
    if "sensor.py" in touched:
        text = (src / COMP / "sensor.py").read_text()
        if "v8" not in features:
            text = "".join(
                line for line in text.splitlines(keepends=True)
                if "CONF_ENERGY_MIN" not in line and "CONF_ENERGY_MAX" not in line and "# Lowest peak" not in line
            )
        if "v6" not in features:
            text = cut(text, "    # 0 clear, 1 presence check", "    cv.Optional(CONF_CALIBRATION_PROGRESS)", keep_end=True)
            text = cut(text, "    if CONF_DETECTION_STATE in config", "hub.set_target_gate_sensor)\n")
            text = "".join(
                line for line in text.splitlines(keepends=True)
                if not line.startswith(("CONF_DETECTION_STATE =", "CONF_TARGET_GATE =", "CONF_ENERGY_FRAME =", "CONF_ENERGY_DELTA ="))
            )
            text = cut(text, "\nGATE_COUNT = 16\n", ")\n")
            text = cut(text, "    **{\n", "    },\n")
            text = cut(text, "    for gate in range(GATE_COUNT):\n", "await sensor.new_sensor(conf)))\n")
        if "v5" not in features:
            text = text.replace('CONF_CALIBRATION_PROGRESS = "calibration_progress"\n', "")
            text = cut(text, "    cv.Optional(CONF_CALIBRATION_PROGRESS)", "    **{", keep_end=True)
            text = cut(text, "    if CONF_CALIBRATION_PROGRESS in config:", "hub.set_calibration_progress_sensor)\n")
        write(f"{COMP}/sensor.py", re.sub(r"\n{3,}(?=\w)", "\n\n", text))

    if "button.py" in touched:
        text = (src / COMP / "button.py").read_text()
        if {"v4", "v5"} <= features:
            pass
        elif "v4" in features:
            for const in ("CONF_AUTO_CALIBRATION", "CONF_HOLD_FACTOR", "CONF_SCAN_TIME", "CONF_TRIGGER_FACTOR"):
                text = cut(text, f"{const} = ", "\n")
            text = cut(text, "    # Defaults are the vendor's", "\n}\n", keep_end=True)
            text = cut(text, "    if (calibration := config.get(CONF_AUTO_CALIBRATION))", 'apply="start_calibration()")\n')
        else:
            text = cut(text, "    cv.Optional(CONF_FACTORY_RESET)", "    # Defaults are the vendor's", keep_end=True)
            text = cut(text, "    if CONF_FACTORY_RESET in config:", 'apply="factory_reset()")\n')
        write(f"{COMP}/button.py", text)
    else:
        write(f"{COMP}/button.py", None)

    # The YAML build test keeps the base entities plus this feature's
    yaml = (src / TESTS / "common.yaml").read_text()
    blocks = {
        "v8": ["      energy_min:\n        name: Gate 0 Energy Min\n      energy_max:\n        name: Gate 0 Energy Max\n"],
        "v5": ["    calibration_running:\n      name: Calibration Running\n",
               "    calibration_progress:\n      name: Calibration Progress\n"],
        "v6": ["    gate_0:\n      energy_frame:\n        name: Gate 0 Energy Frame\n"
               "      energy_delta:\n        name: Gate 0 Energy Delta\n"
               "      energy:\n        name: Gate 0 Energy\n",
               "    gate_15:\n      energy:\n        name: Gate 15 Energy\n",
               "    detection_state:\n      name: Detection State\n    target_gate:\n      name: Target Gate\n",
               "    detection_state:\n      name: Detection State Text\n"],
        "v7": ["    wake_up_range_extension:\n      name: Wake-up Range Extension\n",
               "    gate_0:\n      trigger_threshold:\n        name: Gate 0 Trigger Threshold\n"
               "      confirm_threshold:\n        name: Gate 0 Confirm Threshold\n"
               "      hold_threshold:\n        name: Gate 0 Hold Threshold\n"
               "      still_threshold:\n        name: Gate 0 Still Threshold\n"
               "    gate_15:\n      trigger_threshold:\n        name: Gate 15 Trigger Threshold\n"],
    }
    for other, texts in blocks.items():
        if other not in features:
            for block in texts:
                yaml = yaml.replace(block, "")
    button_yaml = yaml[yaml.index("\nbutton:\n"):yaml.index("\nswitch:\n")]
    switch_yaml = yaml[yaml.index("\nswitch:\n"):]
    yaml = yaml.replace(switch_yaml, "\n" if "v6" not in features else switch_yaml)
    if {"v4", "v5"} <= features:
        pass
    elif "v4" in features:
        yaml = yaml.replace(button_yaml, button_yaml[: button_yaml.index("    auto_calibration:")])
    elif "v5" in features:
        yaml = yaml.replace(button_yaml, "\nbutton:\n  - platform: ld2410s\n" + button_yaml[button_yaml.index("    auto_calibration:"):])
    else:
        yaml = yaml.replace(button_yaml, "")
    write(f"{TESTS}/common.yaml", yaml.rstrip("\n") + "\n")


if __name__ == "__main__":
    main()
