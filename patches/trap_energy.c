// kernel/trap.c — GreenXV6 modification
//
// Feature 2: Per-process energy accounting
//
// In usertrap() (and kerneltrap() for kernel-mode ticks), when a timer
// interrupt fires for a running process, increment that process's
// energy_ticks counter.
//
// FIND this block in usertrap() in kernel/trap.c:
//
//   // give up the CPU if this is a timer interrupt.
//   if(which_dev == 2)
//     yield();
//
// REPLACE it with:
//
//   if(which_dev == 2) {
//     // GREENXV6 Feature 2: energy accounting
//     // Every timer tick that a user process is running counts as
//     // one unit of energy consumption for that process.
//     struct proc *ep = myproc();
//     if(ep && ep->state == RUNNING)
//       ep->energy_ticks++;
//     yield();
//   }
//
// -----------------------------------------------------------------------
// That's the only change needed in trap.c.
// The energy_ticks field was added to struct proc in proc.h.
// It is read by the getenergystat() syscall in sysproc.c.
// -----------------------------------------------------------------------
//
// ALSO: in allocproc() in kernel/proc.c, zero-initialise the new fields.
// Find the section that sets p->pid and add:
//
//   p->energy_ticks = 0;   // GREENXV6 Feature 2
//   p->eco_skip     = 0;   // GREENXV6 Feature 3
