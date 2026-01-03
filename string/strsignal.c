#define _KERNEL
#include <sys/types.h>
#include <signal.h>

const char* strsignal(int sig)
{
  if ((unsigned int)sig < NSIG)
    return sys_siglist[sig];
  else
    return "Unknown signal";
}
