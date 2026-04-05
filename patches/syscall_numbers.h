// kernel/syscall.h — GreenXV6 additions
//
// ADD these lines after the existing syscall number definitions.
// The baseline xv6 ends at SYS_close = 21.
// We continue from 22.

#define SYS_getenergystat   22   // Feature 2: get per-process energy ticks
#define SYS_resetenergystat 23   // Feature 2: reset calling proc's energy ticks
#define SYS_setecomode      24   // Feature 3: enable/disable eco scheduling
#define SYS_getecomode      25   // Feature 3: query current eco_mode
#define SYS_writesensor     26   // Feature 4: write a sensor reading
#define SYS_getsensordata   27   // Feature 4: read aggregated sensor snapshot
