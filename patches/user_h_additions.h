// user/user.h — GreenXV6 additions
//
// ADD these declarations alongside the existing system call declarations
// (near fork(), exit(), etc.):
//
// First, add the struct definition before the function declarations.
// Either include sensoragg.h here or copy the struct inline:

// -- sensor snapshot struct (mirrors kernel/sensoragg.h) --
struct sensor_snapshot {
  int avg_temp;
  int avg_energy;
  int avg_air;
  int total_readings;
};

// -- new syscall declarations --
// Feature 2: energy accounting
uint64 getenergystat(int pid);
int    resetenergystat(void);

// Feature 3: eco scheduling
int    setecomode(int mode);
int    getecomode(void);

// Feature 4: sensor aggregator
int    writesensor(int type, int value);
int    getsensordata(struct sensor_snapshot *snap);
