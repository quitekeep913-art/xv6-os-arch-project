#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int pid = getpid();
  int ppid = getppid();

  printf("[Main] PID: %d | PPID: %d\n", pid, ppid);

  int cid = fork();
  if(cid < 0){
    printf("ppid: fork failed\n");
    exit(1);
  }

  if(cid == 0){
    // Child runs first so its output doesn't collide with parent
    printf("[Child before parent exit] PID: %d | PPID: %d\n", getpid(), getppid());

    // Wait while parent exits
    pause(15);

    printf("[Child after parent exit]  PID: %d | PPID: %d\n", getpid(), getppid());
    exit(0);
  } else {
    // Let child print its initial line first
    pause(3);
    printf("[Parent] Spawned Child PID: %d, exiting now...\n", cid);
    pause(2);
    exit(0);
  }
}