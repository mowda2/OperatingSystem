// kernel/main.c — GreenXV6 addition
//
// ADD this call to main() after consoleinit() and before scheduler():
//
//   sensoragg_init();   // GreenXV6 Feature 4: init sensor aggregator
//
// Full context — find this block in main.c:
//
//   consoleinit();
//   printfinit();
//   printf("\n");
//   printf("xv6 kernel is booting\n");
//   printf("\n");
//   kinit();         // physical page allocator
//   kvminit();       // create kernel page table
//   kvminithart();   // turn on paging
//   procinit();      // process table
//   trapinit();      // trap vectors
//   trapinithart();  // install kernel trap vector
//   plicinit();      // set up interrupt controller
//   plicinithart();  // ask PLIC for device interrupts
//   binit();         // buffer cache
//   iinit();         // inode table
//   fileinit();      // file table
//   virtio_disk_init(); // emulated hard disk
//   userinit();      // first user process
//   sensoragg_init();   // GREENXV6: Feature 4 — sensor aggregator  <-- ADD HERE
//   __sync_synchronize();
//   started = 1;
