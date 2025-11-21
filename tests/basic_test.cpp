#include "sha256mpc/api.hpp"

#include <cassert>
#include <iostream>

int main() {
  sha256mpc::SetupParams params;
  params.party_count = 2;
  auto setup = sha256mpc::offline_setup(params);
  assert(setup.per_party.size() == params.party_count);
  sha256mpc::HashInput input{{'t', 'e', 's', 't'}};
  auto digest = sha256mpc::evaluate_demo(setup.per_party[0].session, input);
  assert(digest.has_value());
  std::cout << sha256mpc::hex_encode(digest->digest) << "\n";
  return 0;
}
