# 06 — Rootkit Capabilities

> **Goal:** Apply the chapter 05 mechanisms to concrete goals, one capability at a time.

Each capability below is a small, focused project: pick a mechanism from chapter 05, apply it to
the right kernel function, and observe the effect. Do them in roughly this order — hiding a file
is the simplest and teaches the pattern the others reuse.

## Capabilities to implement & document

- [ ] **Hide files / directories** — filter directory listing (`getdents64` / iteration op) so
      entries matching a magic marker vanish from `ls`, `find`, etc. *(start here)*
- [ ] **Hide processes** — the same filtering applied to `/proc`, so a PID disappears from
      `ps`, `top`, and `/proc`.
- [ ] **Hide the rootkit module itself** — remove the module from the module list and from
      `/proc/modules` and sysfs, so `lsmod` doesn't show it. Note the tradeoff: a hidden module
      often can't be `rmmod`'d normally.
- [ ] **Hide network connections / ports** — filter `/proc/net/tcp`(6) so a listening backdoor
      port doesn't appear in `netstat`/`ss`.
- [ ] **Privilege escalation** — a trigger (magic signal, magic file, magic syscall arg) that
      grants the caller root via `commit_creds(prepare_kernel_cred(NULL))`.
- [ ] **Keylogging** — capture keystrokes (e.g. via a keyboard notifier). Understand the privacy
      implications; keep it lab-only.
- [ ] **Persistence** — survive reboots: module autoload, init/systemd hooks, `ld.so.preload`
      (user-mode). Compare stealth vs. detectability of each.
- [ ] **Giving/receiving commands** — how a hidden trigger (signal number, magic packet, special
      file) is used to control the rootkit. Keep examples minimal and non-networked where
      possible.

## For each capability, record

1. **Which mechanism** (from chapter 05) and **which target function**.
2. A **minimal example** under `examples/kernel-mode/` (well-commented, lab-only).
3. **What you observed** before/after loading.
4. **Detection notes** — how a defender would catch this (feeds chapter 09).

## Deliverable for this chapter

At least the first four capabilities (hide file, hide process, hide module, hide port) working
as separate, minimal modules, each with detection notes. Together these are the "hello world" of
kernel rootkits.

These are the *basic* forms of hiding. [Chapter 08](../08-stealth-evasion-anti-forensics/)
picks up here with the active, deeper evasion measures rootkits use to defeat detectors — and
how each is caught.
