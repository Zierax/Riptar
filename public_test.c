/*============================================================================
 * public_test.c — Rip-tar Public Test Harness (Obfuscated)
 *
 * Read GUIDE.md before using.
 *
 * Compile:  gcc -std=c99 -O2 -Wall -Wextra -o public_test public_test.c riptar_kernel_obfuscated.c -lm
 * Run:      ./public_test < input.csv
 *           ./public_test -f input.csv -v
 *           ./public_test -h
 *============================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <math.h>

/* ── XOR-once string encoding ─────────────────────────── */
#define XK 0xA5u
#define STR_ONCE(b) do{static int _sd_=0;if(!_sd_){size_t _i_;for(_i_=0;(b)[_i_];_i_++)(b)[_i_]^=(char)XK;_sd_=1;}}while(0)

/* ── Public config ──────────────────────────────────────── */
#include "public_config.h"

/* ── Kernel API (standalone obfuscated kernel) ─────────── */
#include "riptar_api.h"

/* ═══════════════════════════════════════════════════════════════════
 * ENCODED STRING HELPERS (XOR'd with 0xA5, decoded once)
 * ═══════════════════════════════════════════════════════════════════ */
static const char* L0(void){static char b[]={0xD7,0xC0,0xCF,0xC0,0xC6,0xD1,0x00};STR_ONCE(b);return b;} /* reject */
static const char* L1(void){static char b[]={0xD2,0xC0,0xC4,0xCE,0x00};STR_ONCE(b);return b;}          /* weak */
static const char* L2(void){static char b[]={0xD0,0xCB,0xC6,0xC0,0xD7,0xD1,0xC4,0xCC,0xCB,0x00};STR_ONCE(b);return b;} /* uncertain */
static const char* L3(void){static char b[]={0xD5,0xD7,0xCA,0xC7,0xC4,0xC7,0xC9,0xC0,0x00};STR_ONCE(b);return b;} /* probable */
static const char* L4(void){static char b[]={0xC1,0xC0,0xD1,0xC0,0xD7,0xC8,0xCC,0xCB,0xCC,0xD6,0xD1,0xCC,0xC6,0x00};STR_ONCE(b);return b;} /* deterministic */
static const char* L5(void){static char b[]={0xC9,0xCA,0xC6,0xCE,0xC0,0xC1,0x00};STR_ONCE(b);return b;} /* locked */
static const char* Lx(void){static char b[]={0xD0,0xCB,0xCE,0xCB,0xCA,0xD2,0xCB,0x00};STR_ONCE(b);return b;} /* unknown */

static const char* lbl(uint8_t v){
    switch(v){
        case 0: return L0(); case 1: return L1(); case 2: return L2();
        case 3: return L3(); case 4: return L4(); case 5: return L5();
        default: return Lx();
    }
}

/* Stage names */
static const char* S0(void){static char b[]={0xD5,0xD0,0xD7,0xC2,0xC0,0x00};STR_ONCE(b);return b;} /* purge */
static const char* S1(void){static char b[]={0xD5,0xD7,0xC0,0xC7,0xD0,0xD7,0xCB,0xC0,0xD7,0x00};STR_ONCE(b);return b;} /* preburner */
static const char* S2(void){static char b[]={0xC8,0xC4,0xCC,0xCB,0x00};STR_ONCE(b);return b;}      /* main */
static const char* S3(void){static char b[]={0xD1,0xCD,0xD7,0xCA,0xD1,0xD1,0xC9,0xC0,0x00};STR_ONCE(b);return b;} /* throttle */
static const char* S4(void){static char b[]={0xC3,0xD0,0xC9,0xC9,0x00};STR_ONCE(b);return b;}      /* full */
static const char* S5(void){static char b[]={0xCB,0xCA,0xC8,0xCC,0xCB,0xC4,0xC9,0x00};STR_ONCE(b);return b;} /* nominal */
static const char* Sx(void){return Lx();}

static const char* sname(uint8_t v){
    switch(v){
        case 0: return S0(); case 1: return S1(); case 2: return S2();
        case 3: return S3(); case 4: return S4(); case 5: return S5();
        default: return Sx();
    }
}

/* Tool name */
static const char* TOOL(void){static char b[]={0xD7,0xCC,0xD5,0xD1,0xC4,0xD7,0x00};STR_ONCE(b);return b;} /* riptar */
static const char* VERS(void){static char b[]={0xD5,0xD0,0xC7,0xC9,0xCC,0xC6,0xFA,0xD1,0xC0,0xD6,0xD1,0x00};STR_ONCE(b);return b;} /* public_test */

/* Help header */
static const char* HLP_TITLE(void){static char b[]={0xF7,0xCC,0xD5,0x88,0xD1,0xC4,0xD7,0x00};STR_ONCE(b);return b;} /* Rip-tar */
static const char* HLP_VER(void){static char b[]={0xD3,0x94,0x8B,0x95,0x00};STR_ONCE(b);return b;} /* v1.0 */
static const char* HLP_USAGE(void){static char b[]={0xF0,0xD6,0xC4,0xC2,0xC0,0x9F,0x85,0x8B,0x8A,0xD5,0xD0,0xC7,0xC9,0xCC,0xC6,0xFA,0xD1,0xC0,0xD6,0xD1,0x85,0xFE,0xCA,0xD5,0xD1,0xCC,0xCA,0xCB,0xD6,0xF8,0x00};STR_ONCE(b);return b;} /* Usage: ./public_test [options] */
static const char* HLP_F(void){static char b[]={0xF7,0xC0,0xC4,0xC1,0x85,0xE6,0xF6,0xF3,0x85,0xCC,0xCB,0xD5,0xD0,0xD1,0x00};STR_ONCE(b);return b;} /* Read CSV input */
static const char* HLP_V(void){static char b[]={0xF3,0xC0,0xD7,0xC7,0xCA,0xD6,0xC0,0x85,0xC8,0xCA,0xC1,0xC0,0x00};STR_ONCE(b);return b;} /* Verbose mode */
static const char* HLP_H(void){static char b[]={0xF6,0xCD,0xCA,0xD2,0x85,0xCD,0xC0,0xC9,0xD5,0x00};STR_ONCE(b);return b;} /* Show help */

/* ═══════════════════════════════════════════════════════════════════
 * CSV INPUT PARSER
 * Format: timestamp_ms,chamber_p_bar,preburner_p_bar,
 *         ox_p_bar,fuel_p_bar,chamber_temp_k,preburner_temp_k,
 *         turbine_temp_k,ox_flow_kgps,fuel_flow_kgps,
 *         pump_speed_ox,pump_speed_fuel
 * ═══════════════════════════════════════════════════════════════════ */
static int parsecsv(const char *line, signal_t *sig, uint32_t *ts_out){
    double v[11]; int n; uint32_t ts;
    n = sscanf(line, "%u,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf",
               &ts, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5],
               &v[6], &v[7], &v[8], &v[9], &v[10]);
    if(n < 12) return -1;
    if(ts_out) *ts_out = ts;
    memset(sig, 0, sizeof(*sig));
    sig->a0 = (q16_t)(int32_t)(v[0] / (double)ENG_P_MAX * 65536.0);
    sig->a1 = (q16_t)(int32_t)(v[1] / (double)ENG_P_MAX * 65536.0);
    sig->a2 = (q16_t)(int32_t)(v[2] / (double)ENG_P_MAX * 65536.0);
    sig->a3 = (q16_t)(int32_t)(v[3] / (double)ENG_P_MAX * 65536.0);
    sig->a4 = (q16_t)(int32_t)(v[4] / (double)ENG_T_MAX * 65536.0);
    sig->a5 = (q16_t)(int32_t)(v[5] / (double)ENG_T_MAX * 65536.0);
    sig->a6 = (q16_t)(int32_t)(v[6] / (double)ENG_T_MAX * 65536.0);
    sig->a7 = (q16_t)(int32_t)(v[7] / (double)ENG_F_MAX * 65536.0);
    sig->a8 = (q16_t)(int32_t)(v[8] / (double)ENG_F_MAX * 65536.0);
    sig->a9 = (q16_t)(int32_t)(v[9] / (double)ENG_F_MAX * 65536.0);
    sig->a10 = (q16_t)(int32_t)(v[10] / (double)ENG_F_MAX * 65536.0);
    sig->a11 = ts;
    return 0;
}

/* ═══════════════════════════════════════════════════════════════════
 * HELP
 * ═══════════════════════════════════════════════════════════════════ */
static void print_help(void){
    printf("\n%s %s\n\n", HLP_TITLE(), HLP_VER());
    printf("  %s\n", HLP_USAGE());
    printf("    -f <file>  %s\n", HLP_F());
    printf("    -v         %s\n", HLP_V());
    printf("    -h         %s\n", HLP_H());
    printf("\n");
}

/* ═══════════════════════════════════════════════════════════════════
 * MAIN
 * ═══════════════════════════════════════════════════════════════════ */
int main(int argc, char **argv){
    FILE *in = stdin;
    char line[4096];
    unsigned long line_num = 0;

    for(int i = 1; i < argc; i++){
        if(argv[i][0] == '-' && argv[i][1] == 'f' && i+1 < argc){
            in = fopen(argv[++i], "r");
            if(!in){
                fprintf(stderr, "error: cannot open '%s'\n", argv[i]);
                return 1;
            }
        } else if(argv[i][0] == '-' && argv[i][1] == 'v'){
            continue;
        } else if(argv[i][0] == '-' && argv[i][1] == 'h'){
            print_help();
            return 0;
        }
    }

    /* ── Initialise kernel ── */
    truthimatics_engine_t eng;
    truthimatics_init(&eng);
    startup_context_t ctx;
    startup_init(&ctx);
    ctx.l3 = SR;
    ctx.l2 = 0;
    ctx.l6.h3 = SR;

    /* ── Output JSON header ── */
    printf("{\n");
    printf("  \"tool\": \"%s\",\n", TOOL());
    printf("  \"version\": \"%s\",\n", VERS());
    printf("  \"config\": {\n");
    printf("    \"p_max_bar\": %d,\n", ENG_P_MAX);
    printf("    \"t_max_k\": %d,\n", ENG_T_MAX);
    printf("    \"f_max_kgps\": %d,\n", ENG_F_MAX);
    printf("    \"n_stages\": %d,\n", ENG_N_STAGES);
    printf("    \"d_thresh_q31\": \"0x%08X\",\n", (unsigned)ENG_D_THRESH);
    printf("    \"stage_to_ms\": %d\n", ENG_STAGE_TO_MS);
    printf("  },\n");
    printf("  \"ticks\": [\n");

    uint32_t tick = 0;
    uint32_t n_ticks = 0;
    int first_tick = 1;

    /* ── Process input ── */
    while(fgets(line, sizeof(line), in)){
        line_num++;
        /* Skip empty lines and comments */
        if(line[0] == '\n' || line[0] == '#') continue;
        /* Skip header line if it starts with t/T */
        if(line_num == 1 && (line[0] == 't' || line[0] == 'T')) continue;

        signal_t sig;
        uint32_t ts;
        if(parsecsv(line, &sig, &ts) != 0) continue;

        q31_t budget = (q31_t)BT;
        verdict_t v = truthimatics_predict(&eng, &sig, budget);
        startup_step(&ctx, &sig, ts, &v);

        if(!first_tick) printf(",\n");
        printf("    {\"tick\":%u,\"ts\":%u,\"verdict\":\"%s\"",
               tick, ts, lbl(v.e0));
        printf(",\"tci\":%.4f,\"d\":%.4f",
               (double)v.e1 / 2147483647.0,
               (double)v.e5 / 2147483647.0);
        printf(",\"stage\":%u,\"stage_name\":\"%s\"",
               (unsigned)ctx.l1,
               sname(ctx.l1));
        printf(",\"status\":\"%s\"",
               ctx.l3 == SC ? "COMPLETE" :
               ctx.l3 == SA ? "ABORT" :
               ctx.l3 == SR ? "RUNNING" : "INIT");
        printf("}");

        first_tick = 0;
        tick++;
        n_ticks++;
        if(tick >= 5000) break;
    }

    printf("\n  ],\n");

    /* ── Summary ── */
    printf("  \"summary\": {\n");
    printf("    \"total_ticks\": %u,\n", n_ticks);
    printf("    \"total_time_ms\": %u,\n", ctx.l4);
    printf("    \"startup_status\": \"%s\",\n",
           ctx.l3 == SC ? "COMPLETE" :
           ctx.l3 == SA ? "ABORT" : "RUNNING");
    printf("    \"final_stage\": %u,\n", (unsigned)ctx.l1);
    printf("    \"final_stage_name\": \"%s\",\n", sname(ctx.l1));
    printf("    \"abort_reason\": %u,\n", (unsigned)ctx.l5);
    printf("    \"samples_processed\": %u\n", eng.k3);
    printf("  },\n");

    /* ── Gate weights ── */
    printf("  \"gate_weights\": [%.4f, %.4f, %.4f, %.4f]\n",
           (double)eng.k5[0] / 2147483647.0,
           (double)eng.k5[1] / 2147483647.0,
           (double)eng.k5[2] / 2147483647.0,
           (double)eng.k5[3] / 2147483647.0);

    printf("}\n");

    if(in != stdin) fclose(in);
    return (ctx.l3 == SC) ? 0 : 1;
}
