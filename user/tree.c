#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/procinfo.h"
#include "user/user.h"

struct procinfo procs[NPROC];
int nprocs;

static char *states[] = {"UNUSED", "USED", "SLEEPING",
                         "RUNNABLE", "RUNNING", "ZOMBIE"};

static int
find_idx(int pid)
{
  for(int i = 0; i < nprocs; i++)
    if(procs[i].pid == pid)
      return i;
  return -1;
}

static void
print_tree(int pid, int depth, int *is_last)
{
  int idx = find_idx(pid);
  if(idx < 0) return;

  struct procinfo *p = &procs[idx];

  
  for(int i = 0; i < depth; i++){
    if(i < depth - 1){
      if(is_last[i]) printf("    ");
      else            printf("|   ");
    } else {
      if(is_last[i]) printf("`-- ");
      else            printf("|-- ");
    }
  }

  printf("%s (PID=%d, PPID=%d) [%s]\n",
         p->name, p->pid, p->ppid, states[p->state]);

  
  int children[NPROC];
  int nchild = 0;
  for(int i = 0; i < nprocs; i++)
    if(procs[i].ppid == pid)
      children[nchild++] = procs[i].pid;

  // recursion
  for(int i = 0; i < nchild; i++){
    int new_chain[NPROC];
    for(int j = 0; j < depth; j++)
      new_chain[j] = is_last[j];
    new_chain[depth] = (i == nchild - 1) ? 1 : 0;
    print_tree(children[i], depth + 1, new_chain);
  }
}

int
main(int argc, char *argv[])
{
  
  nprocs = getprocs(procs, NPROC);
  if(nprocs < 0){
    printf("pstree: getprocs failed\n");
    exit(1);
  }
  if(nprocs == 0){
    printf("pstree: no processes found\n");
    exit(1);
  }

  printf("\nProcess Tree:\n\n");

  int root = -1;
  for(int i = 0; i < nprocs; i++){
    if(procs[i].ppid == 0){
      root = procs[i].pid;
      break;
    }
  }

  if(root < 0){
    printf("No root found\n");
    exit(1);
  }

  int chain[NPROC] = {0};
  print_tree(root, 0, chain);

  printf("\nTotal processes: %d\n", nprocs);
  exit(0);
}