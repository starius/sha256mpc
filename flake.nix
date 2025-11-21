{
  description = "sha256mpc development environment";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-24.05";

  outputs = { self, nixpkgs }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAllSystems = f: nixpkgs.lib.genAttrs systems (system: f system);
    in {
      packages = forAllSystems (system:
        let
          pkgs = import nixpkgs { inherit system; };
        in {
          default = let
            cmakeArgs = [ "-GNinja" ];
          in pkgs.stdenv.mkDerivation {
            pname = "sha256mpc";
            version = "0.0.1";
            src = ./.;
            nativeBuildInputs = [ pkgs.cmake pkgs.ninja pkgs.pkg-config pkgs.clang ];
            buildInputs = [];
            configurePhase = ''
              runHook preConfigure
              cmake -S . -B build ${pkgs.lib.concatStringsSep " " cmakeArgs}
              runHook postConfigure
            '';
            buildPhase = ''
              runHook preBuild
              cmake --build build
              runHook postBuild
            '';
            installPhase = ''
              runHook preInstall
              cmake --install build --prefix $out
              runHook postInstall
            '';
          };
        });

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
