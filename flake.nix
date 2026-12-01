{
  description = "Competitive Programming Shell";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { nixpkgs, ... }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
    in
    {
      devShells = nixpkgs.lib.genAttrs systems (system:
        let
          pkgs = import nixpkgs { inherit system; };
          debugPython = pkgs.python3.withPackages (ps: [ ps.debugpy ]);

          bindists = {
            x86_64-linux = {
              ghcPlatform = "x86_64-ubuntu24_04-linux";
              ghcHash = "sha256-Uw8IYdHXtFR2wVip5oqomYdoeq+ZOd96FZlcRXJuI0Q=";
              hdbHash = "sha256-1hGW9ZDiDrFV9cooj1ycLr8rSoJnXFdLWSmbWZ8h0kM=";
            };
            aarch64-linux = {
              ghcPlatform = "aarch64-deb10-linux";
              ghcHash = "sha256-Umw1LM7dv2xYDhet5+eC47IbQYLTKLLUVMnxPKfAiZI=";
              hdbHash = "sha256-3VkwCYizavJtBnczcGYrsAHHJbKwLoGPujoKUCk3E0Q=";
            };
          }.${system};
          runtimeLibs = with pkgs; [ gmp libffi ncurses6 numactl zlib ];
          debugGhc = pkgs.stdenv.mkDerivation (finalAttrs: {
            pname = "ghc-hdb-bin";
            version = "9.14.1";
            src = pkgs.fetchurl {
              url = "https://downloads.haskell.org/~ghc/${finalAttrs.version}/ghc-${finalAttrs.version}-${bindists.ghcPlatform}.tar.xz";
              hash = bindists.ghcHash;
            };
            nativeBuildInputs = with pkgs; [ autoPatchelfHook patchelf perl ];
            buildInputs = runtimeLibs;
            env.LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath runtimeLibs;
            preConfigure = ''
              for exe in bin/*; do
                if [ ! -L "$exe" ] && patchelf --print-interpreter "$exe" >/dev/null 2>&1; then
                  patchelf --set-interpreter ${pkgs.stdenv.cc.bintools.dynamicLinker} "$exe"
                fi
              done
            '';
            configurePlatforms = [ ];
            dontUpdateAutotoolsGnuConfigScripts = true;
            postConfigure = "patchShebangs mk";
            dontBuild = true;
            dontStrip = true;
            postInstall = ''
              find "$out/lib" -name 'ghc-internal-*.conf' -exec \
                sed -i '/^\(dynamic-\)\?library-dirs\(-static\)\?:/a\    ${pkgs.lib.getLib pkgs.gmp}/lib' {} +
              "$out/bin/ghc-pkg" recache --global
            '';
            preFixup = ''addAutoPatchelfSearchPath "$out/lib"'';
          });
          hdb = pkgs.stdenv.mkDerivation (finalAttrs: {
            pname = "hdb-bin";
            version = "0.15.0.0";
            src = pkgs.fetchurl {
              url = "https://github.com/well-typed/haskell-debugger/releases/download/v${finalAttrs.version}/hdb-${finalAttrs.version}-ghcup-${system}-ubuntu2404.tar.gz";
              hash = bindists.hdbHash;
            };
            nativeBuildInputs = with pkgs; [ autoPatchelfHook makeWrapper ];
            buildInputs = runtimeLibs;
            dontConfigure = true;
            dontBuild = true;
            dontStrip = true;
            installPhase = ''
              runHook preInstall
              mkdir -p "$out/bin" "$out/libexec"
              cp -r hdb bin lib "$out/libexec/"
              makeWrapper "$out/libexec/hdb" "$out/bin/hdb" \
                --set GHC_BIN "${debugGhc}/bin/ghc" --unset GHC_LIBDIR
              runHook postInstall
            '';
            preFixup = ''
              addAutoPatchelfSearchPath "$out/libexec/lib"
              addAutoPatchelfSearchPath "${debugGhc}/lib"
            '';
            doInstallCheck = true;
            installCheckPhase = ''"$out/bin/hdb" --version'';
          });
        in
        {
          default = pkgs.mkShell {
            packages = with pkgs; [
              gcc
              ghc
              haskell-language-server
              hdb
              jdk
              pypy3
              util-linux
              clang-tools
              vscode-extensions.vadimcn.vscode-lldb
              debugPython
              ty
              uv
              jdt-language-server
              vscode-extensions.vscjava.vscode-java-debug
              tree-sitter
              curl
              gnutar
              gzip
            ];

            CODELLDB = "${pkgs.vscode-extensions.vadimcn.vscode-lldb}/share/vscode/extensions/vadimcn.vscode-lldb/adapter/codelldb";
            DEBUGPY_PYTHON = "${debugPython}/bin/python3";
            JAVA21_HOME = "${pkgs.jdk21.home}";

            shellHook = ''
              for java_debug_jar in ${pkgs.vscode-extensions.vscjava.vscode-java-debug}/share/vscode/extensions/vscjava.vscode-java-debug/server/com.microsoft.java.debug.plugin-*.jar; do
                export JAVA_DEBUG_JAR="$java_debug_jar"
              done
              unset java_debug_jar

              BCPT=$(git rev-parse --show-toplevel 2>/dev/null) || BCPT=
              export BCPT

              if [ -n "''${BASH_VERSION:-}" ] && [[ $- == *i* ]]; then
                bcpt_prompt_path() {
                  local path='\w'
                  if [[ -n $BCPT && $PWD == "$BCPT" ]]; then
                    printf '~'
                  elif [[ -n $BCPT && $PWD == "$BCPT/"* ]]; then
                    printf '~/%s' "''${PWD#"$BCPT/"}"
                  else
                    printf '%s' "''${path@P}"
                  fi
                }
                PS1='\[\e[01;32m\]\u@\h\[\e[00m\]:\[\e[01;34m\]$(bcpt_prompt_path)\[\e[00m\]\$ '
              fi

              if [ -n "''${BASH_VERSION:-}" ] && type complete >/dev/null 2>&1; then
                source ${pkgs.bash-completion}/share/bash-completion/bash_completion
                export FZF_CTRL_R_COMMAND= FZF_CTRL_T_COMMAND= FZF_ALT_C_COMMAND=
                if [[ $- == *i* ]]; then
                  bind '"\C-r": reverse-search-history'
                  bind '"\C-t": transpose-chars'
                  bind '"\ec": capitalize-word'
                fi
              fi

              alias nvim='NVIM_APPNAME=cimp nvim'
              alias myg++='g++ -L${pkgs.glibc.static}/lib -x c++ -std=gnu++23 -Wall -O2 -static -pipe -g -o main'
              alias judgeg++='g++ -L${pkgs.glibc.static}/lib -x c++ -std=gnu++23 -Wall -O2 -static -pipe -DONLINE_JUDGE -DDOMJUDGE -o main'
              mygcc() {
                gcc -L${pkgs.glibc.static}/lib -x c -std=gnu23 -Wall -O2 -static -pipe -g -o main "$@" -lm
              }
              judgegcc() {
                gcc -L${pkgs.glibc.static}/lib -x c -std=gnu23 -Wall -O2 -static -pipe -DONLINE_JUDGE -DDOMJUDGE -o main "$@" -lm
              }
              alias myghc='ghc -O2 -Wall -o Main'
              alias judgeghc='ghc -O2 -Wall -cpp -DONLINE_JUDGE -DDOMJUDGE -o Main'
              alias myjavac='javac -encoding UTF-8 -sourcepath . -d .'
              alias judgejavac='javac -encoding UTF-8 -sourcepath . -d .'
              alias myjava='taskset -c 3 java -Dfile.encoding=UTF-8 -XX:+UseSerialGC -Xss64m -Xms1920m -Xmx1920m'
              alias judgejava='taskset -c 3 java -Dfile.encoding=UTF-8 -DONLINE_JUDGE -DDOMJUDGE -XX:+UseSerialGC -Xss64m -Xms1920m -Xmx1920m'
              alias mypython3compile='pypy3 -m py_compile'
              alias judgepython3compile='pypy3 -m py_compile'
              alias mypython3='pypy3'
              alias judgepython3='env ONLINE_JUDGE=1 DOMJUDGE=1 pypy3'
              alias mypypy3compile='pypy3 -m py_compile'
              alias judgepypy3compile='pypy3 -m py_compile'
              alias mypypy3='pypy3'
              alias judgepypy3='env ONLINE_JUDGE=1 DOMJUDGE=1 pypy3'
              alias printfile='submit --print'
            '';
          };
        });
    };
}
