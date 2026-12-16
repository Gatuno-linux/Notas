<img src="desktop/notas.svg" alt="" width="76">

# Notas

[![CI no Arch Linux](https://github.com/Gatuno-linux/Notas/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Gatuno-linux/Notas/actions/workflows/ci.yml)

Editor de texto em português para **CachyOS e Arch Linux x86_64**, feito com Qt 6 e Python 3. Abra um arquivo para editar ou escolha uma pasta para navegar entre documentos pela barra lateral.

[Baixar a versão mais recente](https://github.com/Gatuno-linux/Notas/releases/latest) · [Compilar e testar](#compilar-e-testar) · [Relatar um problema](https://github.com/Gatuno-linux/Notas/issues)

![Notas no tema escuro com a pasta Caderno aberta na barra lateral e o documento Bonito.txt em edição](docs/editor-escuro.png)

| Tema claro sem a barra lateral (Ctrl+B) | Configurações de fonte (Ctrl+,) |
| --- | --- |
| [![Editor no tema claro](docs/editor-claro.png)](docs/editor-claro.png) | [![Escolha da fonte e do tamanho do texto](docs/configuracoes.png)](docs/configuracoes.png) |

## Instalação

Na [release v1.0.0-2](https://github.com/Gatuno-linux/Notas/releases/tag/v1.0.0-2), baixe o instalador, o pacote e o arquivo `SHA256SUMS` para a mesma pasta. Abra um terminal nessa pasta e execute os comandos abaixo. O primeiro confere os dois arquivos. O segundo instala o Notas pelo pacman.

```bash
sha256sum -c SHA256SUMS
bash Instalar-Notas.run
```

O pacote é local e não assinado. O pacman pode precisar de internet para instalar dependências. Se preferir instalar diretamente pelo pacman, use `sudo pacman -U ./notas-1.0.0-2-x86_64.pkg.tar.zst`.

<details>
<summary>Instalar apenas para seu usuário</summary>

Com `qt6-base`, `qt6-declarative`, `qt6-svg`, `python` e `desktop-file-utils` instalados, execute `bash Instalar-Notas.run --usuario`. A instalação usa `~/.local`. Inclua `~/.local/bin` no PATH da sessão.

Para migrar para o pacote do sistema, execute o instalador sem argumentos como usuário comum. Ele remove as cópias locais idênticas aos arquivos instalados pelo pacman. A instalação direta com `pacman -U` não faz essa limpeza.
</details>

## Uso

Abra **Notas** pelo menu de aplicativos ou pelo terminal.

```bash
notas
notas documento.txt
notas ~/Documents
```

O editor abre arquivos UTF-8 de até 2 MiB e preserva a marca BOM e as quebras de linha CRLF ao salvar. Ao fechar um documento modificado, você pode salvar, descartar ou cancelar.

| Ação | Atalho |
| --- | --- |
| Criar documento | Ctrl+N |
| Abrir arquivo | Ctrl+O |
| Abrir pasta | Ctrl+Shift+O |
| Exibir ou ocultar a barra lateral | Ctrl+B |
| Salvar | Ctrl+S |
| Salvar como | Ctrl+Shift+S |
| Ajustar a fonte | Ctrl+, |
| Sair | Ctrl+Q |

As preferências ficam em `~/.config/notas/editor.ini`. Para acompanhar as cores do Noctalia, ative o modelo Luciole que gera `~/.config/luciole/colors.toml`. O tema dinâmico é opcional. Para exibir os símbolos da interface, instale `ttf-jetbrains-mono-nerd`.

## Compilar e testar

Instale as ferramentas e dependências e execute a compilação como usuário comum.

```bash
sudo pacman -S --needed git base-devel qt6-base qt6-declarative qt6-svg python desktop-file-utils
git clone https://github.com/Gatuno-linux/Notas.git
cd Notas
./empacotar.sh
./gerar-instalador.sh notas-1.0.0-2-x86_64.pkg.tar.zst
./Instalar-Notas.run --verificar
```

O script de empacotamento prepara o código em uma pasta temporária, calcula o SHA-256 do arquivo de fontes e executa o makepkg. Os testes Python verificam as operações com arquivos. O QtTest verifica a troca de tema, a edição e o fechamento da janela com e sem alterações pendentes.

O [GitHub Actions](https://github.com/Gatuno-linux/Notas/actions/workflows/ci.yml) executa essas verificações em um contêiner Arch Linux a cada envio para `main` e em pull requests. Também verifica os scripts com ShellCheck e compara o pacote incorporado ao instalador com o gerado pelo makepkg.

## Remoção

Para remover a instalação feita pelo pacman, execute `sudo pacman -R notas`. Os documentos e as preferências do usuário permanecem no disco.

## Créditos e licença

O Notas deriva do [OmaText de komagata](https://github.com/komagata/OmaText/tree/0190706) e usa componentes de interface do Omarchy, de David Heinemeier Hansson. Funciona sem o Omarchy.

[Licença MIT](LICENSE) · [Licença dos componentes do Omarchy](tests/support/vendor/OMARCHY-LICENSE)
