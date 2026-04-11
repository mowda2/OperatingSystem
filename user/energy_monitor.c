// user/energy_monitor.c -- GreenXV6 Feature 2 demo
// Displays energy_ticks for all live processes in a table.
// Run as: energy_monitor

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define NPROC 64
#define POLL_SECS 2
#define TICKS_PER_SEC 10

struct proc_energy {
  int pid;
  uint64 ticks;
};

static void
sort_by_energy(struct proc_energy *arr, int n)
{
  for(int i = 0; i < n - 1; i++) {
    for(int j = 0; j < n - 1 - i; j++) {
      if(arr[j].ticks < arr[j + 1].ticks) {
        struct proc_energy tmp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = tmp;
      }
    }
  }
}

static void
print_rating(uint64 ticks)
{
  if(ticks == 0)
    printf("idle");
  else if(ticks < 50)
    printf("low");
  else if(ticks < 200)
    printf("moderate");
  else if(ticks < 500)
    printf("high");
  else
    printf("heavy");
}

int
main(void)
{
  printf("\n=== GreenXV6 Energy Monitor ===\n");
  printf("Feature 2: per-process CPU energy accounting\n");
  printf("Refreshes every %d seconds. Press Ctrl-C to exit.\n\n", POLL_SECS);

  for(;;) {
    struct proc_energy entries[NPROC];
    int count = 0;

    for(int pid = 1; pid <= NPROC; pid++) {
      uint64 ticks = getenergystat(pid);
      if(ticks != (uint64)-1) {
        entries[count].pid = pid;
        entries[count].ticks = ticks;
        count++;
      }
    }

    sort_by_energy(entries, count);

    printf("\033[2J\033[H");
    printf("=== GreenXV6 Energy Monitor ===\n");
    printf("PID  EnergyTicks  CPU(s)  Rating\n");
    printf("--------------------------------\n");

    for(int i = 0; i < count; i++) {
      uint64 t = entries[i].ticks;
      uint64 cpu_s = t / TICKS_PER_SEC;
      uint64 cpu_ds = (t % TICKS_PER_SEC) * 10 / TICKS_PER_SEC;

      printf("%d  %lu  %lu.%lu  ",
             entries[i].pid, t, cpu_s, cpu_ds);
      print_rating(t);
      printf("\n");
    }

    printf("\nTotal active processes: %d\n", count);
    printf("(Use eco_demo to toggle eco scheduling mode)\n");

    pause(POLL_SECS * TICKS_PER_SEC);
  }

  exit(0);
}
