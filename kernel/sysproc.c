#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"
#include "procinfo.h"
#include "sleeplock.h"
#include "fs.h"
#include "file.h"
uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0; // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if (t == SBRK_EAGER || n < 0) {
    if (growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if (addr + n < addr)
      return -1;
    if (addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if (n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while (ticks - ticks0 < n) {
    if (killed(myproc())) {
      release(&tickslock);
      return -1;
    }
    sleep_prepare(&ticks);
    release(&tickslock);
    sleep();
    acquire(&tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}
extern struct proc proc[];

uint64
sys_ps(void)
{
  static char *states[] = {
    [UNUSED]    "unused",
    [USED]      "used",
    [SLEEPING]  "sleep ",
    [RUNNABLE]  "runble",
    [RUNNING]   "run   ",
    [ZOMBIE]    "zombie"
  };
   struct proc *p;
  // ADD: table header
  printk("\nPID\tPPID\tMEM(KB)\tSTATE\t\tNAME\n");
  printk("------------------------------------------------------\n");
  for(p = proc; p < &proc[NPROC]; p++){
    acquire(&p->lock);
    if(p->state != UNUSED){
      int ppid = p->parent ? p->parent->pid : 0;
      printk("%d\t%d\t%d\t%s\t%s\n", p->pid, ppid, (int)(p->sz / 1024), states[p->state], p->name);
    }
    release(&p->lock);
  }
  return 0;
}
uint64
sys_getsyscount(void)
{
  return myproc()->syscall_count;
}
uint64
sys_freemem(void)
{
  return freemem_count();
}
uint64
sys_getppid(void)
{
  struct proc *p = myproc();
  if(p->parent){
    return p->parent->pid;
  }
  return 0; // if there no parent
}
uint64
sys_halt(void)
{
  // QEMU Test Device memory address
  *(volatile uint32 *) 0x100000 = 0x5555; 

  return 0; 
}
uint64
sys_setname(void)
{
  int pid;
  char name[16];
  struct proc *p;

  argint(0, &pid);
  if(argstr(1, name, sizeof(name)) < 0)
    return -1;

  // Reject empty names
  if(name[0] == '\0')
    return -1;

  // Rename current process when pid <= 0
  if(pid <= 0){
    p = myproc();
    acquire(&p->lock);
    safestrcpy(p->name, name, sizeof(p->name));
    release(&p->lock);
    return 0;
  }

  // Rename target process by PID
  for(p = proc; p < &proc[NPROC]; p++){
    acquire(&p->lock);
    if(p->state != UNUSED && p->pid == pid){
      safestrcpy(p->name, name, sizeof(p->name));
      release(&p->lock);
      return 0;
    }
    release(&p->lock);
  }

  return -1;
}
uint64
sys_getopenfiles(void)
{
  uint64 addr;
  struct fd_stats st = {0, 0, 0, 0};
  struct proc *p = myproc();
  struct file *f;

  argaddr(0, &addr);

  acquire(&p->lock);
  for(int i = 0; i < NOFILE; i++){
    f = p->ofile[i];
    if(f != 0){
      st.total++;
      if(f->type == FD_INODE)
        st.files++;
      else if(f->type == FD_PIPE)
        st.pipes++;
      else if(f->type == FD_DEVICE)
        st.devices++;
    }
  }
  release(&p->lock);

  if(copyout(p->pagetable, p->sz, addr, (char *)&st, sizeof(st)) < 0)
    return -1;

  return st.total;
}
uint64
sys_getcpuid(void)
{
  int id;
  // Disable interrupts to safely read CPU core ID
  push_off(); 
  id = cpuid();
  // Enable interrupts back
  pop_off();  

  return id;
}
uint64
sys_runnable(void)
{
  uint64 addr;
  struct state_counts sc = {0, 0, 0, 0, 0};
  struct proc *p;

  argaddr(0, &addr);

  for(p = proc; p < &proc[NPROC]; p++){
    acquire(&p->lock);
    if(p->state != UNUSED){
      sc.used++;
      if(p->state == RUNNABLE)
        sc.runnable++;
      else if(p->state == RUNNING)
        sc.running++;
      else if(p->state == SLEEPING)
        sc.sleeping++;
      else if(p->state == ZOMBIE)
        sc.zombie++;
    }
    release(&p->lock);
  }

  if(copyout(myproc()->pagetable, myproc()->sz, addr, (char *)&sc, sizeof(sc)) < 0)
    return -1;

  return sc.runnable;
}
uint64
sys_getsatp(void)
{
  // Read and return the RISC-V hardware 'satp' register
  return r_satp();
}
uint64
sys_getprocs(void)
{
  uint64 addr;
  int max, n = 0;
  struct proc *p;
  struct procinfo info;

  argaddr(0, &addr);
  argint(1, &max);
  if(max <= 0)
    return 0;

  for(p = proc; p < &proc[NPROC]; p++){
    acquire(&p->lock);
    if(p->state == UNUSED){
      release(&p->lock);
      continue;
    }
    if(n >= max){
      release(&p->lock);
      break;
    }
    info.pid = p->pid;
    info.ppid = p->parent ? p->parent->pid : 0;
    info.state = p->state;
    safestrcpy(info.name, p->name, sizeof(info.name));
    info.sz = p->sz;
    info.priority = 0;
    info.ticks = 0;
    release(&p->lock);

    if(copyout(myproc()->pagetable, myproc()->sz, addr + (uint64)n * sizeof(info), (char *)&info, sizeof(info)) < 0){
      return -1;
    }
    n++;
  }
  return n;
}