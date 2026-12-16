pkgname=notas
pkgver=1.0.0
pkgrel=2
pkgdesc='Editor de texto minimalista em Qt 6 com tema dinâmico do Noctalia'
arch=(x86_64)
license=(MIT)
depends=(glibc gcc-libs qt6-base qt6-declarative qt6-svg python)
optdepends=('noctalia: paleta dinâmica pelo modelo Luciole' 'ttf-jetbrains-mono-nerd: símbolos da interface')
checkdepends=(desktop-file-utils)
options=(!debug)
source=("notas-$pkgver.tar.gz")
sha256sums=('SKIP')

build() {
    cd "$srcdir/notas"
    mkdir -p build/test
    cd build
    qmake6 ../desktop/notas.pro "QMAKE_CXXFLAGS_RELEASE+=-march=x86-64 -mtune=generic"
    make -j4
}
check() {
    cd "$srcdir/notas"
    desktop-file-validate desktop/notas.desktop
    python3 -m unittest discover -s tests
    install -Dm644 scripts/file_io.py build/lib/notas/file_io.py
    cd build/test
    qmake6 ../../desktop/check.pro
    make -j4
    QT_QPA_PLATFORM=offscreen QT_QUICK_BACKEND=software ./check-noctalia
}
package() {
    cd "$srcdir/notas"
    install -Dm755 build/notas "$pkgdir/usr/bin/notas"
    install -Dm644 scripts/file_io.py "$pkgdir/usr/lib/notas/file_io.py"
    install -Dm644 desktop/notas.desktop "$pkgdir/usr/share/applications/notas.desktop"
    install -Dm644 desktop/notas.svg "$pkgdir/usr/share/icons/hicolor/scalable/apps/notas.svg"
    install -Dm644 LICENSE "$pkgdir/usr/share/licenses/notas/LICENSE"
    install -Dm644 tests/support/vendor/OMARCHY-LICENSE "$pkgdir/usr/share/licenses/notas/OMARCHY-LICENSE"
}
