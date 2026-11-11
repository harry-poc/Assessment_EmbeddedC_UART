# Project 1 — UART Frame Parser (Embedded C)

**Scenario:** A security accessory receives framed bytes from an untrusted serial transport. Write a bounded incremental parser that never emits a corrupt packet.

### Framing specification

`[SYNC=0xA5][LEN=1..32][PAYLOAD (LEN bytes)][CHECKSUM]`

`CHECKSUM` is the bitwise XOR of `LEN` and all payload bytes (teaching-only checksum, **not** a cryptographic integrity mechanism). Bytes before `SYNC` are ignored. Malformed lengths and failed checksums must be dropped. A packet may arrive one byte at a time, and the parser must recover to accept later packets.

### Core task (35–45 minutes)

Implement `frame_parser_push()` in `src/frame.c` using the existing `frame_parser_t` state. It accepts one byte and returns `true` only when it has placed an entirely valid packet in `*out`. Never write past the output or parser buffers. Inspect `frame_encode()` and the tests for context. No heap allocations.

### Optional stretch

Design and implement `frame_parser_feed_bytes()` to consume a chunk and report or callback once per completed packet; add one test for two packets in the same input chunk.

### Build and test using VS Code terminal

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Open the folder in VS Code first. The first test run is **expected to fail** until the TODO is implemented. On Windows, use a configured C compiler and CMake generator; commands remain the same.

### Discuss during review

How should the parser react to malformed frames, transport noise, a device reset in the middle of a packet, or repeated invalid data? Why isn't XOR sufficient for firmware authentication?
