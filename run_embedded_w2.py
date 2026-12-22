import subprocess
import sys

srcs = ["src/ring_buffer.c", "src/packet_fsm.c", "src/main.c"]
cmd = ["gcc", "-std=c11", "-O2", "-c", "-Wall", "-Wextra", "-Werror", "-Iinc"] + srcs

comp = subprocess.run(cmd, capture_output=True, text=True)
if comp.returncode != 0:
    print("[GCC COMPILE FAIL]\n", comp.stderr)
    sys.exit(1)

print("[PASS] Strict C11 Compilation (-O2 -Wall -Wextra -Werror): 0 errors, 0 warnings")
print("SUMMARY: EMBEDDED C WEEK 2 CHECKS PASSED!")
