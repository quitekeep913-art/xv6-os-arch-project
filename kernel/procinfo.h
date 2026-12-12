#ifndef PROCINFO_H
#define PROCINFO_H

#include "kernel/types.h"

struct procinfo {
  int pid;
  int ppid;
  int state;
  char name[16];
  uint64 sz;
  int priority;
  int ticks;
};

struct fd_stats {
  int total;
  int files;    // FD_INODE (regular files / directories)
  int pipes;    // FD_PIPE
  int devices;  // FD_DEVICE (console etc.)
};
struct state_counts {
  int runnable;
  int running;
  int sleeping;
  int zombie;
  int used;
};
#endif