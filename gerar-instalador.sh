#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
pkg=${1:?Informe o pacote do Notas}
[[ $(pacman -Qp "$pkg" | cut -d' ' -f1) == notas ]]
out=Instalar-Notas.run
cat > "$out" <<'HEADER'
#!/usr/bin/env bash
set -euo pipefail
if [[ $(uname -m) != x86_64 ]] || ! command -v pacman >/dev/null; then
    echo 'Este instalador requer CachyOS ou Arch Linux x86_64 com pacman.' >&2
    exit 1
fi
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
pkg="$tmp/notas.pkg.tar.zst"
sed '1,/^__PACOTE__$/d' "$0" | base64 -d > "$pkg"
HEADER
printf 'echo "%s  $pkg" | sha256sum -c -\n' "$(sha256sum "$pkg" | cut -d' ' -f1)" >> "$out"
cat >> "$out" <<'HEADER'
if [[ ${1:-} == --verificar ]]; then pacman -Qip "$pkg"; exit 0; fi
files=(bin/notas lib/notas/file_io.py share/applications/notas.desktop share/icons/hicolor/scalable/apps/notas.svg share/licenses/notas/LICENSE share/licenses/notas/OMARCHY-LICENSE)
prefix="$HOME/.local"
if [[ ${1:-} == --usuario ]]; then
    [[ $EUID != 0 ]] || exit 1
    pacman -T qt6-base qt6-declarative qt6-svg python
    bsdtar -xf "$pkg" -C "$tmp" usr
    for f in "${files[@]}"; do
        if [[ -L "$prefix/$f" ]] || { [[ -e "$prefix/$f" ]] && ! cmp -s "$prefix/$f" "$tmp/usr/$f"; }; then
            echo "Arquivo existente diferente: $prefix/$f" >&2
            exit 1
        fi
    done
    for f in "${files[@]}"; do
        mode=644
        if [[ $f == bin/notas ]]; then mode=755; fi
        install -Dm"$mode" "$tmp/usr/$f" "$prefix/$f"
    done
    update-desktop-database "$prefix/share/applications"
    "$prefix/bin/notas" --version
    exit 0
fi
if [[ $# != 0 ]]; then echo 'Use --verificar, --usuario ou nenhum argumento.'; exit 2; fi
if [[ $EUID == 0 ]]; then
    pacman -U --needed "$pkg"
else
    sudo pacman -U --needed "$pkg"
fi
pacman -Q notas
if [[ $EUID != 0 && -x /usr/bin/notas ]]; then
    for f in "${files[@]}"; do
        if [[ -f "$prefix/$f" && ! -L "$prefix/$f" ]] && cmp -s "$prefix/$f" "/usr/$f"; then
            unlink "$prefix/$f"
        fi
    done
    if [[ -d "$prefix/share/applications" ]]; then update-desktop-database "$prefix/share/applications"; fi
fi
echo 'Abra o Notas pelo menu de aplicativos ou execute notas.'
exit 0
__PACOTE__
HEADER
base64 "$pkg" >> "$out"
chmod 755 "$out"
