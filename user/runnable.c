#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/procinfo.h"
#include "user/user.h"

int
main(void)
{
  struct state_counts sc;

  if(runnable(&sc) < 0){
    printf("runnable: failed to fetch process state counts\n");
    exit(1);
  }

  printf("Process State Summary:\n");
  printf("------------------------\n");
  printf("  RUNNABLE : %d\n", sc.runnable);
  printf("  RUNNING  : %d\n", sc.running);
  printf("  SLEEPING : %d\n", sc.sleeping);
  printf("  ZOMBIE   : %d\n", sc.zombie);
  printf("  ACTIVE   : %d\n", sc.used);

  exit(0);
}