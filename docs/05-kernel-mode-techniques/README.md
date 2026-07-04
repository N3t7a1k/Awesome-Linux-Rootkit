# 05 — Kernel-mode Techniques

> **Goal:** Understand the mechanisms a kernel rootkit uses to intercept the kernel's behavior.

This is the heart of the project. Every capability in chapter 06 is built by applying one of the
*hooking mechanisms* below to a specific kernel function. Learn the mechanisms here as
techniques in isolation; apply them to concrete goals in the next chapter.

## Hooking mechanisms

- [ ] **Syscall table hooking (the classic)**
  - Locate `sys_call_table`, save the original pointer, and replace it with your handler.
  - Deal with write protection: the `CR0`/WP-bit toggle (fragile, version-dependent) vs. safer
    alternatives. Understand *why* this is the "textbook" method but increasingly impractical
    on modern, hardened kernels.
- [ ] **ftrace-based hooking (modern & recommended for learning)**
  - Use the kernel's function tracer to redirect a function at its entry.
  - Cleaner than syscall-table patching, survives many kernel-version differences, and is how
    several modern rootkits (and legitimate tools) hook.
- [ ] **kprobes / kretprobes**
  - Place probes on kernel functions to run your code before/after them. Also the common modern
    way to *resolve symbols* now that `kallsyms_lookup_name` isn't exported.
- [ ] **VFS / struct-ops hooking**
  - Swap function pointers in structures like `file_operations` (e.g. hook the directory
    iteration op) to intercept a whole class of operations without touching the syscall table.

## Cross-cutting concerns

- [ ] **Symbol resolution** — finding `sys_call_table` and other unexported symbols across
      kernel versions (kprobes trick, `/proc/kallsyms`, scanning). Ties back to chapter 04.
- [ ] **Write protection & memory permissions** — WP bit, `set_memory_rw`/`set_memory_ro`,
      and why patching read-only kernel memory is risky.
- [ ] **Concurrency & safety** — other CPUs may be executing the function you're patching;
      understand why naive hooking can crash and how real code mitigates it.
- [ ] **Cleanliness on unload** — always restore original pointers in `module_exit`, or `rmmod`
      will leave a dangling hook and crash the system.

## How mechanism maps to capability (preview of chapter 06)

| Capability | Typical hook target |
|------------|---------------------|
| Hide files | `getdents64` / directory iteration op |
| Hide processes | `getdents64` on `/proc`, or process-list iteration |
| Hide the module | unlink from the module list and kobject/sysfs |
| Hide network ports | `/proc/net/tcp` show routine |
| Privilege escalation | a hooked syscall that calls `commit_creds(prepare_kernel_cred(NULL))` |

## Deliverable for this chapter

Implement the **same trivial hook** (e.g. logging calls to one syscall) using **two different
mechanisms** (syscall-table vs ftrace). Being able to compare them — robustness, stealth,
kernel-version sensitivity — is the real learning outcome.
