#include "sha256mpc/api.hpp"

#include <iostream>

int main() {
  sha256mpc::SetupParams params;
  params.party_count = 3;
  params.security_level_bits = 128;

  sha256mpc::HashInput demo_input{{'d', 'e', 'm', 'o'}};
  auto setup = sha256mpc::offline_setup(params, {demo_input});
  std::cout << "Generated payloads: " << setup.per_party.size() << "\n";
  for (std::size_t i = 0; i < setup.per_party.size(); ++i) {
    const auto &art = setup.per_party[i];
    std::cout << "Party " << i << " session="
              << sha256mpc::hex_encode(art.session.bytes)
              << " payload=" << sha256mpc::hex_encode(art.payload) << "\n";
    auto digest = sha256mpc::evaluate_demo(art.session, demo_input);
    if (digest) {
      std::cout << "  demo digest=" << sha256mpc::hex_encode(digest->digest)
                << "\n";
    }
  }
  return 0;
}
