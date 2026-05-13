#!/usr/bin/env python3
"""generate_test_data.py — produce example CSV for the Rip-tar public test harness

Outputs a nominal Raptor-class FFSC startup sequence to stdout.
Pipe into public_test or redirect to a file:

    python generate_test_data.py | ./public_test
    python generate_test_data.py > my_data.csv
"""

MAX_P = 400   # bar
MAX_T = 4000  # K
MAX_F = 1000  # kg/s

# (pressure, temp, flow) targets for each of the 6 stages
STAGE_TARGETS = [
    (50,   500,   50),
    (100, 1500,  200),
    (200, 2500,  400),
    (280, 3200,  550),
    (340, 3500,  620),
    (350, 3600,  650),
]

def main():
    print("timestamp_ms,chamber_p,preburner_p,ox_p,fuel_p,"
          "chamber_t,preburner_t,turbine_t,ox_flow,fuel_flow,"
          "pump_ox,pump_fuel")
    for t in range(0, 1201, 50):
        stage = min(t // 200, 5)
        p_target, t_target, f_target = STAGE_TARGETS[stage]
        progress = (t % 200) / 200.0
        p_cur = p_target * (0.7 + progress * 0.35)
        t_cur = t_target * (0.7 + progress * 0.35)
        f_cur = f_target * (0.7 + progress * 0.35)
        print(f"{t},{p_cur:.1f},{p_cur*1.1:.1f},{p_cur*1.05:.1f},"
              f"{p_cur*0.95:.1f},{t_cur:.0f},{t_cur*1.12:.0f},"
              f"{t_cur*0.85:.0f},{f_cur:.1f},{f_cur*0.22:.1f},"
              f"{f_cur*0.85:.1f},{f_cur*0.80:.1f}")

if __name__ == "__main__":
    main()
