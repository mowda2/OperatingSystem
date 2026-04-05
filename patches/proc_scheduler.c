// kernel/proc.c — GreenXV6 modified version
// Changes from baseline xv6:
//   1. WFI idle sleep in scheduler()        (Feature 1)
//   2. energy_ticks accounting in trap      (Feature 2, see trap.c note)
//   3. Eco-mode scheduling skip             (Feature 3)
//   4. eco_mode global flag declaration     (Feature 3)
//
// All original xv6 code is preserved. GreenXV6 additions are marked
// with "GREENXV6" comments so you can find every change quickly.

// ============================================================
// GREENXV6 Feature 3: global eco_mode flag
// Declared here so sysproc.c and the scheduler can access it.
// Exported via defs.h as extern int eco_mode.
// ============================================================
int eco_mode = 0;           // 0 = normal, 1 = eco scheduling enabled

// ============================================================
// GREENXV6 Feature 3: ECO_THRESHOLD
// A process whose energy_ticks exceed this value is considered
// "high-energy". In eco mode the scheduler skips it every
// ECO_SKIP_EVERY-th round so lower-energy processes get more CPU.
// ============================================================
#define ECO_THRESHOLD   500    // ticks before a proc is considered high-energy
#define ECO_SKIP_EVERY  3      // skip 1 out of every N scheduler visits

// -------------------------------------------------------------------
// scheduler()  — runs on each CPU after boot, never returns
// -------------------------------------------------------------------
//
// Original xv6 scheduler spins forever checking for a RUNNABLE proc.
// GreenXV6 adds:
//   - WFI (Wait For Interrupt) when no runnable proc exists  (Feature 1)
//   - eco_mode skip logic for high-energy procs              (Feature 3)
//
// PASTE THIS FUNCTION over the existing scheduler() in kernel/proc.c
// -------------------------------------------------------------------
void
scheduler(void)
{
  struct proc *p;
  struct cpu *c = mycpu();

  c->proc = 0;
  for(;;){
    // Avoid deadlock: ensure devices can interrupt.
    intr_on();

    int found = 0;  // GREENXV6: track whether any proc was runnable

    for(p = proc; p < &proc[NPROC]; p++) {
      acquire(&p->lock);
      if(p->state == RUNNABLE) {

        // --------------------------------------------------------
        // GREENXV6 Feature 3: eco scheduling skip
        // If eco_mode is on and this process has used a lot of CPU,
        // skip it occasionally so lower-energy processes get a turn.
        // --------------------------------------------------------
        if(eco_mode && p->energy_ticks > ECO_THRESHOLD) {
          p->eco_skip++;
          if(p->eco_skip % ECO_SKIP_EVERY != 0) {
            release(&p->lock);
            found = 1;   // there IS a runnable proc, just skipping it
            continue;    // skip this process this round
          }
        }

        // Switch to chosen process. It is the process's job
        // to release its lock and then reacquire it before
        // jumping back to us.
        p->state = RUNNING;
        c->proc = p;
        swtch(&c->context, &p->context);

        // Process is done running for now.
        c->proc = 0;
        found = 1;
      }
      release(&p->lock);
    }

    // --------------------------------------------------------
    // GREENXV6 Feature 1: CPU idle sleep via WFI
    // If we scanned the entire proc table and found nothing
    // runnable, execute the RISC-V Wait-For-Interrupt instruction.
    // This halts the hart until the next interrupt (e.g. timer),
    // dramatically reducing idle power consumption vs. a spin-loop.
    //
    // Safety: intr_on() above guarantees we won't deadlock here.
    // The timer interrupt will wake us and we re-enter the loop.
    // --------------------------------------------------------
    if(!found) {
      asm volatile("wfi");
    }
  }
}
