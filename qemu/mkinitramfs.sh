#!/bin/sh
# Build a minimal initramfs with the driver module and a shell for QEMU testing.
set -eu

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
QEMU_DIR="$ROOT/qemu"
STAGING="$QEMU_DIR/initramfs-root"
OUTPUT="$QEMU_DIR/initramfs.cpio.gz"
MODULE="$ROOT/e1000_my.ko"
INIT_BIN="$QEMU_DIR/minimal-init"
LOADMOD="$QEMU_DIR/loadmod"
BUSYBOX="${BUSYBOX:-/usr/lib/initcpio/busybox}"

if [ ! -f "$MODULE" ]; then
	echo "error: $MODULE not found; run 'make' first" >&2
	exit 1
fi

if [ ! -x "$INIT_BIN" ]; then
	echo "error: $INIT_BIN not found; run 'make minimal-init' first" >&2
	exit 1
fi

if [ ! -x "$LOADMOD" ]; then
	echo "error: $LOADMOD not found; run 'make loadmod' first" >&2
	exit 1
fi

if [ ! -x "$BUSYBOX" ]; then
	echo "error: busybox not found at $BUSYBOX" >&2
	echo "Install mkinitcpio-busybox (Arch) or set BUSYBOX=..." >&2
	exit 1
fi

rm -rf "$STAGING"
mkdir -p "$STAGING"/{bin,lib,lib64,proc,sys,dev}

cp "$BUSYBOX" "$STAGING/bin/busybox"
cp "$INIT_BIN" "$STAGING/init"
cp "$LOADMOD" "$STAGING/loadmod"
cp "$MODULE" "$STAGING/e1000_my.ko"
chmod +x "$STAGING/init" "$STAGING/loadmod"

# mkinitcpio busybox is dynamically linked (Arch glibc looks in /usr/lib and /lib).
mkdir -p "$STAGING/lib64" "$STAGING/lib" "$STAGING/usr/lib"
cp -L /usr/lib64/ld-linux-x86-64.so.2 "$STAGING/lib64/"
for lib in libc.so.6 libcrypt.so.2; do
	cp -L "/usr/lib/$lib" "$STAGING/lib/$lib"
	cp -L "/usr/lib/$lib" "$STAGING/usr/lib/$lib"
done

(
	cd "$STAGING"
	find . -print0 | sort -z | cpio --null -ov --format=newc
) | gzip -9 > "$OUTPUT"

echo "Wrote $OUTPUT"
