// user/eco_demo.c -- GreenXV6 Feature 3 demo
// Demonstrates eco scheduling mode:
//   1. Forks a "greedy" child that burns CPU.
//   2. Forks a "light" child that does a burst of work, then sleeps.
//   3. Enables eco_mode and shows the greedy child gets throttled.
//   4. Measures and reports energy_ticks for each child.
//
// Run as: eco_demo

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define GREEDY_BURN_ITERS 500000
#define MEASURE_TICKS        100

static void
burn_cpu(int iters)
{
  volatile long x = 0;
  for(long i = 0; i < iters; i++)
    x += i * 3 - i / 2;
  (void)x;
}

static void
burn_for_ticks(int ticks)
{
  uint start = uptime();
  while((int)(uptime() - start) < ticks)
    burn_cpu(GREEDY_BURN_ITERS);
}

int
main(void)
{
  printf("\n=== GreenXV6 Eco Scheduling Demo ===\n");
  printf("Feature 3: energy-aware scheduler throttling\n\n");

  printf("Phase 1: Normal scheduling (eco_mode = OFF)\n");
  setecomode(0);

  int greedy_pid = fork();
  if(greedy_pid == 0) {
    resetenergystat();
    for(;;)
      burn_cpu(GREEDY_BURN_ITERS);
    exit(0);
  }

  int light_pid = fork();
  if(light_pid == 0) {
    resetenergystat();
    for(;;) {
      burn_for_ticks(1);
      pause(1);
    }
    exit(0);
  }

  pause(MEASURE_TICKS);

  uint64 greedy_ticks_normal = getenergystat(greedy_pid);
  uint64 light_ticks_normal  = getenergystat(light_pid);

  printf("  Greedy child (PID %d): %lu ticks\n", greedy_pid, greedy_ticks_normal);
  printf("  Light  child (PID %d): %lu ticks\n\n", light_pid, light_ticks_normal);

  printf("Phase 2: Eco scheduling (eco_mode = ON)\n");
  setecomode(1);

  pause(MEASURE_TICKS);

  uint64 greedy_ticks_eco = getenergystat(greedy_pid);
  uint64 light_ticks_eco  = getenergystat(light_pid);
  uint64 greedy_delta = greedy_ticks_eco - greedy_ticks_normal;
  uint64 light_delta  = light_ticks_eco - light_ticks_normal;

  printf("  Greedy child (PID %d): +%lu ticks\n", greedy_pid, greedy_delta);
  printf("  Light  child (PID %d): +%lu ticks\n\n", light_pid, light_delta);

  kill(greedy_pid);
  kill(light_pid);
  wait(0);
  wait(0);

  setecomode(0);

  printf("=== Summary ===\n");
  if(greedy_delta < greedy_ticks_normal)
    printf("Eco mode reduced the greedy child's CPU allocation.\n");
  if(light_delta > light_ticks_normal)
    printf("The lighter child gained more CPU time under eco mode.\n");
  if(light_delta >= greedy_delta)
    printf("Lower-energy work caught up once eco mode was enabled.\n");
  printf("This extends battery life in constrained environments.\n\n");

  exit(0);
}
