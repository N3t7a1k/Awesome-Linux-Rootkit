# Awesome Linux Rootkit

A structured, learn-by-doing knowledge base about **Linux rootkits**: what they are, the
techniques they use, how real-world rootkits are built, and — just as importantly — how they
are **detected and defended against**.

This repository is written from the perspective of someone *learning the topic from scratch*.
The material is deliberately ordered so that each chapter builds on the previous one, moving
from high-level concepts, to kernel fundamentals, to concrete techniques, and finally to
analysis of real rootkits and defensive countermeasures.

> All documentation, code, and comments in this repository are written in **English**.

---

## ⚠️ Scope, Ethics & Legal Notice

This project exists for **education, security research, and defense**. Understanding how
rootkits work is a prerequisite for detecting them, hardening systems, and building blue-team
tooling.

- **Only** run any example code inside an **isolated virtual machine** that you own and can
  discard (snapshots strongly recommended). Never on production, shared, or third-party
  systems.
- Deploying rootkits or accessing systems without **explicit authorization** is illegal in
  most jurisdictions and unethical. You are responsible for how you use this knowledge.
- Example code here is intentionally **minimal and instructional** — it demonstrates a concept,
  not a weaponized, stealthy, or evasive tool.

---

## 🎯 Goals

1. Build an accurate mental model of the Linux kernel surface that rootkits abuse.
2. Catalog rootkit **techniques** (user-mode and kernel-mode) with clear explanations.
3. Provide small, well-commented **example modules** that each demonstrate one idea.
4. **Analyze existing open-source rootkits** to see the techniques applied in practice.
5. Cover **detection and defense**, so the knowledge is grounded in a blue-team purpose.

---

## 🗺️ Learning Roadmap

Follow the chapters in order. Each `docs/NN-*/README.md` is both an explainer and a checklist
of topics to fill in as you study.

| # | Chapter | What you'll learn | Status |
|---|---------|-------------------|--------|
| 00 | [Introduction](docs/00-introduction/) | What a rootkit is, taxonomy, threat model, why study them | 🚧 |
| 01 | [Background](docs/01-background/) | Kernel vs user space, syscalls, LKMs, memory protection (CR0/WP) | 🚧 |
| 02 | [Lab Setup](docs/02-lab-setup/) | Safe VM lab, kernel headers, build toolchain, debugging | 🚧 |
| 03 | [User-mode Rootkits](docs/03-user-mode-rootkits/) | `LD_PRELOAD`, libc function hijacking (the gentle introduction) | 🚧 |
| 04 | [Kernel Module Basics](docs/04-kernel-module-basics/) | Writing, building, loading, and debugging a first LKM | 🚧 |
| 05 | [Kernel-mode Techniques](docs/05-kernel-mode-techniques/) | Syscall table hooking, ftrace, kprobes, VFS hooking | 🚧 |
| 06 | [Rootkit Capabilities](docs/06-rootkit-capabilities/) | Hiding files/processes/modules/ports, privesc, keylogging, persistence | 🚧 |
| 07 | [Case Studies](docs/07-case-studies/) | Analysis of real rootkits (Diamorphine, Reptile, …) | 🚧 |
| 08 | [Stealth, Evasion & Anti-forensics](docs/08-stealth-evasion-anti-forensics/) | Active evasion measures — and how each is detected | 🚧 |
| 09 | [Detection & Defense](docs/09-detection-and-defense/) | How to detect rootkits and harden systems | 🚧 |

**Status legend:** 🚧 planned · 📝 in progress · ✅ done

### Why this order?

- **00–02** give you the vocabulary, the kernel background, and a *safe* place to experiment
  before you touch any offensive code.
- **03 (user-mode)** comes before kernel work on purpose: `LD_PRELOAD` rootkits demonstrate the
  core idea of *hooking* without the risk of crashing a kernel.
- **04–05** move into the kernel gradually: first just load a harmless module, then learn the
  hooking mechanisms.
- **06** applies those mechanisms to concrete capabilities, one at a time.
- **07** sees the techniques in real, open-source rootkits.
- **08–09** are the **arms race**: how rootkits actively evade detection (08), and how each of
  those evasions is caught and prevented (09). You study evasion *in order to* detect it.

---

## 📁 Repository Structure

```
Awesome-Linux-Rootkit/
├── README.md                     # You are here
├── docs/                         # The written knowledge base (the roadmap above)
│   ├── 00-introduction/
│   ├── 01-background/
│   ├── 02-lab-setup/
│   ├── 03-user-mode-rootkits/
│   ├── 04-kernel-module-basics/
│   ├── 05-kernel-mode-techniques/
│   ├── 06-rootkit-capabilities/
│   ├── 07-case-studies/          # Analysis of existing rootkits
│   ├── 08-stealth-evasion-anti-forensics/   # Active evasion + its detection
│   └── 09-detection-and-defense/
├── examples/                     # Small, self-contained, well-commented example code
│   ├── user-mode/                # LD_PRELOAD-style examples
│   └── kernel-mode/              # Loadable kernel module examples
└── resources/                    # Papers, talks, links, glossary
```

- **`docs/`** — the core of the project. Prose explanations, ordered as a course.
- **`examples/`** — code that each `docs/` chapter can point to. Every example is standalone
  and builds on its own `Makefile`.
- **`resources/`** — external references and a glossary to keep terminology consistent.

---

## 🚀 How to Use This Repo

1. Read `docs/00-introduction/` and `docs/01-background/` first — don't skip the fundamentals.
2. Build your lab with `docs/02-lab-setup/` **before** running anything.
3. Work through chapters in order. When a chapter references an example, build and run it in
   your VM, then write up what you observed in that chapter's notes.
4. Use `docs/07-case-studies/` to reinforce concepts by reading real code.
5. Read `docs/08-stealth-evasion-anti-forensics/` and `docs/09-detection-and-defense/` as a
   pair — for every evasion technique, learn the countermeasure. Keep the detection question
   ("how would I catch this?") in mind throughout every earlier chapter too.

---

## 🤝 Contributing (to yourself)

This is a personal study log as much as a reference. As you learn:

- Turn each chapter's checklist into real notes.
- Add a new example under `examples/` for every technique you get working.
- Add a case study under `docs/07-case-studies/` for every rootkit you analyze (use the
  provided template).
- Log new papers/talks/tools in `resources/`.
