#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

// simplied function
void calculate_sum(int a, int b, int id){
  int total = a+b;
  printf("(child process %d) math: %d + %d = %d\n", id, a, b, total);
}

int main(){
  pid_t pid1, pid2, pid3;
  printf("~ (parent process) forking children to perform parallel calculations ~\n\n");
 
  // process one
  pid1 = fork();
  if (pid1 == 0){
    calculate_sum(10, 5, 1);
    return 0;
  }

  // process two
  pid2 = fork();
  if (pid2 == 0){
    calculate_sum(50, 25, 2);
    return 0;
  }

  // process three
  pid3 = fork();
  if (pid3 == 0){
    calculate_sum(100, 200, 3);
    return 0;
  }

  // waiting for all three children
  wait(NULL);
  wait(NULL);
  wait(NULL);

  printf("\n~ (parent process) all children finished their work ~");
  return 0;
}
