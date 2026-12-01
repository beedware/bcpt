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
        in
        {
          default = pkgs.mkShell {
            packages = with pkgs; [
              gcc
              ghc
              haskell-language-server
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

            shellHook = ''
              for java_debug_jar in ${pkgs.vscode-extensions.vscjava.vscode-java-debug}/share/vscode/extensions/vscjava.vscode-java-debug/server/com.microsoft.java.debug.plugin-*.jar; do
                export JAVA_DEBUG_JAR="$java_debug_jar"
              done
              unset java_debug_jar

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
