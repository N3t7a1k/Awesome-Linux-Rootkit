# Case Study: <Rootkit Name>

> Fill one of these out per rootkit. Keep it factual and technique-focused.

## Metadata

| Field | Value |
|-------|-------|
| Name | |
| Source (repo / paper) | |
| Type | user-mode / kernel-mode (LKM) |
| Analyzed on kernel | `uname -r` of your lab |
| Date analyzed | |

## Summary

A few sentences: what it is, its overall design, and your first impression.

## Hooking mechanism

Which mechanism from [chapter 05](../05-kernel-mode-techniques/) does it use (syscall table /
ftrace / kprobes / VFS)? How does it find the symbols it needs?

## Capabilities

For each capability from [chapter 06](../06-rootkit-capabilities/), note whether it's present
and how it's implemented:

- File hiding —
- Process hiding —
- Module hiding —
- Network hiding —
- Privilege escalation —
- Keylogging —
- Persistence —

## Trigger / control channel

How is it activated and controlled? (magic signal, magic file, magic argument, network packet…)

## Stealth / evasion / anti-forensics

Which active measures from [chapter 08](../08-stealth-evasion-anti-forensics/) does it use?
(DKOM deep hiding, hook hiding, log/timestamp tampering, anti-analysis, conditional evasion…)

## Notable / clever bits

Anything you found interesting, surprising, or worth reusing conceptually.

## Detection

Concrete artifacts a defender could use to detect it (feeds
[chapter 09](../09-detection-and-defense/)).

## Lab observations

What you actually saw when you loaded it in the VM (before/after `lsmod`, `ps`, `ls`, `ss`, …).

## References

- Source:
- Related writeups / talks:
