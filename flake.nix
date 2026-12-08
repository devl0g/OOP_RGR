{
  description = "A development shell flake";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
  };

  outputs = { self, nixpkgs }:
    let
      supportedSystems = [ "x86_64-linux" "aarch64-linux" "x86_64-darwin" "aarch64-darwin" ];
      forAllSystems = nixpkgs.lib.genAttrs supportedSystems;
    in
    {
      devShells = forAllSystems (system:
        let
          pkgs = import nixpkgs { inherit system; };
        in
        {
          default = pkgs.mkShell.override { stdenv = pkgs.clangStdenv; } {
            nativeBuildInputs = with pkgs; [
              git
              clang-tools
              pkg-config
              ninja
              gnumake
              cmake

              wayland-scanner

              # LSPs
              neocmakelsp
            ];

            buildInputs = with pkgs; [
              wayland
              wayland-protocols
              libxkbcommon
              libffi
              libGL

              libX11
              libXrandr
              libXinerama
              libXcursor
              libXi
            ];

            shellHook = ''
            export LD_LIBRARY_PATH="${pkgs.wayland}/lib:$LD_LIBRARY_PATH"
            export LD_LIBRARY_PATH="${pkgs.libxkbcommon}/lib:$LD_LIBRARY_PATH"
            '';
          };
        });
    };
}
