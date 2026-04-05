// kernel/syscall.c — GreenXV6 additions
//
// STEP 1: Add these extern declarations near the top of syscall.c,
//         alongside the existing ones (e.g. "extern uint64 sys_fork(void);"):
//
//   extern uint64 sys_getenergystat(void);
//   extern uint64 sys_resetenergystat(void);
//   extern uint64 sys_setecomode(void);
//   extern uint64 sys_getecomode(void);
//   extern uint64 sys_writesensor(void);
//   extern uint64 sys_getsensordata(void);
//
//
// STEP 2: Add these entries to the syscalls[] function pointer array.
//         The array is indexed by syscall number, so the order matters.
//         Append at the end (indices 22-27):
//
//   [SYS_getenergystat]   sys_getenergystat,
//   [SYS_resetenergystat] sys_resetenergystat,
//   [SYS_setecomode]      sys_setecomode,
//   [SYS_getecomode]      sys_getecomode,
//   [SYS_writesensor]     sys_writesensor,
//   [SYS_getsensordata]   sys_getsensordata,
//
//
// STEP 3: Add sensoragg.h include at the top of syscall.c (or sysproc.c):
//   #include "sensoragg.h"
