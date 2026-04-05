// kernel/sensoragg.c — GreenXV6 Feature 4
// Environmental sensor aggregator with spinlock synchronization.
//
// This file is compiled as part of the kernel (add to Makefile OBJS).
// It provides two kernel functions called from sysproc.c:
//   sensoragg_write(type, value)  — called by writesensor() syscall
//   sensoragg_read(snapshot*)    — called by getsensordata() syscall
//
// And one init function called from main.c:
//   sensoragg_init()

#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "sensoragg.h"

// The one global aggregator — kernel BSS, zero-initialised at boot
static struct sensor_agg agg;

// sensoragg_init — called once from main.c after boot
void
sensoragg_init(void)
{
  initlock(&agg.lock, "sensoragg");
  agg.head    = 0;
  agg.count   = 0;
  agg.n_temp  = 0;
  agg.n_energy = 0;
  agg.n_air   = 0;
  agg.total_temp   = 0;
  agg.total_energy = 0;
  agg.total_air    = 0;
}

// sensoragg_write — called from the writesensor() syscall handler.
// Acquires the spinlock, writes the reading into the circular buffer,
// and updates the running totals used for fast average computation.
// Returns 0 on success, -1 on bad type.
int
sensoragg_write(int type, int value)
{
  if(type < SENSOR_TYPE_TEMP || type > SENSOR_TYPE_AIR)
    return -1;

  acquire(&agg.lock);

  // Write into circular buffer (overwrites oldest entry when full)
  struct sensor_reading *r = &agg.buf[agg.head % SENSOR_BUF_SIZE];
  r->type      = type;
  r->value     = value;
  r->pid       = myproc() ? myproc()->pid : -1;
  r->timestamp = ticks;   // xv6 global tick counter

  agg.head  = (agg.head + 1) % SENSOR_BUF_SIZE;
  agg.count++;

  // Update running totals for averaging
  switch(type) {
    case SENSOR_TYPE_TEMP:
      agg.total_temp += value;
      agg.n_temp++;
      break;
    case SENSOR_TYPE_ENERGY:
      agg.total_energy += value;
      agg.n_energy++;
      break;
    case SENSOR_TYPE_AIR:
      agg.total_air += value;
      agg.n_air++;
      break;
  }

  release(&agg.lock);
  return 0;
}

// sensoragg_read — called from the getsensordata() syscall handler.
// Fills in a sensor_snapshot with the current running averages.
// Returns 0 on success.
int
sensoragg_read(struct sensor_snapshot *snap)
{
  acquire(&agg.lock);

  snap->avg_temp   = (agg.n_temp   > 0) ? (int)(agg.total_temp   / agg.n_temp)   : -1;
  snap->avg_energy = (agg.n_energy > 0) ? (int)(agg.total_energy / agg.n_energy) : -1;
  snap->avg_air    = (agg.n_air    > 0) ? (int)(agg.total_air    / agg.n_air)    : -1;
  snap->total_readings = agg.count;

  release(&agg.lock);
  return 0;
}
