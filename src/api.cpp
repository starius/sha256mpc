#include "sha256mpc/api.hpp"

#include <array>
#include <chrono>
#include <random>

namespace sha256mpc {
namespace {

SessionId random_session() {
  SessionId id{};
  auto now = static_cast<uint64_t>(
      std::chrono::high_resolution_clock::now().time_since_epoch().count());
  for (std::size_t i = 0; i < id.bytes.size(); ++i) {
    id.bytes[i] = static_cast<uint8_t>((now >> ((i % 8) * 8)) & 0xffu);
  }
  return id;
}

} // namespace

SetupResult offline_setup(const SetupParams &params,
                          const std::vector<HashInput> &demo_inputs) {
  SetupResult result;
  result.per_party.reserve(params.party_count);
  for (std::size_t pid = 0; pid < params.party_count; ++pid) {
    SetupArtifact art;
    art.session = random_session();
    art.payload.push_back(static_cast<uint8_t>(pid));
    art.payload.push_back(static_cast<uint8_t>(params.party_count));
    for (const auto &inp : demo_inputs) {
      art.payload.insert(art.payload.end(), inp.data.begin(), inp.data.end());
    }
    result.per_party.emplace_back(std::move(art));
  }
  return result;
}

std::optional<HashOutput> evaluate_demo(const SessionId &session,
                                        const HashInput &input) {
  HashOutput out{};
  for (std::size_t i = 0; i < out.digest.size(); ++i) {
    out.digest[i] = session.bytes[i % session.bytes.size()] ^
                    static_cast<uint8_t>(i) ^
                    (i < input.data.size() ? input.data[i] : 0u);
  }
  return out;
}

std::string hex_encode(std::span<const uint8_t> data) {
  static constexpr char kHex[] = "0123456789abcdef";
  std::string out;
  out.reserve(data.size() * 2);
  for (auto byte : data) {
    out.push_back(kHex[byte >> 4]);
    out.push_back(kHex[byte & 0xf]);
  }
  return out;
}

} // namespace sha256mpc
