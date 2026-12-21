# P6 – Smart Street Lighting Controller (Group 6)

A modular ISO C99 command-line application that reads 15-minute street light (`lux`) and motion sensor (`motion_count`) CSV measurements, determines optimal street lamp dimming levels (`0%`, `30%`, `70%`, `100%`), computes smart vs. baseline energy consumption, and generates a formatted energy-saving report.

## Team Members (Group 6)

| Student | Department | Student ID | Primary Responsibility |
| :--- | :---: | :---: | :--- |
| **Batın Berk Fırat** | CENG | `220444047` | Module 1 Leader (`input.c`, `input.h`) |
| **Muhammet Taha Şahin** | EEE | `210441033` | Module 2 Leader (`analysis.c`, `analysis.h`) |
| **Furkan Dinler** | EEE | `210441042` | Module 3 Leader (`control.c`, `control.h`) |
| **Whole Team (Joint)** | EEE / CENG | All | Module 4 (`report.c`, `report.h`), `common.h`, `main.c`, `Makefile` |

---

## Project Structure (Fixed Files)

Only the specification-mandated `.c` and `.h` files are used:

| File | Owner | Description |
| :--- | :--- | :--- |
| `common.h` | Whole team | Shared constants (`50.00 lux`, `0.0001` tolerance, `1.00 kW`, `0.25 h`, `MAX_RECORDS = 500`), `LampLevel` enum, `Record` and `Summary` structs |
| `input.h`, `input.c` | Module 1 | CSV parsing and strict validation (`read_records()`), exact `ERROR: invalid record at line N` handling |
| `analysis.h`, `analysis.c` | Module 2 | Darkness detection with `0.0001` tolerance, power/energy conversion (`level_to_power()`, `power_to_energy()`), baseline energy calculation (`analyse_records()`) |
| `control.h`, `control.c` | Module 3 | Dimming level decision logic (`choose_level()`, `control_records()`) |
| `report.h`, `report.c` | Module 4 | Energy aggregation, savings calculation with zero-baseline protection, formatted output (`write_report()`) |
| `main.c` | Whole team | CLI argument check and sequential pipeline: `input → analysis → control → report` |
| `Makefile` | Whole team | Compiles `street_lighting` with `gcc -std=c99 -Wall -Wextra -Werror -O2` |
| `sample_input.csv` | Instructor | Original unmodified reference input dataset (28 records) |
| `tests/*.csv` | Whole team | Team-created verification datasets (normal, boundary, motion, invalid inputs) |
| `docs/` | Whole team | Verification matrix, defect log, final report, presentation plan, contribution record, weekly reports |

---

## Build Instructions

### Linux / macOS / MSYS2 / Git Bash
```bash
make
```

### Windows (MinGW / WinLibs PowerShell or CMD)
```powershell
mingw32-make
```

To remove object files and the compiled executable:
```bash
make clean          # Linux/macOS
mingw32-make clean  # Windows
```

---

## Run Instructions

```bash
./street_lighting <input.csv> <output.txt>
```

### Examples

```bash
# Reference sample dataset
./street_lighting sample_input.csv output.txt

# Team-created verification datasets
./street_lighting tests/bright_evening.csv bright_out.txt
./street_lighting tests/exact_limit.csv exact_out.txt
./street_lighting tests/motion_levels.csv motion_out.txt
./street_lighting tests/invalid_records.csv invalid_out.txt
```

---

## Test Scenarios Summary

| CSV File | Purpose | Expected Outcome |
| :--- | :--- | :--- |
| `sample_input.csv` | Instructor reference dataset (28 records) | Exit `0`; Smart: `3.475 kWh`, Baseline: `5.750 kWh`, Saved: `2.275 kWh (39.57 %)`, `OFF=5, 30%=10, 70%=7, 100%=6` |
| `tests/bright_evening.csv` | All 24 records have `lux >= 50.00` (zero baseline) | Exit `0`; Smart: `0.000 kWh`, Baseline: `0.000 kWh`, Saved: `0.000 kWh (0.00 %)`, `OFF=24, 30%=0, 70%=0, 100%=0` |
| `tests/exact_limit.csv` | Boundary & `0.0001` tolerance (`50.00`, `49.9999`, `49.99`, `49.9998`) | Exit `0`; Smart: `2.000 kWh`, Baseline: `3.000 kWh`, Saved: `1.000 kWh (33.33 %)`, `OFF=12, 30%=4, 70%=4, 100%=4` |
| `tests/motion_levels.csv` | All 24 records dark, `motion_count` in `{0, 1, 2, 3, 10}` | Exit `0`; Smart: `4.350 kWh`, Baseline: `6.000 kWh`, Saved: `1.650 kWh (27.50 %)`, `OFF=0, 30%=6, 70%=8, 100%=10` |
| `tests/invalid_records.csv` | Bad time (`25:10` at line 4), dot time, negative lux & motion | Exit `1`; `stderr`: `ERROR: invalid record at line 4`; no output file written |
| `tests/invalid_time_dot.csv` | Non-HH:MM time (`7.30` at line 3) | Exit `1`; `stderr`: `ERROR: invalid record at line 3`; no output file written |
| `tests/invalid_negative_lux.csv` | Negative lux (`-0.5` at line 4) | Exit `1`; `stderr`: `ERROR: invalid record at line 4`; no output file written |
| `tests/invalid_negative_motion.csv` | Negative motion (`-2` at line 3) | Exit `1`; `stderr`: `ERROR: invalid record at line 3`; no output file written |
| `tests/invalid_decimal_motion.csv` | Non-integer motion (`1.5` at line 3) | Exit `1`; `stderr`: `ERROR: invalid record at line 3`; no output file written |
| `tests/empty_file.csv` | Empty file (missing header) | Exit `1`; `stderr`: `ERROR: invalid record at line 1`; no output file written |
