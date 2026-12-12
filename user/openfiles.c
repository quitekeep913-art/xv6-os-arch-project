#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/procinfo.h"
#include "user/user.h"

int
main(void)
{
  struct fd_stats st;

  if(getopenfiles(&st) < 0){
    printf("openfiles: failed to read open file stats\n");
    exit(1);
  }

  printf("Open File Descriptors (PID %d):\n", getpid());
  printf("  Total   : %d\n", st.total);
  printf("  Files   : %d\n", st.files);
  printf("  Pipes   : %d\n", st.pipes);
  printf("  Devices : %d\n", st.devices);

  exit(0);
}