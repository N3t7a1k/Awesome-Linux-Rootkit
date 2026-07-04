# 07 — Case Studies

> **Goal:** See the techniques from chapters 05–06 applied in real, open-source rootkits.

Reading real code is the fastest way to consolidate everything. These are well-known,
**open-source, educational** rootkits commonly used for learning and detection research. Analyze
them *statically* (read the code) and *dynamically* (load in your lab VM, observe, then detect).

Use [`template.md`](template.md) for each write-up so your analyses stay consistent and
comparable.

## Suggested rootkits to analyze (roughly increasing complexity)

- [ ] **Diamorphine** — a compact, widely-referenced LKM rootkit. Great first read: process/
      file/module hiding and privilege escalation in a small codebase.
- [ ] **Reptile** — a more full-featured LKM rootkit with userland components; shows persistence
      and a control channel.
- [ ] *(Add others as you go — pick ones with source you can read and a kernel version you can
      build in your lab.)*

## How to analyze (map to what you've learned)

For each rootkit, answer:

1. **Hooking mechanism** — syscall table, ftrace, kprobes, or VFS? (chapter 05)
2. **Capabilities** — which of the chapter 06 capabilities does it implement, and how?
3. **Symbol resolution** — how does it find `sys_call_table` / unexported symbols?
4. **Trigger / control** — how is it activated and controlled (magic signal, file, packet)?
5. **Persistence** — how does it survive reboot?
6. **Evasion** — which active stealth/anti-forensics measures (chapter 08) does it use?
7. **Detection** — what artifacts does it leave that a defender could find? (chapter 09)

## Deliverable for this chapter

At least one completed `template.md` write-up (Diamorphine is the recommended first target),
cross-referenced to the specific chapter 05/06 sections whose techniques it uses.
