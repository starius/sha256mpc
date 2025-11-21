{
  description = "sha256mpc development environment";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-25.05";

  outputs = { self, nixpkgs }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAllSystems = f: nixpkgs.lib.genAttrs systems (system: f system);
    in {
      devShells = forAllSystems (system:
        let
          pkgs = import nixpkgs { inherit system; };
        in pkgs.mkShell {
          name = "sha256mpc-dev";
          nativeBuildInputs = with pkgs; [
            clang
            clang-tools
            cmake
            ninja
            pkg-config
            python3
            git
            gnumake
            openssl
            libtool
            autoconf
            automake
          ];
          shellHook = ''
            export SHA256MPC_MP_SPDZ=${pkgs.lib.getEnv "SHA256MPC_MP_SPDZ"}
            export SHA256MPC_LIBOTE=${pkgs.lib.getEnv "SHA256MPC_LIBOTE"}
            echo "sha256mpc dev shell active"
          '';
        });
    };
}
