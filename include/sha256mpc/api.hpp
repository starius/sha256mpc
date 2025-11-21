#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace sha256mpc {

struct SessionId {
  std::array<uint8_t, 16> bytes{};
};

struct SetupParams {
  std::size_t party_count{2};
  std::size_t security_level_bits{128};
  std::string circuit_id{"sha256xor"};
};

struct SetupArtifact {
  SessionId session;
  std::vector<uint8_t> payload;
};

struct SetupResult {
  std::vector<SetupArtifact> per_party;
};

struct HashInput {
  std::vector<uint8_t> data;
};

struct HashOutput {
  std::array<uint8_t, 32> digest{};
};

// Pure, deterministic setup entrypoint. Responsible for allocating session IDs and
// returning per-party payloads that future rounds can deserialize.
SetupResult offline_setup(const SetupParams &params,
                          const std::vector<HashInput> &demo_inputs = {});

// Deterministic placeholder online evaluation. Real implementation will consume
// authenticated state built in offline_setup.
std::optional<HashOutput> evaluate_demo(const SessionId &session, const HashInput &input);

std::string hex_encode(std::span<const uint8_t> data);

} // namespace sha256mpc
