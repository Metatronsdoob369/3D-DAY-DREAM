# Splitux EOS Emulator

A lightweight, offline-friendly C library that emulates the Epic Online Services (EOS) SDK for local game testing and deterministic network verification.

## Core Features
*   **Zero Dependencies:** A drop-in mock SDK that compiles cleanly and doesn't require connecting to the real Epic Games backend.
*   **Deterministic Callbacks:** All callbacks (login, session creation) are queued and fire *only* when the main game thread calls `EOS_Platform_Tick()`. This eliminates race conditions and makes execution mathematically predictable.
*   **Local UDP Networking:** Mocks the EOS P2P interface using real localhost UDP sockets. Pseudo-account IDs (e.g., `local_player:7777`) are dynamically bound to local ports (e.g., `127.0.0.1:7777`), allowing multiple game instances to communicate on the same machine.

## WhiteGlove Agent Husk Integration (Scaffold Ideas)
This emulator was architected specifically to be molded into a test bench for the **WhiteGlove Agent Husk**:
1.  **SimHash Drift Verification:** Because `EOS_Platform_Tick` is deterministic, WhiteGlove can run generated game logic against this emulator repeatedly. The exact sequence of API calls, callbacks, and network state changes will remain mathematically identical, preventing SimHash drift guards from throwing false positives.
2.  **Logic Ingestion:** You can use this emulator to run test suites offline, capture the `stdout` or memory state, and feed it back into GPT/WhiteGlove. It gives the AI "understanding" of how the networking logic executes in real-time without the noise of internet latency or Epic server outages.
3.  **Headless Testing:** By binding to `127.0.0.1`, WhiteGlove can easily spin up two headless background processes of a multiplayer game, have them connect via this mocked P2P interface, and verify that the multiplayer sync logic works flawlessly.

## How to Compile & Run
The emulator uses a simple `Makefile` for compilation.

```bash
# 1. Compile the library and the local testbench
make

# 2. Run the first instance (binds to port 7777)
./local_testbench

# 3. In a separate terminal, run the second instance (binds to port 7778)
./local_testbench 2
```

The two instances will log in locally and pass UDP packets to each other over the mocked P2P interface.

## Directory Structure
*   `include/eos_sdk.h` - The mock headers mimicking Epic's real SDK.
*   `src/platform.c` - Deterministic tick and platform initialization.
*   `src/connect.c` - Offline mock login handling.
*   `src/sessions.c` - Local session indexing.
*   `src/p2p.c` - UDP socket routing mimicking Epic's STUN/TURN P2P interface.
*   `samples/local_testbench.c` - A basic CLI app demonstrating the P2P connection flow.
