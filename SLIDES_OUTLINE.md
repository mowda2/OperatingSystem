# GreenXV6 — Presentation Slides Outline
## 10-minute slot | Required slides per rubric

---

### Slide 1 — Title

**GreenXV6: An Energy-Aware Operating System**
*Sustainability in OS Design × OS Design for Environmental Sustainability*

[Your names, course code, date]

---

### Slide 2 — Project Overview

**What sustainability problem are we solving?**

Modern operating systems waste significant energy during idle periods and give no visibility into which processes consume the most CPU — and therefore the most power.

**Our approach (both angles from the brief):**

- *Sustainability in OS design:* We modified xv6's scheduler to sleep the CPU when idle and throttle high-consumption processes.
- *OS design for environmental sustainability:* We built a kernel sensor aggregation service that models how an OS could coordinate environmental monitoring processes.

**Result:** Four new xv6 features, six new syscalls, ~400 lines of new kernel and user code.

---

### Slide 3 — Feature 1: CPU Idle Sleep (WFI)

**Problem:** The xv6 scheduler spins at full CPU speed when no process is runnable — wasting energy.

**Our change:** When the scheduler finds no RUNNABLE process, it executes the RISC-V `wfi` instruction, halting the CPU until the next interrupt.

```c
// kernel/proc.c — scheduler()
if(!found) {
    asm volatile("wfi");
}
```

**Impact:** Idle CPU power draw drops dramatically. On real RISC-V silicon, idle cores in WFI consume 30–80% less power than spinning cores. QEMU correctly models the instruction and wakes on timer interrupts.

**Analogy:** Linux's `cpuidle` framework does exactly this at a larger scale.

---

### Slide 4 — Feature 2: Per-Process Energy Accounting

**Problem:** xv6 gives no visibility into which processes consume the most CPU — and therefore the most energy.

**Our change:** Added `uint64 energy_ticks` to `struct proc`. Every timer interrupt increments the running process's counter.

```c
// kernel/trap.c — usertrap()
if(which_dev == 2) {
    struct proc *ep = myproc();
    if(ep && ep->state == RUNNING)
        ep->energy_ticks++;
    yield();
}
```

**Two new syscalls:** `getenergystat(pid)` · `resetenergystat()`

**Demo program:** `energy_monitor` — polls all PIDs and displays a live table sorted by energy consumption, rating each process as idle / low / moderate / high / heavy.

---

### Slide 5 — Feature 3: Eco Scheduling Mode

**Problem:** Round-robin gives equal CPU time to all processes regardless of their energy history.

**Our change:** A kernel-global `eco_mode` flag. When enabled, the scheduler skips high-energy processes (those with `energy_ticks > 500`) every 3rd visit, giving lower-energy processes proportionally more CPU.

```c
// kernel/proc.c — scheduler()
if(eco_mode && p->energy_ticks > ECO_THRESHOLD) {
    p->eco_skip++;
    if(p->eco_skip % ECO_SKIP_EVERY != 0) {
        release(&p->lock); found = 1; continue;
    }
}
```

**Two new syscalls:** `setecomode(1/0)` · `getecomode()`

**Demo program:** `eco_demo` — forks a greedy and a light child, measures tick acquisition before/after enabling eco mode, prints the throttling effect.

---

### Slide 6 — Feature 4: Sensor Aggregator with Synchronization

**Problem:** Environmental monitoring requires multiple concurrent processes to safely share data — a classic OS synchronization challenge.

**Our change:** New kernel module `sensoragg.c` — a spinlock-protected circular buffer that aggregates readings from any number of concurrent sensor processes.

```c
// kernel/sensoragg.c — sensoragg_write()
acquire(&agg.lock);
  agg.buf[agg.head] = reading;  // circular buffer write
  agg.head = (agg.head + 1) % SENSOR_BUF_SIZE;
  agg.total_temp += value;  agg.n_temp++;
release(&agg.lock);
```

**Supports:** temperature, energy usage, air quality index sensors.

**Two new syscalls:** `writesensor(type, value)` · `getsensordata(&snapshot)`

**Demo programs:** `sensor_sim` (3 concurrent sensor processes) + `sensor_read --watch` (live aggregated dashboard)

---

### Slide 7 — Task Distribution

| Member | Responsibility |
|--------|---------------|
| [Name 1] | Feature 1: WFI scheduler, proc.c patches, apply.sh, build system |
| [Name 2] | Feature 2: energy_ticks, trap.c, energy_monitor.c, syscall wiring |
| [Name 3] | Feature 3: eco_mode scheduler, eco_demo.c, syscall wiring |
| [Name 4] | Feature 4: sensoragg.c/h, sensor_sim.c, sensor_read.c, documentation |

*This maps directly to the contribution statement in the project report.*

---

### Slide 8 — Project Progress

| Item | Status |
|------|--------|
| Feature 1: WFI idle sleep | ✅ Complete, tested in QEMU |
| Feature 2: Energy accounting | ✅ Complete, energy_monitor running |
| Feature 3: Eco scheduling | ✅ Complete, eco_demo shows measurable effect |
| Feature 4: Sensor aggregator | ✅ Complete, concurrent sensor_sim tested |
| apply.sh patch script | ✅ Complete, applies to clean xv6 clone |
| Project documentation | ✅ Complete |
| GitHub repository | ✅ Public, linked in report |
| Video demo recording | 🔄 In progress |
| Presentation slides | 🔄 In progress (this outline → final deck) |

**Honest note:** The eco scheduling effect is visible but small in QEMU because QEMU's timer resolution is coarser than real hardware. The mechanism is correct; the numbers scale up on silicon.

---

### Slide 9 (optional) — Architecture Summary

[Include the system architecture diagram from the architecture SVG — shows user programs, kernel features, syscall layer, and hardware in a single view]

---

## Presenter notes

- Slide 3 (WFI): Mention that you can demonstrate this by showing QEMU host CPU usage drops at the xv6 idle prompt vs. during eco_demo.
- Slide 4 (energy accounting): Run energy_monitor live and show it populating.
- Slide 5 (eco mode): Run eco_demo and read out the Phase 1 vs Phase 2 tick deltas.
- Slide 6 (sensor): Run sensor_sim in one tab, sensor_read --watch in another — show the totals climbing.
- Likely questions: "Why spinlock and not sleeplock for sensors?" (critical section is short, non-blocking). "How accurate is energy_ticks?" (100ms granularity from timer — proxy, not exact joules). "Does WFI affect correctness?" (no — intr_on() guarantees wake on next interrupt).
