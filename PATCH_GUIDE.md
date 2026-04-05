# GreenXV6 — Full Patch Guide
## Files modified in xv6-riscv

| File | Change |
|------|--------|
| `kernel/proc.h` | Add `energy_ticks`, `eco_skip` to `struct proc` |
| `kernel/proc.c` | WFI idle sleep + energy accounting + eco scheduling |
| `kernel/sensoragg.c` | New file — sensor aggregator with spinlock |
| `kernel/sensoragg.h` | Header for sensor aggregator |
| `kernel/syscall.h` | Add new syscall numbers |
| `kernel/syscall.c` | Wire up new syscalls |
| `kernel/sysproc.c` | Implement new syscall handlers |
| `kernel/defs.h` | Add sensoragg function prototypes |
| `kernel/main.c` | Call sensoragg_init() |
| `Makefile` | Add sensoragg.c to OBJS, add user programs |
| `user/user.h` | Add new syscall declarations |
| `user/usys.pl` | Add new syscall stubs |
| `user/energy_monitor.c` | User-space energy dashboard |
| `user/eco_demo.c` | Demo of eco scheduling mode |
| `user/sensor_sim.c` | Simulates sensor processes writing data |
| `user/sensor_read.c` | Reads aggregated sensor data |
