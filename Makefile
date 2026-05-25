obj-m += e1000_my.o

KERNEL_RELEASE ?= $(shell uname -r)
KERNELDIR ?= /lib/modules/$(KERNEL_RELEASE)/build
KERNELDIR_FALLBACK ?= /lib/modules/$(shell ls -1 /lib/modules 2>/dev/null | sort -V | tail -1)/build

ifeq ("$(wildcard $(KERNELDIR))","")
KERNELDIR := $(KERNELDIR_FALLBACK)
endif

ifeq ("$(wildcard $(KERNELDIR))","")
$(error Kernel build dir not found. Install kernel headers or set KERNELDIR=/path/to/kernel/build)
endif

PWD := $(shell pwd)

# QEMU: boot host kernel with emulated Intel 82540EM (QEMU e1000) and load e1000_my.ko
KERNEL_IMAGE ?= /boot/vmlinuz-linux
INITRD := qemu/initramfs.cpio.gz
MINIMAL_INIT := qemu/minimal-init
LOADMOD := qemu/loadmod
BUSYBOX ?= /usr/lib/initcpio/busybox

QEMU := qemu-system-x86_64
QEMU_MEMORY ?= 512M
QEMU_APPEND := console=ttyS0 rdinit=/init modprobe.blacklist=e1000 loglevel=7

# User-mode networking (guest 10.0.2.15, host gateway 10.0.2.2)
QEMU_NETDEV := -netdev user,id=net0 -device e1000,netdev=net0

QEMU_OPTS := \
	-m $(QEMU_MEMORY) \
	-kernel $(KERNEL_IMAGE) \
	-initrd $(INITRD) \
	-append "$(QEMU_APPEND)" \
	$(QEMU_NETDEV) \
	-nographic \
	-no-reboot \
	-serial mon:stdio

ifneq (,$(wildcard /dev/kvm))
QEMU_OPTS += -enable-kvm -cpu host
else
QEMU_OPTS += -cpu qemu64
endif

all:
	$(MAKE) -C $(KERNELDIR) M=$(PWD) modules

minimal-init: $(MINIMAL_INIT)

$(MINIMAL_INIT): qemu/minimal-init.c
	gcc -static -O2 -Wall -Wextra -o $@ $<

loadmod: $(LOADMOD)

$(LOADMOD): qemu/loadmod.c
	gcc -static -O2 -Wall -Wextra -o $@ $<

initramfs: all minimal-init loadmod
	BUSYBOX=$(BUSYBOX) sh qemu/mkinitramfs.sh

qemu: initramfs
	$(QEMU) $(QEMU_OPTS)

clean:
	$(MAKE) -C $(KERNELDIR) M=$(PWD) clean
	rm -f $(MINIMAL_INIT) qemu/loadmod $(INITRD)
	rm -rf qemu/initramfs-root

.PHONY: all clean minimal-init loadmod initramfs qemu
