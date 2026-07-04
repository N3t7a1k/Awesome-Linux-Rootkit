# 01 — Background & Prerequisites

> **Goal:** Understand the kernel surfaces that rootkits abuse, so later chapters make sense.

This is the most important foundational chapter. Rootkit techniques are just *applications* of
these fundamentals. If chapter 05 ever feels like magic, the gap is almost always here.

## Topics to cover

- [ ] **User space vs kernel space** — the privilege boundary, why it exists, and what crossing
      it costs. `ring 3` (applications) vs `ring 0` (the kernel).
- [ ] **System calls** — how a user process asks the kernel to do something. The path from a
      libc wrapper (e.g. `open()`) → `syscall` instruction → syscall dispatch → handler.
  - The **syscall table** (`sys_call_table`): an array of function pointers indexed by syscall
    number. This is *the* classic kernel-mode hooking target.
  - How to find syscall numbers (`unistd.h`, `ausyscall`, `/sys/kernel/...`).
- [ ] **Loadable Kernel Modules (LKMs)** — how the kernel is extended at runtime: `insmod`,
      `rmmod`, `lsmod`, `modprobe`. Module `init`/`exit`, the module list, and how a module
      becomes part of the kernel's address space.
- [ ] **Memory protection of kernel code** — why you can't just overwrite the syscall table:
  - The **`CR0` register** and the **write-protect (WP) bit**.
  - Why `sys_call_table` is often read-only, and the (fragile, version-dependent) trick of
    toggling WP. Contrast with cleaner approaches (ftrace, kprobes) covered in chapter 05.
- [ ] **How the kernel exposes state to user space** — because *hiding* means *filtering* these:
  - `/proc` (processes, `/proc/modules`, `/proc/net/*`)
  - `/sys`
  - the VFS layer and `readdir`/`getdents64` (how `ls` actually lists a directory)
- [ ] **Relevant kernel subsystems** — a map of what you'll hook later: VFS, the process table
      (`task_struct`, `for_each_process`), networking (`/proc/net/tcp`), tty/keyboard input.
- [ ] **Kernel symbols** — `kallsyms`, `/proc/kallsyms`, `kallsyms_lookup_name`, and why symbol
      resolution changed across kernel versions (important gotcha for modern kernels).

## Key terms to nail down

`sys_call_table` · `getdents64` · `task_struct` · `VFS` · `CR0` / `WP bit` · `kallsyms` ·
`printk` / `dmesg` · `insmod` / `rmmod`

## Deliverable for this chapter

Be able to trace, end to end, what happens when you type `ls` in a shell — from the libc call
down to the kernel reading directory entries and back. Every file-hiding rootkit intercepts a
step in that path; you should be able to point to exactly which one.
