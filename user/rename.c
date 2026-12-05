#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int pid = 0;
  char *new_name;

  if(argc == 2){
    pid = 0; // current process
    new_name = argv[1];
  } else if(argc == 3){
    pid = atoi(argv[1]);
    new_name = argv[2];
    if(pid <= 0){
      printf("rename: invalid pid '%s'\n", argv[1]);
      exit(1);
    }
  } else {
    printf("Usage: rename <new_name> OR rename <pid> <new_name>\n");
    exit(1);
  }

  if(new_name[0] == '\0'){
    printf("rename: name cannot be empty\n");
    exit(1);
  }

  if(strlen(new_name) >= 16){
    printf("rename: warning - name exceeds 15 chars, truncating to 15 chars\n");
  }

  if(setname(pid, new_name) < 0){
    if(pid > 0)
      printf("rename: failed to rename pid %d (not found or invalid)\n", pid);
    else
      printf("rename: failed to set process name\n");
    exit(1);
  }

  if(pid > 0)
    printf("PID %d name updated to: %s\n", pid, new_name);
  else
    printf("Current process (PID %d) name updated to: %s\n", getpid(), new_name);

  exit(0);
}