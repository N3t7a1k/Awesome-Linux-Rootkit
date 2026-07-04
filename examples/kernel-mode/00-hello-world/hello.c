// SPDX-License-Identifier: GPL-2.0
//
// 00-hello-world: the smallest useful Loadable Kernel Module (LKM).
//
// Purpose (chapter 04): prove your toolchain works. This module does nothing
// dangerous -- it only prints a message when loaded and unloaded. Use it to
// verify the full build -> insmod -> observe (dmesg) -> rmmod loop inside your
// lab VM before attempting any real technique.
//
// Build:   make
// Load:    sudo insmod hello.ko           (optionally: name=World)
// Observe: sudo dmesg | tail
// Unload:  sudo rmmod hello

#include <linux/init.h>     // module_init / module_exit
#include <linux/module.h>   // core LKM macros (MODULE_*)
#include <linux/kernel.h>   // pr_info and friends
#include <linux/moduleparam.h> // module_param

// A load-time parameter, e.g. `insmod hello.ko name=Claude`.
// Demonstrates how rootkits are often configured at load time.
static char *name = "world";
module_param(name, charp, 0000);
MODULE_PARM_DESC(name, "Name to greet in the kernel log");

// Called when the module is loaded (insmod). Returning 0 means success;
// a negative errno would abort the load.
static int __init hello_init(void)
{
    pr_info("hello: loaded, greetings %s\n", name);
    return 0;
}

// Called when the module is unloaded (rmmod). A real rootkit MUST undo
// everything it did here (restore hooks, free memory) or the kernel will crash.
static void __exit hello_exit(void)
{
    pr_info("hello: unloaded, goodbye %s\n", name);
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");                       // required; affects symbol access
MODULE_AUTHOR("Awesome-Linux-Rootkit");
MODULE_DESCRIPTION("Minimal hello-world LKM to verify the lab toolchain");
MODULE_VERSION("0.1");
