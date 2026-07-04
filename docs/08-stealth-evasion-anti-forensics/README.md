# 08 — Stealth, Evasion & Anti-forensics

> **Goal:** Understand how rootkits *actively avoid being caught*, because detection
> ([chapter 09](../09-detection-and-defense/)) is the exact inverse of these techniques.

Chapter 06 covered *basic* hiding (a file, a process, a port). This chapter is about the
**arms race**: the deeper, active measures rootkits use to defeat the very detectors you'll
build in chapter 09 — and, for each, how a defender turns the technique back around.

**"Know thy enemy."** You cannot design cross-view detection without knowing how a module
unlinks itself; you cannot catch a hooked function without knowing how the hook hides its
traces. Study evasion *in order to* detect it. This chapter and chapter 09 are a matched pair —
read them together.

> **Scope guardrail.** Everything here is **lab-only** and framed toward building/testing
> detectors. Understand and demonstrate the *mechanism*; do not turn examples into a packaged,
> deployable implant tuned to defeat specific production defenses. That line ("understand the
> technique" vs. "ship a weapon") is what keeps this project defensive.

## Topics to cover — each paired with its detection

Record every item as **technique → artifact it leaves → how chapter 09 catches it**.

- [ ] **DKOM-based deep hiding (Direct Kernel Object Manipulation)**
  - Unlink the module from the module list, and hide it from `sysfs`/`kobject` and
    `/proc/kallsyms`. Hide processes by manipulating kernel structures directly rather than
    filtering `/proc`.
  - **Detection:** cross-view enumeration — walk kernel structures independently and compare
    against the "official" list; a discrepancy is the tell.
- [ ] **Hook hiding & anti-integrity**
  - Hide the fact that a function is hooked: restore the original transiently during a scan,
    trampoline tricks, or hiding ftrace/kprobe registrations.
  - **Detection:** verify function prologues/pointers against a known-good baseline; look for
    the inconsistency the hider can't fully erase.
- [ ] **Anti-forensics**
  - Log tampering/cleaning, timestomping (faking timestamps), and hiding from forensic tooling.
  - **Detection:** memory forensics and offline/dead-box analysis that the live rootkit can't
    filter; append-only/remote logging so tampering is evident.
- [ ] **Anti-analysis**
  - Detecting a VM, debugger, or sandbox and refusing to reveal behavior under analysis.
  - **Detection:** bare-metal/covert analysis environments, snapshot diffing, and recognizing
    the anti-analysis check itself as a signal.
- [ ] **Conditional / timing-based evasion**
  - Only hide under certain conditions (specific user, time window, or trigger) to dodge naive
    scanners.
  - **Detection:** behavioral monitoring over time and randomized/unpredictable scan timing.
- [ ] **Defeating common detection tools**
  - How rootkits try to evade the heuristics of `rkhunter`, `chkrootkit`, `unhide`, etc.
  - **Detection:** why cross-view and memory-based approaches are more robust than
    signature/heuristic tools, and how to combine them.

## Relationship to other chapters

- Builds on the hiding basics in [chapter 06](../06-rootkit-capabilities/).
- Every subsection points forward to its countermeasure in
  [chapter 09](../09-detection-and-defense/) — keep the cross-links in both directions.
- Use real rootkits in [chapter 07](../07-case-studies/) as concrete examples of which evasion
  techniques appear in the wild.

## Deliverable for this chapter

For each technique above, a short **"technique → artifact → detection"** note. When the table is
complete, chapters 08 and 09 together read as a full arms race — which is exactly the mental
model a detection engineer needs.
