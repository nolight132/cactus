{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  };

  outputs =
    { self, nixpkgs }:
    let
      systems = [
        "x86_64-linux"
        "aarch64-linux"
        "x86_64-darwin"
        "aarch64-darwin"
      ];
      forEachSystem = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});
    in
    {
      devShells = forEachSystem (
        pkgs:
        let
          testShells = with pkgs; [
            bashInteractive
            zsh
            fish
          ];

          mkDevShell =
            { withTestShells }:
            pkgs.mkShell {
              packages =
                with pkgs;
                [
                  meson
                  mesonlsp
                  ninja
                  just
                  pkg-config
                  pkgs.llvmPackages_22.clang-tools
                ]
                ++ lib.optionals stdenv.hostPlatform.isLinux [
                  gdb
                  valgrind
                ]
                ++ lib.optionals stdenv.hostPlatform.isDarwin [
                  lldb
                ]
                ++ lib.optionals withTestShells testShells;

              buildInputs = with pkgs; [
                sqlite
              ];

              hardeningDisable = [ "fortify" ];
            };
        in
        {
          default = mkDevShell { withTestShells = true; };
          noShells = mkDevShell { withTestShells = false; };
        }
      );
    };
}
