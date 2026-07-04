# Examples

Small, self-contained, **heavily commented** code that each `docs/` chapter can point to.

## Ground rules

- **Lab only.** Every example is meant to run inside the disposable VM from
  [`docs/02-lab-setup/`](../docs/02-lab-setup/). Never run these on a system you care about.
- **Minimal & instructional.** Each example demonstrates *one* idea as plainly as possible. It
  is not stealthy, not evasive, and not production-grade — that's intentional.
- **Self-building.** Each example lives in its own directory with its own `Makefile` and a short
  `README.md` explaining what it shows and how to run it.
- **English only** — code, comments, and docs.

## Layout

```
examples/
├── user-mode/          # LD_PRELOAD-style examples (chapter 03)
└── kernel-mode/        # Loadable kernel module examples (chapters 04–06)
    └── 00-hello-world/ # Start here: a harmless LKM to verify your toolchain
```

## Suggested progression

1. `kernel-mode/00-hello-world/` — verify you can build/load/unload a module (chapter 04).
2. `user-mode/` — an `LD_PRELOAD` file-hiding library (chapter 03).
3. Then add one kernel-mode example per capability in chapter 06 (hide file → hide process →
   hide module → hide port), each in its own numbered directory.

Keep the naming consistent (`NN-short-description/`) so the examples read in learning order.
