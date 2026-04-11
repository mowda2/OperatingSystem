#include "sensoragg.h"
#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"

extern struct proc proc[NPROC];

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if(t == SBRK_EAGER || n < 0) {
    if(growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if(addr + n < addr)
      return -1;
    if(addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if(n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

// ---- GreenXV6 Feature 2: energy accounting syscalls ----
extern int eco_mode;

uint64 sys_getenergystat(void) {
  int pid; argint(0, &pid);
  struct proc *p;
  for(p = proc; p < &proc[NPROC]; p++) {
    acquire(&p->lock);
    if(p->pid == pid && p->state != UNUSED) {
      uint64 t = p->energy_ticks;
      release(&p->lock);
      return t;
    }
    release(&p->lock);
  }
  return (uint64)-1;
}

uint64 sys_resetenergystat(void) {
  struct proc *p = myproc();
  acquire(&p->lock);
  p->energy_ticks = 0;
  p->eco_debt = 0;
  release(&p->lock);
  return 0;
}

// ---- GreenXV6 Feature 3: eco mode syscalls ----
uint64 sys_setecomode(void) {
  int mode; argint(0, &mode);
  eco_mode = mode ? 1 : 0;
  printf("GreenXV6: eco_mode = %d\n", eco_mode);
  return 0;
}

uint64 sys_getecomode(void) { return eco_mode; }

// ---- GreenXV6 Feature 4: sensor aggregator syscalls ----
uint64 sys_writesensor(void) {
  int type, value;
  argint(0, &type); argint(1, &value);
  return sensoragg_write(type, value);
}

uint64 sys_getsensordata(void) {
  uint64 addr; argaddr(0, &addr);
  struct sensor_snapshot snap;
  if(sensoragg_read(&snap) < 0) return -1;
  struct proc *p = myproc();
  if(copyout(p->pagetable, addr, (char*)&snap, sizeof(snap)) < 0) return -1;
  return 0;
}
