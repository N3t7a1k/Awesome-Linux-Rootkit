# 03 — User-mode Rootkits

> **Goal:** Learn the *hooking* mindset in the safest possible setting — no kernel risk.

User-mode rootkits live in ring 3. They don't touch the kernel; instead they intercept calls
between a program and the shared libraries it uses (mainly libc). They're less powerful and
easier to detect than kernel rootkits, which makes them the perfect first hands-on technique.

## Topics to cover

- [ ] **The dynamic linker & `LD_PRELOAD`** — how `ld.so` resolves symbols at runtime, and how
      `LD_PRELOAD` forces your library to load *first* so your function shadows libc's.
- [ ] **Function hijacking** — write a wrapper with the same signature as a libc function,
      call the real one via `dlsym(RTLD_NEXT, "name")`, and filter its results.
- [ ] **Classic user-mode capabilities**:
  - Hiding files/directories by filtering `readdir`/`readdir64`.
  - Hiding processes by filtering what `readdir` returns for `/proc`.
  - Hiding network connections by filtering reads of `/proc/net/tcp`.
- [ ] **Persistence for user-mode rootkits** — `/etc/ld.so.preload` (system-wide preload) and
      why it's also a well-known detection point.
- [ ] **Limitations** — statically linked binaries, `setuid` programs ignoring `LD_PRELOAD`,
      and tools that read the kernel directly all bypass this approach. This motivates going
      into the kernel in the next chapters.
- [ ] **Detection angle** — `LD_PRELOAD` env vars, unexpected `/etc/ld.so.preload`, and
      `ldd`/`lsof` discrepancies. (Feeds chapter 09.)

## Example to build

See [`examples/user-mode/`](../../examples/user-mode/) — a minimal `readdir`-hooking preload
library that hides files whose names match a magic prefix. Build it, run `ls` with and without
the preload, and confirm the file disappears.

## Deliverable for this chapter

A working `LD_PRELOAD` library that hides a file from `ls`, plus notes on at least two ways a
defender could notice it. Then compare: which of these limitations does a kernel rootkit remove?
