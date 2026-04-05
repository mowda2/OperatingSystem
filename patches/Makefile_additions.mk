# Makefile — GreenXV6 additions
#
# STEP 1: Add sensoragg.o to the OBJS list.
# Find the OBJS = \ block and add:
#   $K/sensoragg.o \
#
# Example (find a similar line and add after it):
#   $K/pipe.o \
#   $K/sensoragg.o \     <-- ADD THIS
#   $K/printf.o \
#
#
# STEP 2: Add user programs to UPROGS list.
# Find the UPROGS = \ block and add:
#   $U/_energy_monitor\
#   $U/_eco_demo\
#   $U/_sensor_sim\
#   $U/_sensor_read\
#
# The Makefile already knows how to build $U/_foo from $U/foo.c
# so no extra build rules are needed.
