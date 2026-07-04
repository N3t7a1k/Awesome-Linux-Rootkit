# Out-of-tree kernel module build.
#
# `obj-m` tells kbuild to build hello.c into the loadable module hello.ko.
# We invoke the kernel build system (kbuild) against the headers of the
# currently running kernel, so you MUST have linux-headers-$(uname -r) installed
# (see docs/02-lab-setup/).

obj-m += hello.o

# Path to the build tree of the running kernel.
KDIR ?= /lib/modules/$(shell uname -r)/build

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

.PHONY: all clean
