#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int main_pid = getpid();
  int main_ppid = getppid();

  printf("Current Process -> PID: %d | PPID: %d\n\n", main_pid, main_ppid);
  printf("Process Tree:\n");
  printf("`-- [parent/shell] PPID=%d\n", main_ppid);
  printf("    `-- [ppid] PID=%d (current)\n", main_pid);

  int c1 = fork();
  if(c1 == 0){
    int child1_pid = getpid();
    int child1_ppid = getppid();
    printf("        |-- [child_1] PID=%d PPID=%d\n", child1_pid, child1_ppid);

    int c2 = fork();
    if(c2 == 0){
      printf("        |   `-- [grandchild] PID=%d PPID=%d\n", getpid(), getppid());
      exit(0);
    }
    wait(0);
    exit(0);
  }
  wait(0);

  int c3 = fork();
  if(c3 == 0){
    printf("        `-- [child_2] PID=%d PPID=%d\n", getpid(), getppid());
    exit(0);
  }
  wait(0);

  exit(0);
}