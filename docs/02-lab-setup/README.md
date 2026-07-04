# 02 — Lab Setup

> **Goal:** A safe, disposable environment to build and load kernel code without risk.

**Do not skip this.** Kernel-mode code can panic or corrupt a system. Everything in later
chapters assumes you are working inside a throwaway VM with snapshots.

## Topics to cover

- [ ] **Choose a VM platform** — VirtualBox, VMware, QEMU/KVM, or a cloud VM you can rebuild.
      Take a **snapshot** of a clean state you can roll back to after every crash.
- [ ] **Pick a target distro & kernel** — a common choice for learning is a recent Ubuntu or
      Debian LTS. **Write down the exact kernel version** (`uname -r`); rootkit code is highly
      kernel-version-sensitive.
- [ ] **Install the build toolchain**:
  - `build-essential` (gcc, make), `linux-headers-$(uname -r)`
  - Verify you can build an out-of-tree module (see the hello-world example in chapter 04).
- [ ] **Kernel config for learning** — consider a kernel/build with:
  - Debug symbols and `CONFIG_KALLSYMS` so you can resolve addresses.
  - Awareness of `CONFIG_KALLSYMS_ALL` and whether `kallsyms_lookup_name` is exported (varies
    by version — a recurring gotcha).
- [ ] **Debugging & observation tools**:
  - `dmesg` / `journalctl -k` for `printk` output.
  - `lsmod`, `modinfo`, `cat /proc/modules`.
  - Optional: `gdb` + QEMU for live kernel debugging, `crash`, `ftrace`/`trace-cmd`.
- [ ] **A tidy workflow** — build → snapshot → `insmod` → observe in `dmesg` → `rmmod` →
      roll back if the module misbehaves. Never test on a machine you care about.

## Safety checklist (repeat every session)

- [ ] I am inside a disposable VM, not a host or production system.
- [ ] I have a clean snapshot to roll back to.
- [ ] I recorded the exact `uname -r` this code was built against.
- [ ] I know how to `rmmod` the module (and what to do if `rmmod` hangs).

## Deliverable for this chapter

A VM where you can compile the chapter 04 hello-world module, `insmod` it, see its `printk` in
`dmesg`, and `rmmod` it cleanly — then roll back to a snapshot. Once that loop works, you're
ready for real techniques.
