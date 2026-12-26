#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
isnum(char *s)
{
  int i;
  if(s[0] == 0)
    return 0;
  for(i = 0; s[i]; i++){
    if(s[i] < '0' || s[i] > '9' || i >= 9)
      return 0;
  }
  return 1;
}

int
main(int argc, char *argv[])
{
  int n, i, created = 0;

  if(argc != 2){
    printf("Usage: pstest <n>\n");
    exit(1);
  }
  if(!isnum(argv[1]) || (n = atoi(argv[1])) < 1 || n > 5){
    printf("Error: Number of children must be between 1 and 5.\n");
    exit(1);
  }

  printf("Creating %d child processes...\n", n);
  for(i = 0; i < n; i++){
    int pid = fork();
    if(pid < 0){
      printf("Error: fork failed.\n");
      break;                       // still collect existing children
    }
    if(pid == 0){                  // child: never continues the loop
      printf("Child created. PID: %d\n", getpid());
      sleep(200);
      exit(0);
    }
    created++;                     // parent keeps creating
  }

  for(i = 0; i < created; i++)     // wait only AFTER all forks
    wait(0);

  printf("All child processes have terminated.\n");
  exit(0);
}