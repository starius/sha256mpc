# sha256mpc

Post-quantum, malicious-secure multiparty computation for hashing `SHA-256(XOR(a,b,...))`.

Goals:

- Support 2 <= N <= 10 parties in a malicious security model.
- Perform an expensive offline setup once (Ring-LPN PCG + malicious GMW preprocessing) and
  amortize across thousands of hash evaluations.
- Provide a pure, deterministic API similar to Go's `sha2pc`: each round is a pure function
  over explicit state structures; all randomness and sessions are caller supplied.
- Reuse battle-tested components:
  - [MP-SPDZ](https://github.com/data61/MP-SPDZ) for malicious GMW execution and authenticated shares.
  - [libOTe](https://github.com/osu-crypto/libOTe) for post-quantum OT/PCG building blocks.
- Offer bindings-friendly C++ core, with room for Go/Rust wrappers.

## Status

This repository currently contains planning scaffolding, build tooling, and API skeletons.
Implementation work will follow after the flake-based toolchain and API skeletons are in place.

## Repository layout

- `README.md`: This document.
- `AGENTS.md`: Running engineering log.
- `flake.nix`: Nix flake describing the toolchain (Clang, CMake, libOTe, MP-SPDZ).
- `docs/`: Design notes.
- `include/`: Public C++ headers for the sha256mpc API.
- `src/`: Library implementation (currently placeholder logic).
- `examples/`: Small CLI demos.
- `tests/`: Minimal test programs wired into `ctest`.

## Development environment

### Using Nix flake

```bash
nix develop
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

### Plain shell

Install Clang (or GCC), CMake, Ninja/Make. Then:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

To run the example binary:

```bash
./build/sha256mpc_setup_demo
```

### Nix build output

`nix build` produces a `result` directory with the static library and headers installed.

## Makefile helpers

- `make build` – configure + build into `./build`
- `make test` – run `ctest --test-dir build`
- `make nix-build` – invoke `nix build`
- `make clean` – remove `./build`

## Planned architecture

1. **Setup phase**
   - Use libOTe's Ring-LPN OT extension to seed a malicious PCG.
   - Drive MP-SPDZ's malicious GMW modules via a static linking layer to produce authenticated
     shares for the fixed SHA circuit.
   - Emit serializable `SetupPayload` for each participant (contains seeds, session IDs, MAC keys).

2. **Online/hash phase**
   - Consume authenticated triples from the setup cache to evaluate the SHA circuit using malicious GMW.
   - Each party calls a pure `HashRound(state, inputChunk)` function that returns updated state and
     digest shares.
   - At the end, parties reconstruct the digest (optionally via fairness gadgets if required).

3. **API**
   - `SetupParams{ partyCount, circuit, securityLevel }`
   - `SetupState` / `SetupPayload`: serializable via protobuf/flatbuffers.
   - `HashState`: per-party runtime state with unused triple counters.

## Dependencies

- C++20 toolchain (Clang recommended).
- [MP-SPDZ](https://github.com/data61/MP-SPDZ) checked out locally (path configurable via `SHA256MPC_MP_SPDZ` env var).
- [libOTe](https://github.com/osu-crypto/libOTe) for OT/PCG primitives (path configurable via `SHA256MPC_LIBOTE`).
- Nix (optional but recommended) to leverage `flake.nix`.

## License

To be decided (likely Apache 2.0 or MIT, pending dependency compatibility).
