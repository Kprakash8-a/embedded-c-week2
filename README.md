# Embedded C & Firmware Data Structures - Week 2

Lock-free power-of-2 circular ring buffer and an $O(1)$ function-pointer state machine packet parser written in strict C11 (`-O2 -Wall -Wextra -Werror`) and verified with native runtime assertions on GitHub Actions CI.

## Modules Covered
1. **Lock-Free Circular Ring Buffer** (`inc/ring_buffer.h`, `src/ring_buffer.c`) — Power-of-2 bitwise wrap-around (`head & RING_BUF_MASK`), free-running unsigned indices, and overflow/underflow protection.
2. **Function-Pointer Packet Parser FSM** (`inc/packet_fsm.h`, `src/packet_fsm.c`) — $O(1)$ state-handler dispatch table parsing `[SOF][LEN][PAYLOAD][CRC]` frames with XOR checksum validation and noise resynchronization.
3. **Self-Checking Firmware Test Suite** (`src/main.c`) — Verifies buffer wrap-around, full rejection, valid packet parsing, and corrupted CRC detection.

## How to Run
```bash
python run_embedded_w2.py
gcc -std=c11 -O2 -Wall -Wextra -Werror -Iinc src/ring_buffer.c src/packet_fsm.c src/main.c -o fw_sim && ./fw_sim
```
