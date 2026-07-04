# 00 — Introduction

> **Goal:** Build accurate vocabulary and a threat model before touching any code.

Start here. This chapter is pure concepts — no kernel code yet. The point is to know *what*
a rootkit is, *what kinds* exist, and *why* you would study them.

## Topics to cover

- [ ] **What is a rootkit?** — the name ("root" + "kit"), the core idea of *maintaining
      privileged access while hiding its own presence*. Distinguish a rootkit from malware in
      general, from a backdoor, and from a bootkit.
- [ ] **The rootkit lifecycle** — initial access (out of scope here) → installation →
      persistence → hiding → command & control. Rootkits primarily own the *hiding* and
      *persistence* stages.
- [ ] **Taxonomy** — where the rootkit runs determines everything:
  - **User-mode** (ring 3): hijacks libraries/binaries (e.g. `LD_PRELOAD`). Easier, less
    powerful, easier to detect.
  - **Kernel-mode** (ring 0): loadable kernel modules or direct kernel patching. Powerful,
    dangerous, harder to detect.
  - **Below the OS**: bootkits, firmware/UEFI, hypervisor, SMM — mentioned for completeness,
    out of scope for this project.
- [ ] **What rootkits actually do (capabilities)** — a preview of chapter 06: hide files,
      processes, network connections, and themselves; escalate privileges; log keystrokes;
      maintain persistence.
- [ ] **Threat model & why study this** — for detection engineering, incident response, and
      system hardening. Frame every technique with "how would a defender see this?"
- [ ] **A short history** — a few landmark rootkits and how detection co-evolved (optional but
      motivating).

## Key terms to nail down

`ring 0` / `ring 3` · `kernel space` / `user space` · `syscall` · `LKM` · `hooking` ·
`persistence` · `stealth` · `IOC (indicator of compromise)`

## Deliverable for this chapter

A one-page summary in your own words of: (1) the user-mode vs kernel-mode distinction, and
(2) the five capability categories. If you can explain these to someone else, move on to
chapter 01.
