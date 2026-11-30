{
    inputs.nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
    outputs = { self, nixpkgs }: let
        systems = [
            "x86_64-linux"
            "aarch64-linux"
            "x86_64-darwin"
            "aarch64-darwin"
        ];
        forAllSystems = f: nixpkgs.lib.genAttrs systems (system: f system);
    in {
        devShells = forAllSystems (system: let
            pkgs = nixpkgs.legacyPackages.${system};
        in {
            default = pkgs.mkShell {
                packages = with pkgs; [
                    clang-tools
                    cmake
                    ninja
                    sdl3
                    gdb
                    valgrind

                    (writeShellScriptBin "debug" ''
                        set -e
                        cmake -G Ninja -B build
                        cmake --build build
                        build/blockyblocks
                    '')
                    (writeShellScriptBin "release" ''
                        set -e
                        cmake -G Ninja -B build/release -DCMAKE_BUILD_TYPE=Release
                        cmake --build build/release
                        build/release/blockyblocks
                    '')
                    (writeShellScriptBin "san" ''
                        set -e
                        cmake -G Ninja -B build/san \
                            -DCMAKE_C_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer" \
                            -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined"
                        cmake --build build/san
                        build/san/blockyblocks
                    '')
                ];

                LD_LIBRARY_PATH = with pkgs; lib.makeLibraryPath [
                    libGL
                ];
            };
        });
    };
}
