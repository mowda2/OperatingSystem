// kernel/sysproc.c — GreenXV6 additions
//
// ADD these four functions to the existing kernel/sysproc.c.
// They implement the new syscalls for GreenXV6's four features.
//
// Required includes at top of sysproc.c (add if not present):
//   #include "sensoragg.h"
// =====================================================================

// ------------------------------------------------------------------
// Feature 2: sys_getenergystat()
// Syscall number: SYS_getenergystat (add to syscall.h)
//
// Returns the energy_ticks count for a given PID.
// Usage from user space:
//   uint64 ticks = getenergystat(pid);
//
// Returns -1 if the PID is not found or not accessible.
// ------------------------------------------------------------------
uint64
sys_getenergystat(void)
{
  int pid;
  argint(0, &pid);

  struct proc *p;
  for(p = proc; p < &proc[NPROC]; p++) {
    acquire(&p->lock);
    if(p->pid == pid && p->state != UNUSED) {
      uint64 ticks = p->energy_ticks;
      release(&p->lock);
      return ticks;
    }
    release(&p->lock);
  }
  return (uint64)-1;  // PID not found
}

// ------------------------------------------------------------------
// Feature 2: sys_resetenergystat()
// Syscall number: SYS_resetenergystat (add to syscall.h)
//
// Resets energy_ticks to 0 for the calling process.
// Useful for benchmarking a specific code section.
// Returns 0 on success.
// ------------------------------------------------------------------
uint64
sys_resetenergystat(void)
{
  struct proc *p = myproc();
  acquire(&p->lock);
  p->energy_ticks = 0;
  release(&p->lock);
  return 0;
}

// ------------------------------------------------------------------
// Feature 3: sys_setecomode()
// Syscall number: SYS_setecomode (add to syscall.h)
//
// Enables or disables eco scheduling mode kernel-wide.
//   setecomode(1)  — enable  eco scheduling
//   setecomode(0)  — disable eco scheduling
//
// eco_mode is declared as extern int eco_mode in proc.c.
// Add "extern int eco_mode;" to defs.h or just reference it here.
// ------------------------------------------------------------------
extern int eco_mode;  // defined in proc.c

uint64
sys_setecomode(void)
{
  int mode;
  argint(0, &mode);
  eco_mode = mode ? 1 : 0;
  printf("GreenXV6: eco_mode = %d\n", eco_mode);
  return 0;
}

// ------------------------------------------------------------------
// Feature 3: sys_getecomode()
// Syscall number: SYS_getecomode (add to syscall.h)
//
// Returns current eco_mode value (0 or 1).
// ------------------------------------------------------------------
uint64
sys_getecomode(void)
{
  return eco_mode;
}

// ------------------------------------------------------------------
// Feature 4: sys_writesensor()
// Syscall number: SYS_writesensor (add to syscall.h)
//
// Writes a sensor reading into the kernel aggregator.
//   writesensor(type, value)
//   type:  0=temperature (tenths °C), 1=energy (mW), 2=air quality
//   value: integer reading
//
// Returns 0 on success, -1 on invalid type.
// ------------------------------------------------------------------
uint64
sys_writesensor(void)
{
  int type, value;
  argint(0, &type);
  argint(1, &value);
  return sensoragg_write(type, value);
}

// ------------------------------------------------------------------
// Feature 4: sys_getsensordata()
// Syscall number: SYS_getsensordata (add to syscall.h)
//
// Fills a user-space sensor_snapshot struct with aggregated averages.
//   getsensordata(struct sensor_snapshot *snap)
//
// Returns 0 on success, -1 on bad pointer.
// ------------------------------------------------------------------
uint64
sys_getsensordata(void)
{
  uint64 addr;
  argaddr(0, &addr);

  struct sensor_snapshot snap;
  if(sensoragg_read(&snap) < 0)
    return -1;

  // Copy snapshot to user space
  struct proc *p = myproc();
  if(copyout(p->pagetable, addr, (char*)&snap, sizeof(snap)) < 0)
    return -1;

  return 0;
}
