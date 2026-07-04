# 04 — Kernel Module Basics

> **Goal:** Get comfortable writing, building, loading, and debugging LKMs — before hooking.

This chapter is about the *mechanics* of kernel modules with **no offensive behavior yet**. The
goal is confidence: you should be able to load and unload your own code in ring 0 and observe it,
so that when you add hooks in chapter 05 you can focus on the technique, not the toolchain.

## Topics to cover

- [ ] **Anatomy of an LKM** — `module_init()`, `module_exit()`, `MODULE_LICENSE`, and the
      minimal `Makefile` for out-of-tree builds (`obj-m`, `make -C /lib/modules/.../build`).
- [ ] **Logging** — `printk` / `pr_info` and reading it via `dmesg` / `journalctl -k`.
- [ ] **Module lifecycle** — `insmod`, `rmmod`, `lsmod`, `modinfo`; return codes from init;
      what happens if init fails; refcounts and why `rmmod` can be refused.
- [ ] **Passing parameters** — `module_param` to configure behavior at load time.
- [ ] **Kernel API basics you'll reuse** — allocation (`kmalloc`/`kfree`), copying to/from user
      space (`copy_from_user`/`copy_to_user`), and lists/iteration helpers.
- [ ] **Resolving kernel symbols** — the modern problem: `kallsyms_lookup_name` is no longer
      exported on recent kernels. Survey the common workarounds (kprobes-based lookup, etc.).
      This matters for *every* technique in chapter 05.
- [ ] **Failure & recovery** — what a kernel oops/panic looks like, why you snapshot, and how to
      recover a VM whose module won't unload.

## Example to build

See [`examples/kernel-mode/`](../../examples/kernel-mode/) — start with the hello-world module:
`insmod` it, watch `dmesg` for the init message, `rmmod` it, watch the exit message.

## Deliverable for this chapter

You can build, load, observe (`dmesg`), and unload a parameterized hello-world module without
looking anything up, and you know what to do when a module refuses to unload. Now you're ready
to hook.
