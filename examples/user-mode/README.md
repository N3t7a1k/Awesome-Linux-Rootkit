# User-mode Examples

`LD_PRELOAD`-based examples for [chapter 03](../../docs/03-user-mode-rootkits/). These run
entirely in user space (ring 3) — no kernel risk — which makes them the safest way to practice
the *hooking* idea.

> **Lab only**, and English-only code/comments, like everything else in `examples/`.

## Planned examples

- [ ] `ld-preload-hide-file/` — a preload library that overrides `readdir`/`readdir64` to hide
      files whose names match a magic prefix, then calls the real libc function via
      `dlsym(RTLD_NEXT, ...)`. Demo: run `ls` with and without the library preloaded.

## The pattern (for any example you add)

1. Implement a function with the **same signature** as the libc function you want to intercept.
2. Look up the real one with `dlsym(RTLD_NEXT, "name")`.
3. Call the real function, then **filter or modify** its result.
4. Build as a shared object and inject with `LD_PRELOAD=./lib.so <command>`.

Keep each example in its own directory with a `Makefile` and a short `README.md`.
