// kernel/defs.h — GreenXV6 additions
//
// ADD these lines to kernel/defs.h in the appropriate sections.
//
// --- In the "proc.c" section ---
// (find the block of proc.c prototypes, add alongside them)
//
//   extern int  eco_mode;            // Feature 3: eco scheduling flag
//
// --- New section: sensoragg.c ---
// (add a new block like the other sections)
//
// // sensoragg.c
// void            sensoragg_init(void);
// int             sensoragg_write(int, int);
// int             sensoragg_read(struct sensor_snapshot*);
//
// NOTE: struct sensor_snapshot is defined in sensoragg.h.
// Make sure #include "sensoragg.h" appears before defs.h wherever
// these prototypes are used, or forward-declare the struct.
//
// Simplest approach: at the top of kernel/defs.h, add:
//   struct sensor_snapshot;   // forward declaration
