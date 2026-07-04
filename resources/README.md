# Resources

A running list of references and a shared glossary, so terminology stays consistent across the
knowledge base. Add to this as you study.

## Glossary

| Term | Meaning |
|------|---------|
| Rootkit | Software that maintains privileged access while hiding its own presence |
| Ring 0 / Ring 3 | CPU privilege levels: kernel space (0) vs. user space (3) |
| LKM | Loadable Kernel Module — kernel code loaded at runtime (`insmod`) |
| Syscall table | `sys_call_table`: array of syscall handler pointers; a classic hook target |
| Hooking | Redirecting a function so your code runs instead of / around the original |
| ftrace | Kernel function tracer; a modern, relatively clean way to hook functions |
| kprobes | Kernel probes; run code at arbitrary kernel instructions; used for hooks & symbol lookup |
| VFS | Virtual File System layer; hooking its ops intercepts file operations broadly |
| WP bit | Write-Protect bit in `CR0`; gates writing to read-only kernel memory |
| kallsyms | Kernel symbol table; used to resolve addresses of (un)exported symbols |
| Cross-view detection | Comparing two layers' views of state to reveal what a rootkit hides |
| IOC | Indicator of Compromise |

## Reference categories to fill in

- [ ] **Kernel documentation** — LKM programming, ftrace, kprobes, VFS.
- [ ] **Open-source rootkits** (for chapter 07 case studies) — repos you can read and build.
- [ ] **Detection tools** — `rkhunter`, `chkrootkit`, `unhide`, `LKRG`, Volatility, eBPF tooling.
- [ ] **Papers & talks** — foundational and modern write-ups on Linux rootkits and detection.
- [ ] **Books / courses** — kernel-development and rootkit-analysis learning material.

> Prefer sources tied to a specific kernel version and, where possible, that discuss detection —
> it keeps this project honest about its defensive purpose.
