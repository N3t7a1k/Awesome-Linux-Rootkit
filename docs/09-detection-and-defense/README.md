# 09 — Detection & Defense

> **Goal:** Close the loop — for every offensive technique, know how a defender catches it.

This is the *purpose* of the whole project. Studying rootkits is justified by being able to
detect and stop them. Ideally, revisit this chapter after each technique in chapters 05–06 and
ask: "what did I just do, and how would I have caught it?"

This chapter is the **defensive half of the arms race** whose offensive half is
[chapter 08 (Stealth, Evasion & Anti-forensics)](../08-stealth-evasion-anti-forensics/). Read
the two together: every evasion technique there should have a countermeasure here.

## Topics to cover

- [ ] **Detection strategy overview** — signature-based vs. behavioral vs. integrity/
      cross-view detection. Why hiding creates *inconsistencies* that detection exploits.
- [ ] **Cross-view / consistency checks** — compare answers from different layers (e.g. syscall
      view vs. raw kernel structure walk). If `/proc` says a PID doesn't exist but the scheduler
      knows it, something is hiding it. This is the core idea behind most rootkit detectors.
- [ ] **Kernel integrity checks**:
  - Verify `sys_call_table` entries point into the kernel text, not a module.
  - Detect hooked functions (ftrace hooks, patched prologues) — counters the hook-hiding in
    [chapter 08](../08-stealth-evasion-anti-forensics/).
  - Watch for hidden modules (walk kernel structures vs. `/proc/modules`) — counters DKOM
    module hiding from chapter 08.
- [ ] **Anti-evasion / anti-anti-forensics** — directly answer each
      [chapter 08](../08-stealth-evasion-anti-forensics/) technique: memory forensics vs. hidden
      state, append-only/remote logging vs. log tampering, randomized scan timing vs. conditional
      evasion, offline analysis vs. live filtering.
- [ ] **User-mode rootkit detection** — inspect `LD_PRELOAD`, `/etc/ld.so.preload`, and
      `ldd`/`lsof` discrepancies (mirror of chapter 03).
- [ ] **Tooling** — `rkhunter`, `chkrootkit`, `unhide`, `Volatility`/memory forensics, `LKRG`
      (Linux Kernel Runtime Guard), auditd, eBPF-based monitoring. Note what each can and can't
      catch.
- [ ] **Hardening / prevention** — module signing (`CONFIG_MODULE_SIG`), lockdown mode, Secure
      Boot, disabling module loading (`kernel.modules_disabled`), least privilege. Raise the bar
      so kernel rootkits can't be loaded in the first place.
- [ ] **Forensics & response** — memory acquisition and analysis when a live system is
      suspected of compromise; why disk-only forensics misses memory-resident rootkits.

## Practice loop

For each capability you built in chapter 06:

1. Load it in the lab.
2. Try to detect it with a tool (`rkhunter`, `unhide`) and with a manual cross-view check.
3. Record what worked, what didn't, and why.

## Deliverable for this chapter

For every offensive technique elsewhere in this repo, a corresponding **detection note** — a
short "here's the artifact, here's how you'd find it." When that mapping is complete, the
knowledge base is genuinely defensive, not just offensive.
