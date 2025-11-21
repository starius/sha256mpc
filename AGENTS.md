# AGENT LOG

## 2024-??-?? (initial scaffolding)
- Initialized README with project scope, dependencies, and architecture outline.
- Added AGENTS log for ongoing updates.
- Created docs/design_overview.md capturing preprocessing/online/API plans.
- Added flake.nix dev environment (Clang/CMake/etc.) with hooks for MP-SPDZ/libOTe.

## 2024-??-?? (build/tooling skeleton)
- Added CMake project building a placeholder static library (`sha256mpc`), example binary, and basic test.
- Created public header `include/sha256mpc/api.hpp` and stub implementation `src/api.cpp`.
- Added `examples/setup_demo.cpp` showcasing setup/evaluate scaffolding; wired tests into CTest.
- Introduced `Makefile` convenience targets (`build`, `test`, `nix-build`).
- Updated flake outputs to provide a buildable package (`nix build`).
- Documented build/test instructions in README.
- Verified toolchain via `cmake -S . -B build -G "Unix Makefiles"`, `cmake --build build`,
  `ctest --test-dir build`, `./build/sha256mpc_setup_demo`, and `nix build`.
