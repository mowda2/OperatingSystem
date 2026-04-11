// kernel/sensoragg.h — GreenXV6 Feature 4
// Shared-memory environmental sensor aggregator.
//
// Multiple user-space sensor processes write readings into the kernel
// via the writesensor() syscall. The kernel aggregates them using a
// spinlock-protected circular buffer. Any process can read the latest
// aggregate via the getsensordata() syscall.
//
// This demonstrates:
//  - Kernel synchronization (spinlock)
//  - Shared kernel data structures
//  - Environmental monitoring as an OS service

#ifndef SENSORAGG_H
#define SENSORAGG_H

#include "types.h"
#include "spinlock.h"

#define SENSOR_BUF_SIZE  16      // number of readings in the circular buffer
#define SENSOR_TYPE_TEMP    0    // temperature reading (simulated, in tenths of °C)
#define SENSOR_TYPE_ENERGY  1    // energy usage reading (simulated, in mW)
#define SENSOR_TYPE_AIR     2    // air quality index (simulated, 0-500 scale)

// One sensor reading entry
struct sensor_reading {
  int  type;       // SENSOR_TYPE_* constant
  int  value;      // reading value
  int  pid;        // which process submitted this reading
  uint timestamp;  // tick count at submission time (from ticks global)
};

// The shared aggregation structure — lives in kernel BSS
struct sensor_agg {
  struct spinlock lock;
  struct sensor_reading buf[SENSOR_BUF_SIZE];
  int head;          // next write position (circular)
  int count;         // total readings received (not capped)

  // Running totals for fast average computation
  long total_temp;
  long total_energy;
  long total_air;
  int  n_temp;
  int  n_energy;
  int  n_air;
};

// Aggregate snapshot returned to user space via getsensordata()
struct sensor_snapshot {
  int avg_temp;       // average temperature (tenths of °C), -1 if no data
  int avg_energy;     // average energy (mW), -1 if no data
  int avg_air;        // average air quality, -1 if no data
  int total_readings; // total readings received since boot
};

#endif // SENSORAGG_H