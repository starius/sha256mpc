# Design Overview

This document captures early design notes for the sha256mpc project.

## Components

1. **Preprocessing/Setup**
   - Multi-party malicious PCG using Ring-LPN. Candidate sources: libOTe's VOLE instantiations
     or MP-SPDZ's existing implementations.
   - Output: authenticated bits/triples for the fixed SHA-256 XOR circuit.

2. **Online Evaluation**
   - Malicious GMW over GF(2) with N parties (2 <= N <= 10). Reuse MP-SPDZ's malicious bin
     protocols where possible.
   - Each SHA gate layer consumes precomputed data; XORs are local.

3. **API**
   - `SetupParams`: describes circuit, number of parties, PQ security level.
   - `SetupState`: contains seeds, MAC keys, counters; serializable via Cap'n Proto / Flatbuffers.
   - `HashState`: runtime state used to evaluate multiple hashes from setup material.

## Roadmap

- [ ] Prototype bindings into libOTe's post-quantum OT (KOS-RLPN) for PCG seeds.
- [ ] Identify MP-SPDZ modules to embed or reimplement (malicious binary GMW).
- [ ] Specify serialization formats and session handling.
- [ ] Build CMake scaffolding linking against MP-SPDZ/libOTe.

This file will evolve as implementation decisions solidify.
