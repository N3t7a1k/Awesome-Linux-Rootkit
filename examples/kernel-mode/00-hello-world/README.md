# 00 — Hello World LKM

The smallest useful Loadable Kernel Module. It prints a message on load and unload — nothing
more. Its only job is to confirm your lab toolchain (chapter 04) works end to end.

> **Lab only.** Run this inside the disposable VM from
> [`docs/02-lab-setup/`](../../../docs/02-lab-setup/), with a snapshot to roll back to.

## Prerequisites

- `build-essential` (gcc, make)
- `linux-headers-$(uname -r)` matching your running kernel

## Build & run

```sh
make                      # produces hello.ko
sudo insmod hello.ko      # or: sudo insmod hello.ko name=Claude
sudo dmesg | tail         # -> "hello: loaded, greetings world"
sudo rmmod hello          # -> "hello: unloaded, goodbye world" in dmesg
make clean
```

## What to take away

- `module_init` / `module_exit` are the load/unload entry points.
- `module_param` lets a module be configured at load time (rootkits use this heavily).
- Whatever a module changes in `init`, it **must** undo in `exit` — for a real rootkit,
  forgetting to restore a hook on unload will panic the kernel.

Once this loop is second nature, move on to the hooking techniques in
[`docs/05-kernel-mode-techniques/`](../../../docs/05-kernel-mode-techniques/).
