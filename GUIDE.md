# Rip-tar Public Test Harness — User Guide

> **Version:** 1.0 — Public Distribution  
> **Purpose:** Evaluate engine startup sequencing logic against your own sensor data

---

## 1. Quick Start

```bash
# 0. Quickest test — use the included sample data:
gcc -std=c99 -O2 -Wall -Wextra -o public_test public_test.c riptar_kernel_obfuscated.c -lm
./public_test -f sample_input.csv

# 1. Edit the config to match your engine
vim public_config.h

# 2. Compile the test harness
gcc -std=c99 -O2 -Wall -Wextra -o public_test public_test.c riptar_kernel_obfuscated.c -lm

# 3. Run with your sensor data
./public_test < your_data.csv

# 4. Or from a file
./public_test -f your_data.csv

# 5. Verbose mode (shows each tick verdict in-flight)
./public_test -f your_data.csv -v
```

**Requirements:**
- C99 compiler (GCC, Clang, or MSVC)
- POSIX `clock_gettime` support (Linux, macOS, WSL)
- ~128 KB RAM, no heap allocation, no external dependencies

---

## 2. Input Data Format

The harness reads **CSV** data from stdin or a file. One row per sensor snapshot:

```
timestamp_ms, chamber_p_bar, preburner_p_bar, ox_p_bar, fuel_p_bar,
chamber_temp_k, preburner_temp_k, turbine_temp_k,
ox_flow_kgps, fuel_flow_kgps, pump_speed_ox, pump_speed_fuel
```

### Example (`sample_input.csv`):

```csv
timestamp_ms,chamber_p,preburner_p,ox_p,fuel_p,chamber_t,preburner_t,turbine_t,ox_flow,fuel_flow,pump_ox,pump_fuel
0,0.5,0.5,0.5,0.5,300,320,280,0.1,0.02,0.1,0.08
50,8.0,9.0,8.5,7.5,450,480,400,5.0,1.2,4.5,4.0
100,25.0,28.0,26.0,24.0,700,780,600,15.0,3.8,13.0,12.0
200,60.0,68.0,63.0,57.0,1200,1350,1020,40.0,10.0,35.0,32.0
300,100.0,112.0,105.0,95.0,1800,2000,1530,80.0,20.0,70.0,65.0
500,180.0,200.0,190.0,170.0,2800,3100,2380,200.0,50.0,175.0,160.0
800,280.0,310.0,295.0,265.0,3400,3800,2890,400.0,100.0,350.0,320.0
1200,350.0,385.0,370.0,330.0,3600,4000,3060,650.0,162.0,570.0,520.0
```

### Column Reference:

| # | Column | Unit | Range | Description |
|---|--------|------|-------|-------------|
| 1 | timestamp_ms | ms | 0+ | Milliseconds since startup |
| 2 | chamber_p | bar | 0–P_MAX | Main combustion chamber pressure |
| 3 | preburner_p | bar | 0–P_MAX | Preburner chamber pressure |
| 4 | ox_p | bar | 0–P_MAX | Oxidizer pump outlet pressure |
| 5 | fuel_p | bar | 0–P_MAX | Fuel pump outlet pressure |
| 6 | chamber_t | K | 0–T_MAX | Main chamber temperature |
| 7 | preburner_t | K | 0–T_MAX | Preburner temperature |
| 8 | turbine_t | K | 0–T_MAX | Turbine inlet temperature |
| 9 | ox_flow | kg/s | 0–F_MAX | Oxidizer mass flow rate |
| 10 | fuel_flow | kg/s | 0–F_MAX | Fuel mass flow rate |
| 11 | pump_ox | RPM norm | 0–F_MAX | Oxidizer pump speed (normalised) |
| 12 | pump_fuel | RPM norm | 0–F_MAX | Fuel pump speed (normalised) |

> **Note:** Values outside [0, P_MAX/T_MAX/F_MAX] are clamped. The `pump_speed` columns use the same normalisation range as flow (F_MAX)

---

## 3. Configuration (`public_config.h`)

Edit this file to match your engine's specifications:

```c
/* ── Physical Ranges ── */
#define ENG_P_MAX       400    /* Max chamber pressure (bar) */
#define ENG_T_MAX       4000   /* Max temperature (K) */
#define ENG_F_MAX       1000   /* Max flow (kg/s) */
#define ENG_P_NOM       350    /* Nominal pressure (bar) */

/* ── Decision Thresholds ── */
#define ENG_D_THRESH    0x73333333  /* Determinism threshold (Q31: 0.90) */
#define ENG_TCI_PROB    0x59999999  /* PROBABLE threshold (Q31: 0.70) */

/* ── Startup Stages ── */
#define ENG_N_STAGES    6        /* Number of startup stages */
#define ENG_STAGE_TO_MS 5000     /* Timeout per stage (ms) */
```

**Threshold values** are in Q31 fixed-point format where:
- `0x7FFFFFFF` = 1.000 (absolute confidence)
- `0x40000000` = 0.500 (neutral)
- `0x00000000` = 0.000 (no confidence)

To convert a decimal threshold to Q31: `threshold_q31 = (uint32_t)(decimal * 0x7FFFFFFF)`

---

## 4. Output Format

The harness outputs **JSON** to stdout:

### Example Output

```json
{
  "tool": "riptar",
  "version": "public_test",
  "config": {
    "p_max_bar": 400,
    "t_max_k": 4000,
    "f_max_kgps": 1000,
    "n_stages": 6,
    "d_thresh_q31": "0x73333333",
    "stage_to_ms": 5000
  },
  "ticks": [
    {"tick":0,"ts":0,"verdict":"WEAK","tci":0.4500,"d":0.6667,"stage":0,"stage_name":"purge","status":"RUNNING"},
    {"tick":1,"ts":50,"verdict":"UNCERTAIN","tci":0.6200,"d":0.6667,"stage":0,"stage_name":"purge","status":"RUNNING"},
    {"tick":2,"ts":100,"verdict":"PROBABLE","tci":0.7800,"d":0.6667,"stage":1,"stage_name":"preburner","status":"RUNNING"},
    {"tick":3,"ts":200,"verdict":"PROBABLE","tci":0.8500,"d":0.6667,"stage":2,"stage_name":"main","status":"RUNNING"},
    {"tick":4,"ts":500,"verdict":"DETERMINISTIC","tci":0.9500,"d":0.9000,"stage":4,"stage_name":"full","status":"RUNNING"},
    {"tick":5,"ts":1200,"verdict":"LOCKED","tci":0.9800,"d":0.9500,"stage":5,"stage_name":"nominal","status":"COMPLETE"}
  ],
  "summary": {
    "total_ticks": 6,
    "total_time_ms": 1200,
    "startup_status": "COMPLETE",
    "final_stage": 5,
    "final_stage_name": "nominal",
    "abort_reason": 0,
    "samples_processed": 6
  },
  "gate_weights": [0.2500, 0.2500, 0.2500, 0.2500]
}
```

### Verdict Reference

| Verdict | Meaning | Action |
|---------|---------|--------|
| **REJECT** | Signals are anomalous / insufficient evidence | Do not advance; investigate |
| **WEAK** | Weak evidence of nominal operation | Hold current stage |
| **UNCERTAIN** | Moderate evidence, high uncertainty | Hold, continue monitoring |
| **PROBABLE** | Strong evidence of nominal operation | May advance (stages 2-5) |
| **DETERMINISTIC** | Very strong evidence (D ≥ threshold) | May advance (all stages) |
| **LOCKED** | Maximum confidence, settled state | Nominal steady-state reached |

### Stage Reference

| ID | Stage | Verdict Requirement | Physical Meaning |
|----|-------|-------------------|-----------------|
| 0 | Purge | ≥ WEAK | Inert gas purge, sensor check |
| 1 | Preburner | ≥ WEAK | Preburner light-off, turbine spin-up |
| 2 | Main | ≥ UNCERTAIN | Main chamber ignition |
| 3 | Throttle | ≥ UNCERTAIN | Throttle ramp to full thrust |
| 4 | Full | ≥ PROBABLE | Full thrust verification |
| 5 | Nominal | ≥ PROBABLE | Steady-state nominal operation |

### Status Reference

| Status | Meaning |
|--------|---------|
| **RUNNING** | Startup sequence in progress |
| **ABORT** | Sequence aborted (timeout or REJECT verdict) |
| **COMPLETE** | All 6 stages completed successfully |

---

## 5. Advanced Usage

### Batch Testing

```bash
# Test multiple input files
for f in test_data/*.csv; do
    ./public_test -f "$f" > "results/$(basename $f .csv).json"
done
```

### Integration with Your Tools

The JSON output is machine-parseable:
```bash
# Check if all tests completed
jq '.summary.startup_status' results/*.json

# Extract TCI values for plotting
jq '.ticks[].tci' results/nominal.csv.json

# Find the first tick with a DETERMINISTIC verdict
jq '.ticks[] | select(.verdict=="DETERMINISTIC") | .tick' results/nominal.json | head -1
```

### Generating Test Data

Use the included `generate_test_data.py` script to create synthetic Raptor-class startup data:

```bash
python generate_test_data.py > my_data.csv
./public_test -f my_data.csv
```

Or pipe directly:

```bash
python generate_test_data.py | ./public_test
```

The script produces a nominal FFSC startup sequence with realistic pressure, temperature, and flow ramps across all 6 stages.

---

## 6. Interpreting Results

### Successful Startup (COMPLETE)

If the output shows `"startup_status": "COMPLETE"`, your engine sensor data indicates a **nominal startup sequence**. The kernel progressed through all 6 stages, issuing sufficiently confident verdicts at each stage.

Key indicators:
- ✅ Increasing verdict strength: WEAK → UNCERTAIN → PROBABLE → DETERMINISTIC
- ✅ Stage progression: 0 → 1 → 2 → 3 → 4 → 5
- ✅ TCI trending upward toward 1.0
- ✅ Determinism Score D consistently above threshold

### Aborted Startup (ABORT)

If `"startup_status": "ABORT"`, the kernel detected an anomaly and refused to advance. This is **correct behaviour** — the kernel is designed to reject unsafe conditions.

Check the `abort_reason` field:
- `1` = Stage timeout (signals didn't meet targets within the timeout window)
- `2` = REJECT verdict (signals were too anomalous to continue)

Common causes:
- Sensor values outside expected physical ranges
- Sudden signal dropouts or spikes
- Pressure/temperature/flow not meeting stage targets
- Excessive noise corrupting the signal

### Still Running (RUNNING)

If the startup didn't complete or abort within the CSV timeframe, more data points may be needed, or the signals are marginal.

---

## 7. Customising the Harness

### Modifying the Engine Config

All engine parameters are in `public_config.h`. After editing:

```bash
gcc -std=c99 -O2 -Wall -Wextra -o public_test public_test.c riptar_kernel_obfuscated.c -lm
```

No source code changes needed.

### Standalone Distribution

The benchmarks directory is fully standalone — all kernel logic is bundled in `riptar_kernel_obfuscated.c` (heavily obfuscated for IP protection). You do **not** need the parent project or any external kernel headers. Just compile as shown above.

---

## 8. Performance

| Metric | Typical |
|--------|---------|
| Processing rate | ~500 ticks/second |
| Per-tick latency | ~2 μs |
| Memory usage | ~4 KB stack, 0 heap |
| Output size | ~120 bytes/tick |

---

## 9. Troubleshooting

**Build fails: "undefined reference to `clock_gettime'"**
- Add `-lrt` to the link command on older Linux systems

**Build fails: "riptar_api.h: No such file or directory"**
- Make sure you're compiling from the `benchmarks/` directory
- All required files are in the benchmarks directory — no external dependencies needed

**Output shows "ABORT" for known-good data**
- Check your config thresholds — they may be too conservative
- Try reducing `ENG_D_THRESH` or `ENG_TCI_PROB`
- Ensure your stage targets (`ENG_P_STG*`) match your engine

**CSV parsing fails: only 11 columns read**
- The parser requires all 12 columns. Add the two pump speed columns (can use 0 if unknown)

---

## 10. IP Protection Notice

This distribution contains the Rip-tar Logic Kernel in **heavily obfuscated form** (`riptar_kernel_obfuscated.c`). The kernel's internal algorithms (gate logic, MDL analysis, truthimatics engine) are protected through:

- **Identifier mangling**: All function, type, and variable names replaced with meaningless identifiers
- **String encryption**: All string literals encrypted
- **Code amalgamation**: All header files merged into a single translation unit
- **Dead code removal**: Comments stripped

The public API header (`riptar_api.h`) exposes only the type definitions and function declarations needed to use the kernel — **no algorithm logic is exposed**.

The `public_config.h` file contains only **configuration parameters** (physical ranges, thresholds) — no algorithm source code.

For licensing inquiries, contact the project maintainers.

---

*"A system that knows when it is right — and refuses to pretend otherwise."*
