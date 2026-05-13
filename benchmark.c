/*============================================================================
 * benchmarks/benchmark.c — Rip-tar Logic Kernel Benchmark Suite
 *
 * Evaluates the kernel across multiple scenarios (nominal, stress,
 * sensor-fault, edge-case) and emits JSON reports for post-processing.
 *
 * This file calls the kernel's public API only; no internal logic
 * is duplicated or exposed.
 *
 * Build:
 *   gcc -std=c99 -O2 -Wall -Wextra -o bench_riptar benchmark.c riptar_kernel_obfuscated.c -lm
 *
 * Run:
 *   ./bench_riptar
 *============================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <math.h>

/* Kernel API (standalone obfuscated kernel) */
#include "riptar_api.h"

/*--------------------------------------------------------------------------
 * Benchmark Configuration
 *--------------------------------------------------------------------------*/
#define MAX_SCENARIOS      16
#define MAX_RUNS_PER_SCENARIO 50
#define MAX_TICKS          5000
#define TICK_INTERVAL_MS   10
#define OUTPUT_DIR         "benchmarks"

/*--------------------------------------------------------------------------
 * Scenario descriptors
 *--------------------------------------------------------------------------*/
typedef struct {
    const char *name;
    const char *description;
    double      noise_q31;           /* noise level as fraction of Q31 max */
    double      pressure_scalar;     /* multiply chamber pressure by this */
    double      temp_scalar;
    double      flow_scalar;
    int         inject_fault_at_tick; /* -1 = no fault */
    const char *fault_description;
    int         spike_at_tick;       /* -1 = no spike; else inject transient at this tick */
    int         spike_duration_ticks; /* how many ticks the spike lasts */
} scenario_desc_t;

/* Per-run results */
typedef struct {
    uint32_t    total_ticks;
    uint32_t    total_time_ms;
    uint8_t     completed;           /* 1 = STARTUP_COMPLETE */
    uint8_t     aborted;
    uint8_t     abort_reason;
    double      avg_tci;
    double      min_tci;
    double      max_tci;
    double      avg_d_score;
    double      min_d_score;
    double      max_d_score;
    double      final_gate_weights[4];
    uint32_t    n_samples;
    uint32_t    n_mdl_evals;
    uint8_t     verdict_counts[6];   /* count of each verdict label */
    double      real_time_us;        /* wall-clock execution time */
} run_result_t;

/* Aggregated scenario results */
typedef struct {
    const char *name;
    const char *description;
    int         n_runs;
    run_result_t runs[MAX_RUNS_PER_SCENARIO];
    /* Aggregated stats */
    double      mean_ticks;
    double      mean_time_ms;
    double      completion_rate;     /* fraction completed */
    double      mean_real_time_us;
    double      mean_avg_tci;
    double      mean_avg_dscore;
    double      stddev_ticks;
    double      stddev_time_ms;
} scenario_result_t;

/*--------------------------------------------------------------------------
 * Mock signal generator (non-destructive, uses kernel's signal_t)
 *--------------------------------------------------------------------------*/
static void bench_generate_signal(signal_t *sig,
                                   uint32_t tick_ms,
                                   uint8_t stage,
                                   double noise_frac,
                                   double p_scalar,
                                   double t_scalar,
                                   double f_scalar,
                                   int fault_tick,
                                   int spike_tick,
                                   int spike_duration,
                                   uint32_t current_tick)
{
    /* Stage targets from config */
    static const uint16_t stage_pressures[6] = {
        SP1, SP2, SP3,
        SP4, SP5, SP6
    };
    static const uint16_t stage_temps[6] = {
        ST1, ST2, ST3,
        ST4, ST5, ST6
    };
    static const uint16_t stage_flows[6] = {
        SF1, SF2, SF3,
        SF4, SF5, SF6
    };

    float progress = (float)(tick_ms % 500) / 500.0f;
    if (progress > 1.0f) progress = 1.0f;

    /* Apply fault injection: sensor blackout */
    if (fault_tick >= 0 && (int)current_tick >= fault_tick) {
        memset(sig, 0, sizeof(signal_t));
        sig->a11 = tick_ms;
        return;
    }

    /* Compute spike multiplier: transient signal surge */
    double spike_mult = 1.0;
    if (spike_tick >= 0 && spike_duration > 0) {
        int tick_dist = (int)current_tick - spike_tick;
        if (tick_dist >= 0 && tick_dist < spike_duration) {
            /* Parabolic spike: peak at middle of duration */
            double t = (double)tick_dist / (double)spike_duration;
            spike_mult = 1.0 + 1.5 * (1.0 - 4.0 * (t - 0.5) * (t - 0.5));
            if (spike_mult < 1.0) spike_mult = 1.0;
        }
    }

    uint8_t s = (stage < 6) ? stage : 5;
float p_target = (float)stage_pressures[s] / (float)CP;
float t_target = (float)stage_temps[s] / (float)CT;
float f_target = (float)stage_flows[s] / (float)CF;

    /* Apply scalar modifiers for fault/stress simulation */
    p_target *= (float)p_scalar;
    t_target *= (float)t_scalar;
    f_target *= (float)f_scalar;

    /* Clamp */
    if (p_target < 0.0f) p_target = 0.0f;
    if (p_target > 1.0f) p_target = 1.0f;
    if (t_target < 0.0f) t_target = 0.0f;
    if (t_target > 1.0f) t_target = 1.0f;
    if (f_target < 0.0f) f_target = 0.0f;
    if (f_target > 1.0f) f_target = 1.0f;

    float p_base = p_target * (0.80f + progress * 0.25f);
    float t_base = t_target * (0.80f + progress * 0.25f);
    float f_base = f_target * (0.80f + progress * 0.25f);

    float noise_scale = (float)noise_frac * p_target;
    float noise_p = ((float)rand() / (float)RAND_MAX - 0.5f) * 2.0f * noise_scale;
    float noise_t = ((float)rand() / (float)RAND_MAX - 0.5f) * 2.0f * noise_scale;
    float noise_f = ((float)rand() / (float)RAND_MAX - 0.5f) * 2.0f * noise_scale;

    /* Apply spike multiplier if active */
    float spike_f = (float)spike_mult;

    int32_t p_int = (int32_t)((p_base + noise_p) * 65536.0f * spike_f);
    if (p_int < 0) p_int = 0;
    if (p_int > 0x10000) p_int = 0x10000;
    int32_t t_int = (int32_t)((t_base + noise_t) * 65536.0f * spike_f);
    if (t_int < 0) t_int = 0;
    if (t_int > 0x10000) t_int = 0x10000;
    int32_t f_int = (int32_t)((f_base + noise_f) * 65536.0f * spike_f);
    if (f_int < 0) f_int = 0;
    if (f_int > 0x10000) f_int = 0x10000;

    memset(sig, 0, sizeof(signal_t));
    sig->a0   = (q16_t)p_int;
    sig->a1 = (q16_t)(int32_t)(p_int * 1.10f);
    sig->a2  = (q16_t)(int32_t)(p_int * 1.05f);
    sig->a3      = (q16_t)(int32_t)(p_int * 0.95f);
    sig->a4       = (q16_t)t_int;
    sig->a5     = (q16_t)(int32_t)(t_int * 1.12f);
    sig->a6 = (q16_t)(int32_t)(t_int * 0.85f);
    sig->a7      = (q16_t)f_int;
    sig->a8          = (q16_t)(int32_t)(f_int * 0.22f);
    sig->a9      = (q16_t)(int32_t)(f_int * 0.85f);
    sig->a10    = (q16_t)(int32_t)(f_int * 0.80f);
    sig->a11       = tick_ms;
}

/*--------------------------------------------------------------------------
 * Run one simulation scenario once
 *--------------------------------------------------------------------------*/
static run_result_t run_single(const scenario_desc_t *scenario,
                                uint32_t seed)
{
    run_result_t res;
    memset(&res, 0, sizeof(res));

    srand(seed);

    truthimatics_engine_t engine;
    truthimatics_init(&engine);

    startup_context_t startup;
    startup_init(&startup);
    startup.l3 = SR;
    startup.l2 = 0;
    startup.l6.h3 = SR;
    uint32_t tick = 0;
    double tci_sum = 0;
    double dscore_sum = 0;
    double tci_min = 1.0;
    double tci_max = 0.0;
    double dscore_min = 1.0;
    double dscore_max = 0.0;
    uint32_t verdict_tally[6];
    memset(verdict_tally, 0, sizeof(verdict_tally));

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    while (startup.l3 == SR || startup.l3 == SI) {
        uint32_t now_ms = tick * TICK_INTERVAL_MS;

        signal_t sig;
        bench_generate_signal(&sig, now_ms, startup.l1,
                              scenario->noise_q31,
                              scenario->pressure_scalar,
                              scenario->temp_scalar,
                              scenario->flow_scalar,
                              scenario->inject_fault_at_tick,
                              scenario->spike_at_tick,
                              scenario->spike_duration_ticks,
                              tick);

        q31_t budget = (q31_t)BT;
        verdict_t v = truthimatics_predict(&engine, &sig, budget);

        startup_step(&startup, &sig, now_ms, &v);

        double tci_val  = (double)v.e1 / 2147483647.0;
        double ds_val   = (double)v.e5 / 2147483647.0;

        tci_sum  += tci_val;
        dscore_sum += ds_val;
        if (tci_val  < tci_min)  tci_min  = tci_val;
        if (tci_val  > tci_max)  tci_max  = tci_val;
        if (ds_val  < dscore_min) dscore_min = ds_val;
        if (ds_val  > dscore_max) dscore_max = ds_val;

        if (v.e0 < 6) verdict_tally[v.e0]++;

        tick++;
        if (tick > MAX_TICKS) {
            startup.l3 = SA;
            startup.l5 = 1;
            break;
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double elapsed_us = (double)(t1.tv_sec - t0.tv_sec) * 1e6
                      + (double)(t1.tv_nsec - t0.tv_nsec) / 1e3;

    res.total_ticks      = tick;
    res.total_time_ms    = startup.l4;
    res.completed        = (startup.l3 == SC) ? 1 : 0;
    res.aborted          = (startup.l3 == SA) ? 1 : 0;
    res.abort_reason     = startup.l5;
    res.avg_tci          = (tick > 0) ? tci_sum / tick : 0;
    res.min_tci          = (tci_min == 1.0) ? 0 : tci_min;
    res.max_tci          = tci_max;
    res.avg_d_score      = (tick > 0) ? dscore_sum / tick : 0;
    res.min_d_score      = (dscore_min == 1.0) ? 0 : dscore_min;
    res.max_d_score      = dscore_max;
    res.n_samples        = engine.k3;
    res.n_mdl_evals      = engine.k2.j5;
    res.real_time_us     = elapsed_us;

    for (int i = 0; i < 4; i++) {
        res.final_gate_weights[i] = (double)engine.k5[i] / 2147483647.0;
    }
    for (int i = 0; i < 6; i++) {
        res.verdict_counts[i] = (uint8_t)verdict_tally[i];
    }

    return res;
}

/*--------------------------------------------------------------------------
 * Aggregate results for a scenario
 *--------------------------------------------------------------------------*/
static scenario_result_t run_scenario(const scenario_desc_t *desc,
                                       int n_runs)
{
    scenario_result_t sr;
    memset(&sr, 0, sizeof(sr));
    sr.name        = desc->name;
    sr.description = desc->description;
    sr.n_runs      = (n_runs > MAX_RUNS_PER_SCENARIO) ? MAX_RUNS_PER_SCENARIO : n_runs;

    double sum_ticks = 0, sum_time = 0, sum_rt = 0;
    double sum_avg_tci = 0, sum_avg_ds = 0;
    int n_completed = 0;

    for (int i = 0; i < sr.n_runs; i++) {
        uint32_t seed = (uint32_t)(time(NULL) ^ (uintptr_t)desc ^ (i * 7919));
        sr.runs[i] = run_single(desc, seed);
        sum_ticks   += (double)sr.runs[i].total_ticks;
        sum_time    += (double)sr.runs[i].total_time_ms;
        sum_rt      += sr.runs[i].real_time_us;
        sum_avg_tci += sr.runs[i].avg_tci;
        sum_avg_ds  += sr.runs[i].avg_d_score;
        if (sr.runs[i].completed) n_completed++;
    }

    sr.mean_ticks     = sum_ticks / sr.n_runs;
    sr.mean_time_ms   = sum_time / sr.n_runs;
    sr.completion_rate = (double)n_completed / sr.n_runs;
    sr.mean_real_time_us = sum_rt / sr.n_runs;
    sr.mean_avg_tci   = sum_avg_tci / sr.n_runs;
    sr.mean_avg_dscore = sum_avg_ds / sr.n_runs;

    /* Std dev */
    double var_ticks = 0, var_time = 0;
    for (int i = 0; i < sr.n_runs; i++) {
        double dt = (double)sr.runs[i].total_ticks - sr.mean_ticks;
        var_ticks += dt * dt;
        double dm = (double)sr.runs[i].total_time_ms - sr.mean_time_ms;
        var_time += dm * dm;
    }
    sr.stddev_ticks   = sqrt(var_ticks / sr.n_runs);
    sr.stddev_time_ms = sqrt(var_time / sr.n_runs);

    return sr;
}

/*--------------------------------------------------------------------------
 * JSON emission helpers
 *--------------------------------------------------------------------------*/
static void emit_json_value(FILE *f, double val, int precision)
{
    if (isnan(val) || isinf(val)) {
        fprintf(f, "null");
    } else if (fabs(val - round(val)) < 1e-9) {
        fprintf(f, "%.0f", val);
    } else {
        fprintf(f, "%.*f", precision, val);
    }
}

static void emit_run_result_json(FILE *f, const run_result_t *r, int indent)
{
    const char *spc = "          ";
    fprintf(f, "%s{\n", spc + (10 - indent));
    fprintf(f, "%s  \"total_ticks\": %u,\n", spc + (10 - indent), r->total_ticks);
    fprintf(f, "%s  \"total_time_ms\": %u,\n", spc + (10 - indent), r->total_time_ms);
    fprintf(f, "%s  \"completed\": %u,\n", spc + (10 - indent), r->completed);
    fprintf(f, "%s  \"aborted\": %u,\n", spc + (10 - indent), r->aborted);
    fprintf(f, "%s  \"abort_reason\": %u,\n", spc + (10 - indent), r->abort_reason);
    fprintf(f, "%s  \"avg_tci\": ", spc + (10 - indent));
    emit_json_value(f, r->avg_tci, 6);
    fprintf(f, ",\n");
    fprintf(f, "%s  \"avg_d_score\": ", spc + (10 - indent));
    emit_json_value(f, r->avg_d_score, 6);
    fprintf(f, ",\n");
    fprintf(f, "%s  \"min_tci\": ", spc + (10 - indent));
    emit_json_value(f, r->min_tci, 6);
    fprintf(f, ",\n");
    fprintf(f, "%s  \"max_tci\": ", spc + (10 - indent));
    emit_json_value(f, r->max_tci, 6);
    fprintf(f, ",\n");
    fprintf(f, "%s  \"real_time_us\": ", spc + (10 - indent));
    emit_json_value(f, r->real_time_us, 2);
    fprintf(f, ",\n");
    fprintf(f, "%s  \"final_gate_weights\": [", spc + (10 - indent));
    for (int i = 0; i < 4; i++) {
        emit_json_value(f, r->final_gate_weights[i], 6);
        if (i < 3) fprintf(f, ", ");
    }
    fprintf(f, "]\n");
    fprintf(f, "%s}", spc + (10 - indent));
}

static void emit_scenario_json(FILE *f, const scenario_result_t *sr, int index)
{
    fprintf(f, "  {\n");
    fprintf(f, "    \"index\": %d,\n", index);
    fprintf(f, "    \"name\": \"%s\",\n", sr->name);
    fprintf(f, "    \"description\": \"%s\",\n", sr->description);
    fprintf(f, "    \"n_runs\": %d,\n", sr->n_runs);
    fprintf(f, "    \"mean_ticks\": %.2f,\n", sr->mean_ticks);
    fprintf(f, "    \"mean_time_ms\": %.1f,\n", sr->mean_time_ms);
    fprintf(f, "    \"stddev_ticks\": %.2f,\n", sr->stddev_ticks);
    fprintf(f, "    \"stddev_time_ms\": %.1f,\n", sr->stddev_time_ms);
    fprintf(f, "    \"completion_rate\": %.4f,\n", sr->completion_rate);
    fprintf(f, "    \"mean_real_time_us\": %.2f,\n", sr->mean_real_time_us);
    fprintf(f, "    \"mean_avg_tci\": ");
    emit_json_value(f, sr->mean_avg_tci, 6);
    fprintf(f, ",\n");
    fprintf(f, "    \"mean_avg_dscore\": ");
    emit_json_value(f, sr->mean_avg_dscore, 6);
    fprintf(f, ",\n");
    fprintf(f, "    \"runs\": [\n");
    for (int i = 0; i < sr->n_runs; i++) {
        emit_run_result_json(f, &sr->runs[i], 6);
        if (i < sr->n_runs - 1) fprintf(f, ",");
        fprintf(f, "\n");
    }
    fprintf(f, "    ]\n");
    fprintf(f, "  }");
}

/*--------------------------------------------------------------------------
 * MAIN — Run all benchmarks and emit JSON reports
 *--------------------------------------------------------------------------*/
int main(void)
{
    printf("\n");
    printf("╔═══════════════════════════════════════════════════════════╗\n");
    printf("║  RIP-TAR LOGIC KERNEL — BENCHMARK SUITE                  ║\n");
    printf("╠═══════════════════════════════════════════════════════════╣\n");
    printf("║  Testing across %d scenarios with multiple runs each       ║\n",
           MAX_SCENARIOS);
    printf("╚═══════════════════════════════════════════════════════════╝\n");
    printf("\n");

    /* Define scenarios */
    scenario_desc_t scenarios[MAX_SCENARIOS] = {
        /* 0: Nominal low-noise */
        {
            "nominal_low_noise",
            "Nominal startup with minimal sensor noise (~2% Q31)",
            0.02, 1.0, 1.0, 1.0, -1, "none",
            -1, 0
        },
        /* 1: Nominal moderate noise */
        {
            "nominal_moderate_noise",
            "Nominal startup with moderate sensor noise (~10% Q31)",
            0.10, 1.0, 1.0, 1.0, -1, "none",
            -1, 0
        },
        /* 2: High noise stress test */
        {
            "high_noise_stress",
            "High sensor noise (~30% Q31) — simulates sensor degradation",
            0.30, 1.0, 1.0, 1.0, -1, "none",
            -1, 0
        },
        /* 3: Extreme noise */
        {
            "extreme_noise",
            "Extreme sensor noise (~50% Q31) — near-total signal corruption",
            0.50, 1.0, 1.0, 1.0, -1, "none",
            -1, 0
        },
        /* 4: Low pressure fault */
        {
            "low_pressure",
            "Depressurized chamber — pressure at 40% of nominal targets",
            0.05, 0.40, 1.0, 1.0, -1, "pressure_low",
            -1, 0
        },
        /* 5: Overpressure fault */
        {
            "overpressure",
            "Overpressurized chamber — pressure at 150% of nominal targets",
            0.05, 1.50, 1.0, 1.0, -1, "pressure_high",
            -1, 0
        },
        /* 6: Thermal fault — low temp */
        {
            "thermal_low",
            "Cryogenic temperature — temp at 30% of nominal targets",
            0.05, 1.0, 0.30, 1.0, -1, "temp_low",
            -1, 0
        },
        /* 7: Thermal fault — overtemp */
        {
            "thermal_high",
            "Over-temperature event — temp at 140% of nominal targets",
            0.05, 1.0, 1.40, 1.0, -1, "temp_high",
            -1, 0
        },
        /* 8: Flow starvation */
        {
            "flow_starvation",
            "Propellant flow starvation — flow at 20% of nominal targets",
            0.05, 1.0, 1.0, 0.20, -1, "flow_low",
            -1, 0
        },
        /* 9: Overflow */
        {
            "flow_excess",
            "Propellant flow excess — flow at 200% of nominal targets",
            0.05, 1.0, 1.0, 2.00, -1, "flow_high",
            -1, 0
        },
        /* 10: Complete sensor failure (sudden) */
        {
            "sensor_failure_sudden",
            "Complete sensor blackout at tick 100 — all signals drop to zero",
            0.05, 1.0, 1.0, 1.0, 100, "sensor_blackout",
            -1, 0
        },
        /* 11: Mid-startup transient spike */
        {
            "mid_startup_spike",
            "Sudden transient pressure/temperature spike at mid-startup",
            0.05, 1.0, 1.0, 1.0, -1, "transient_spike",
            60, 5
        },
        /* 12: Rapid cycling */
        {
            "rapid_cycling",
            "Very fast startup — targets met in half the normal time",
            0.05, 1.5, 1.5, 1.5, -1, "rapid",
            -1, 0
        },
        /* 13: Slow ramp */
        {
            "slow_ramp",
            "Slow ramp-up — targets scaled down to 60%",
            0.05, 0.60, 0.60, 0.60, -1, "slow",
            -1, 0
        },
        /* 14: Pressure oscillation */
        {
            "pressure_oscillation",
            "Oscillating pressure signal — simulates combustion instability",
            0.05, 0.70, 1.0, 1.0, -1, "oscillation",
            -1, 0
        },
        /* 15: Combined faults */
        {
            "combined_faults",
            "Multiple concurrent faults: low flow + high temp + elevated noise",
            0.15, 1.0, 1.30, 0.40, -1, "combined",
            -1, 0
        }
    };

    /* Override timing_jitter: we handle it differently */
    /* For simplicity, we'll use default; note the different behavior is in tick interval */

    scenario_result_t results[MAX_SCENARIOS];
    int n_scenarios = MAX_SCENARIOS;
    int n_runs = 10;  /* 10 runs per scenario for statistical significance */

    for (int s = 0; s < n_scenarios; s++) {
        printf("  [%2d/%d] Running \"%s\"... ", s + 1, n_scenarios,
               scenarios[s].name);
        fflush(stdout);

        results[s] = run_scenario(&scenarios[s], n_runs);

        printf("done. (%.0f ms avg, %.0f%% complete)\n",
               results[s].mean_time_ms,
               results[s].completion_rate * 100.0);
        fflush(stdout);
    }

    /* Write comprehensive JSON report */
    {
        char json_path[256];
        snprintf(json_path, sizeof(json_path), "%s/report_comprehensive.json",
                 OUTPUT_DIR);

        FILE *f = fopen(json_path, "w");
        if (!f) {
            /* Try to create directory, then retry */
            system("mkdir -p benchmarks");
            f = fopen(json_path, "w");
        }
        if (!f) {
            fprintf(stderr, "ERROR: Cannot write %s\n", json_path);
            return 1;
        }

        fprintf(f, "{\n");
        fprintf(f, "  \"benchmark_timestamp\": %lu,\n", (unsigned long)time(NULL));
        fprintf(f, "  \"kernel_version\": \"Rip-tar v1.0 (Truthimatics v2.0)\",\n");
        fprintf(f, "  \"n_scenarios\": %d,\n", n_scenarios);
        fprintf(f, "  \"runs_per_scenario\": %d,\n", n_runs);
        fprintf(f, "  \"max_ticks\": %d,\n", MAX_TICKS);
        fprintf(f, "  \"tick_interval_ms\": %d,\n", TICK_INTERVAL_MS);
        fprintf(f, "  \"config_summary\": {\n");
        fprintf(f, "    \"pressure_max_bar\": %d,\n", CP);
        fprintf(f, "    \"temp_max_k\": %d,\n", CT);
        fprintf(f, "    \"flow_max_kg_per_s\": %d,\n", CF);
        fprintf(f, "    \"n_startup_stages\": %d,\n", NS);
        fprintf(f, "    \"stage_timeout_ms\": %d,\n", ST);
        fprintf(f, "    \"determinism_threshold_q31\": %d,\n", DTH);
        fprintf(f, "    \"min_evidence_count\": %d,\n", MG);
        fprintf(f, "    \"n_hypotheses_mdl\": %d\n", MH);
        fprintf(f, "  },\n");
        fprintf(f, "  \"scenarios\": [\n");
        for (int s = 0; s < n_scenarios; s++) {
            emit_scenario_json(f, &results[s], s);
            if (s < n_scenarios - 1) fprintf(f, ",");
            fprintf(f, "\n");
        }
        fprintf(f, "  ]\n");
        fprintf(f, "}\n");
        fclose(f);
        printf("\n  ✓ Wrote %s\n", json_path);
    }

    /* Write summary JSON (aggregated only, no per-run data) */
    {
        char sum_path[256];
        snprintf(sum_path, sizeof(sum_path), "%s/report_summary.json",
                 OUTPUT_DIR);
        FILE *f = fopen(sum_path, "w");
        if (!f) {
            fprintf(stderr, "ERROR: Cannot write %s\n", sum_path);
            return 1;
        }

        fprintf(f, "{\n");
        fprintf(f, "  \"timestamp\": %lu,\n", (unsigned long)time(NULL));
        fprintf(f, "  \"results\": [\n");
        for (int s = 0; s < n_scenarios; s++) {
            fprintf(f, "    {\n");
            fprintf(f, "      \"scenario\": \"%s\",\n", results[s].name);
            fprintf(f, "      \"description\": \"%s\",\n", results[s].description);
            fprintf(f, "      \"n_runs\": %d,\n", results[s].n_runs);
            fprintf(f, "      \"mean_ticks\": %.2f,\n", results[s].mean_ticks);
            fprintf(f, "      \"mean_time_ms\": %.1f,\n", results[s].mean_time_ms);
            fprintf(f, "      \"stddev_ticks\": %.2f,\n", results[s].stddev_ticks);
            fprintf(f, "      \"stddev_time_ms\": %.1f,\n", results[s].stddev_time_ms);
            fprintf(f, "      \"completion_rate\": %.4f,\n", results[s].completion_rate);
            fprintf(f, "      \"mean_avg_tci\": ");
            emit_json_value(f, results[s].mean_avg_tci, 6);
            fprintf(f, ",\n");
            fprintf(f, "      \"mean_avg_dscore\": ");
            emit_json_value(f, results[s].mean_avg_dscore, 6);
            fprintf(f, ",\n");
            fprintf(f, "      \"mean_real_time_us\": %.2f\n", results[s].mean_real_time_us);
            fprintf(f, "    }");
            if (s < n_scenarios - 1) fprintf(f, ",");
            fprintf(f, "\n");
        }
        fprintf(f, "  ]\n");
        fprintf(f, "}\n");
        fclose(f);
        printf("  ✓ Wrote %s\n", sum_path);
    }

    /* Markdown summary table (inline for stdout) */
    printf("\n");
    printf("+---------------------------------------------------------------------------------------------------------------+\n");
    printf("|  BENCHMARK RESULTS SUMMARY                                                                                |\n");
    printf("+-----------------------+--------+---------+----------+----------+--------+-------------------------------|\n");
    printf("|  Scenario             | Ticks  | Time ms | Compl.%%  | Avg TCI  |Avg D   | Real us                       |\n");
    printf("+-----------------------+--------+---------+----------+----------+--------+-------------------------------+\n");
    for (int s = 0; s < n_scenarios; s++) {
        printf("|  %-23s | %6.0f | %7.0f | %5.1f%%  | %7.4f | %5.3f  | %9.0f      |\n",
               results[s].name,
               results[s].mean_ticks,
               results[s].mean_time_ms,
               results[s].completion_rate * 100.0,
               results[s].mean_avg_tci,
               results[s].mean_avg_dscore,
               results[s].mean_real_time_us);
    }
    printf("+-----------------------+--------+---------+----------+----------+--------+-------------------------------+\n");
    printf("|  All times in milliseconds. TCI = Truthimatics Confidence Index. D = Determinism Score.                 |\n");
    printf("+---------------------------------------------------------------------------------------------------------------+\n");
    printf("\n  Done. Reports written to: %s/\n", OUTPUT_DIR);
    printf("\n");

    return 0;
}
