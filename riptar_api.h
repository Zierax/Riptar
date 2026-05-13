#ifndef RIPTAR_API_H
#define RIPTAR_API_H

#include <stdint.h>
#include <stddef.h>

/* Fixed-point types */
typedef int32_t q31_t;
typedef int32_t q16_t;
typedef int32_t sensor_t;

/* Verdict labels */
#define VR 0
#define VW 1
#define VU 2
#define VP 3
#define VD 4
#define VL 5

/* Startup status */
#define SI 0
#define SR 1
#define SA 2
#define SC 3

/* Hypothesis status */
#define HD 0
#define HC 1
#define HA 2
#define HS 3
#define HL 4
#define HCH 5
#define HR 6
#define HI 7

/* Signal snapshot */
typedef struct {
    q16_t  a0;
    q16_t  a1;
    q16_t  a2;
    q16_t  a3;
    q16_t  a4;
    q16_t  a5;
    q16_t  a6;
    q16_t  a7;
    q16_t  a8;
    q16_t  a9;
    q16_t  a10;
    uint32_t a11;
} signal_t;

/* Hypothesis */
typedef struct {
    uint8_t  b0;
    uint8_t  b1;
    q31_t    b2;
    q31_t    b3;
    q31_t    b4;
    q31_t    b5;
    q31_t    b6;
    uint16_t b7;
    uint16_t b8;
    uint16_t b9;
    uint16_t b10;
} hypothesis_t;

/* Gate */
typedef struct {
    uint8_t  c0;
    q31_t    c1;
    q31_t    c2;
    q31_t    c3;
    q31_t    c4;
} gate_t;

/* Gate result */
typedef struct {
    uint8_t  d0;
    q31_t    d1;
    q31_t    d2;
    uint8_t  d3;
    q31_t    d4;
} gate_result_t;

/* Verdict */
typedef struct {
    uint8_t  e0;
    q31_t    e1;
    q31_t    e2;
    q31_t    e3;
    uint8_t  e4;
    q31_t    e5;
    q31_t    e6;
    q31_t    e7;
    uint8_t  e8;
    uint16_t e9;
    gate_result_t e10[4];
} verdict_t;

/* Baseline */
typedef struct {
    q31_t    f0[12];
    q31_t    f1[12][12];
    uint32_t f2;
    uint32_t f3;
    q31_t    f4;
} baseline_t;

/* Startup stage */
typedef struct {
    uint8_t  g0;
    q16_t    g1;
    q16_t    g2;
    q16_t    g3;
    uint32_t g4;
    uint8_t  g5;
} startup_stage_t;

/* Engine scan */
typedef struct {
    signal_t       h0;
    verdict_t      h1;
    startup_stage_t h2;
    uint8_t        h3;
    uint32_t       h4;
} engine_scan_t;

/* MDL hypothesis */
typedef struct {
    uint8_t  i0;
    uint8_t  i1;
    uint8_t  i2;
    q31_t    i3;
    q31_t    i4;
    uint8_t  i5;
    q31_t    i6;
} mdl_hypothesis_t;

/* MDL context */
typedef struct {
    mdl_hypothesis_t j0[4];
    uint8_t  j1;
    q31_t    j2;
    q31_t    j3;
    q31_t    j4;
    uint32_t j5;
} mdl_context_t;

/* Engine */
typedef struct {
    baseline_t    k0;
    gate_t        k1[4];
    mdl_context_t k2;
    uint32_t      k3;
    q31_t         k4;
    q31_t         k5[4];
} truthimatics_engine_t;

/* Startup context */
typedef struct {
    startup_stage_t l0[6];
    uint8_t         l1;
    uint32_t        l2;
    uint8_t         l3;
    uint32_t        l4;
    uint8_t         l5;
    engine_scan_t   l6;
} startup_context_t;

/* Engine config constants */
#define CP 400
#define CT 4000
#define CF 1000
#define CN 350
#define DTH 0x73333333
#define TP 0x59999999
#define TU 0x40000000
#define TW 0x26666666
#define MG 2
#define GM 0x4CCCCCCC
#define NS 6
#define ST 5000
#define SP1 50
#define SP2 100
#define SP3 200
#define SP4 280
#define SP5 340
#define SP6 350
#define ST1 500
#define ST2 1500
#define ST3 2500
#define ST4 3200
#define ST5 3500
#define ST6 3600
#define SF1 50
#define SF2 200
#define SF3 400
#define SF4 550
#define SF5 620
#define SF6 650
#define LR 0x0147AE14
#define WM 0x028F5C28
#define WX 0x7FFFFFFF
#define DK 0x0CCCCCCC
#define DI 100
#define MH 4
#define MC 256
#define BT 1000
#define G1 300
#define G2 150
#define G3 180
#define G4 170

/* ── Public API Function Declarations ── */
void truthimatics_init(truthimatics_engine_t *eng);
verdict_t truthimatics_predict(truthimatics_engine_t *eng, const signal_t *sig, q31_t budget);
void startup_init(startup_context_t *ctx);
void startup_step(startup_context_t *ctx, const signal_t *sig, uint32_t now_ms, const verdict_t *verdict);
uint8_t startup_is_complete(const startup_context_t *ctx);
uint8_t startup_is_aborted(const startup_context_t *ctx);
void truthimatics_feedback(truthimatics_engine_t *eng, uint8_t was_correct, const verdict_t *verdict);

#endif
