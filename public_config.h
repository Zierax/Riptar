/*============================================================================
 * public_config.h — Engine Configuration Template (Public Version)
 *
 * Edit the values below to match your Full-Flow Staged Combustion (FFSC)
 * engine. All thresholds are in real-world units (bar, Kelvin, kg/s).
 *
 * IMPORTANT: After editing, save this file and compile with:
 *   gcc -std=c99 -O2 -Wall -Wextra -I. -I.. -o public_test public_test.c -lm
 *
 * Default values: Raptor-class engine (~350 bar chamber pressure).
 *============================================================================*/
#ifndef PUBLIC_CONFIG_H
#define PUBLIC_CONFIG_H

/*--------------------------------------------------------------------------
 * 1. PHYSICAL SIGNAL RANGES
 *    Set these to your engine's operating envelope.
 *--------------------------------------------------------------------------*/

/* Chamber pressure: maximum expected (bar). Typical: 350-400 bar */
#define ENG_P_MAX       400
/* Chamber pressure: minimum expected (bar) */
#define ENG_P_MIN       0
/* Chamber pressure: nominal steady-state (bar) */
#define ENG_P_NOM       350

/* Preburner temperature: maximum expected (Kelvin). Typical: 3600-4000 K */
#define ENG_T_MAX       4000
/* Chamber temperature: minimum expected (Kelvin) */
#define ENG_T_MIN       200
/* Chamber temperature: nominal steady-state (Kelvin) */
#define ENG_T_NOM       3600

/* Total propellant flow: maximum expected (kg/s). Typical: 650-1000 kg/s */
#define ENG_F_MAX       1000
/* Total propellant flow: minimum expected (kg/s) */
#define ENG_F_MIN       0
/* Total propellant flow: nominal steady-state (kg/s) */
#define ENG_F_NOM       650

/* Oxidizer-to-Fuel ratio (O/F). Typical: 3.6 for methalox */
/* Q16.16 fixed-point: multiply by 65536 */
#define ENG_OF_NOM      235930      /* 3.60 * 65536 */
/* O/F tolerance band (Q16.16): 0.50 * 65536 */
#define ENG_OF_TOL      32768

/*--------------------------------------------------------------------------
 * 2. DECISION THRESHOLDS
 *    Control how conservative the kernel is before issuing commands.
 *
 * All thresholds are Q31 fixed-point [0, 1] where:
 *   - 0x7FFFFFFF = 1.000 (maximum confidence)
 *   - 0x40000000 = 0.500 (neutral)
 *   - 0x00000000 = 0.000 (no confidence)
 *--------------------------------------------------------------------------*/

/* Determinism threshold: minimum Determinism Score D to issue ADVANCE.
 * Higher = more conservative. Typical: 0.90 (0x73333333) */
#define ENG_D_THRESH    0x73333333

/* Minimum TCI for PROBABLE verdict. Typical: 0.70 (0x59999999) */
#define ENG_TCI_PROB    0x59999999
/* Minimum TCI for UNCERTAIN verdict. Typical: 0.50 (0x40000000) */
#define ENG_TCI_UNC     0x40000000
/* Minimum TCI for WEAK verdict. Typical: 0.30 (0x26666666) */
#define ENG_TCI_WEAK    0x26666666

/* Minimum number of gates that must agree. Typical: 2 */
#define ENG_MIN_EVID    2

/* Weakest acceptable single-gate score. Typical: 0.60 (0x4CCCCCCC) */
#define ENG_GATE_MIN    0x4CCCCCCC

/*--------------------------------------------------------------------------
 * 3. STARTUP SEQUENCE (6-stage)
 *    Pressure, temperature, and flow targets for each startup stage.
 *    Values are in real-world units (bar, K, kg/s).
 *--------------------------------------------------------------------------*/

#define ENG_N_STAGES    6
#define ENG_STAGE_TO_MS 5000   /* Max ms per stage before timeout */

/* Stage 0: PURGE — inert gas purge, sensor verification */
#define ENG_P_STG0      50
#define ENG_T_STG0      500
#define ENG_F_STG0      50

/* Stage 1: PREBURNER IGNITE — preburner light-off */
#define ENG_P_STG1      100
#define ENG_T_STG1      1500
#define ENG_F_STG1      200

/* Stage 2: MAIN IGNITION — main chamber ignition */
#define ENG_P_STG2      200
#define ENG_T_STG2      2500
#define ENG_F_STG2      400

/* Stage 3: THROTTLE RAMP — ramp to full thrust */
#define ENG_P_STG3      280
#define ENG_T_STG3      3200
#define ENG_F_STG3      550

/* Stage 4: FULL THRUST — full thrust verification */
#define ENG_P_STG4      340
#define ENG_T_STG4      3500
#define ENG_F_STG4      620

/* Stage 5: NOMINAL — nominal steady-state operation */
#define ENG_P_STG5      350
#define ENG_T_STG5      3600
#define ENG_F_STG5      650

/*--------------------------------------------------------------------------
 * 4. LEARNING & DRIFT (optional — use defaults for first run)
 *--------------------------------------------------------------------------*/

/* Gate weight learning rate. Q31: 0.01 = 0x0147AE14 */
#define ENG_LR          0x0147AE14
/* Minimum gate weight. Q31: 0.02 = 0x028F5C28 */
#define ENG_W_MIN       0x028F5C28
/* Maximum gate weight. Q31: 1.00 = 0x7FFFFFFF */
#define ENG_W_MAX       0x7FFFFFFF

/* Drift detection threshold (KL divergence). Q31: 0.10 = 0x0CCCCCCC */
#define ENG_DRIFT_KL    0x0CCCCCCC
/* Samples between drift checks. Default: 100 */
#define ENG_DRIFT_INT   100

/*--------------------------------------------------------------------------
 * 5. MDL (Minimum Description Length) Parameters
 *--------------------------------------------------------------------------*/

/* Number of competing hypotheses. Typical: 4 */
#define ENG_MDL_HYP     4
/* Complexity penalty per parameter (bits). Typical: 256 */
#define ENG_MDL_COST    256

/*--------------------------------------------------------------------------
 * 6. COMPUTATIONAL BUDGET
 *--------------------------------------------------------------------------*/

/* Total scheduling budget per tick. Typical: 1000 */
#define ENG_BUDGET      1000

/* Per-gate computational costs (normalized) */
#define ENG_COST_MDL    300
#define ENG_COST_PRES   150
#define ENG_COST_FLOW   180
#define ENG_COST_THRM   170

#endif /* PUBLIC_CONFIG_H */
