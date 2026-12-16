# Notas
Aplicativo Qt 6 para CachyOS, derivado do OmaText 0190706 (MIT). Preserve LICENSE e tests/support/vendor/OMARCHY-LICENSE. OmaColors evita colisão no Qt 6.12. A paleta dinâmica vem de ~/.config/luciole/colors.toml.

Execute ./empacotar.sh como usuário comum para compilar e testar em diretório temporário. Gere o instalador com ./gerar-instalador.sh seguido do caminho do pacote. Valide com ./Instalar-Notas.run --verificar. Incremente pkgrel no PKGBUILD ao alterar o pacote. O sistema usa /usr/bin/notas e ../lib/notas/file_io.py. O editor carrega a interface do executável.
