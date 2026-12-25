# Maintainer: Kartofi <anatoli7707@gmail.com>

pkgname=roxy
pkgver=0.1.0.r2.gc29d2ed
pkgrel=1
pkgdesc="Simple command-line calculator"
arch=('x86_64')
url="https://github.com/Kartofi/roxy"
license=('MIT')
depends=('gcc-libs')
makedepends=('cmake')
source=("git+https://github.com/Kartofi/roxy.git")
sha256sums=('SKIP')

pkgver() {
    cd "$srcdir/$pkgname"
    printf '0.1.0.r%s.g%s' \
        "$(git rev-list --count HEAD)" \
        "$(git rev-parse --short=7 HEAD)"
}

build() {
    cd "$srcdir/$pkgname"
    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build
}

package() {
    cd "$srcdir/$pkgname"
    install -Dm755 build/Roxy "$pkgdir/usr/bin/roxy"
    install -Dm644 LICENSE "$pkgdir/usr/share/licenses/$pkgname/LICENSE"
}
