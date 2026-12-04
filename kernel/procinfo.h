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

#endif
