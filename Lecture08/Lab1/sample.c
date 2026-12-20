#include <stdio.h>

struct PCB {
  int pid;
  char state;

  int pc;
  int cpu_register[4];
  int burst_time;
};

int main() {
  struct PCB process_table[3] = {
  {101, 'X', 0x4000, {10,20,30,40}, 50},
  {102, 'R', 0x5000, {0,0,0,0}, 30},
  {103, 'W', 0x6000, {99,88,77,66}, 80}
  };

  printf("~ OS_Kernel_Process_Table ~\n");
  printf("PID | State | ProgramCounter | Burst\n");
  printf("-------------------------------------\n");

  for (int i=0; i<3; i++){
    printf("%-3d |   %c   |     0x%-4X     | %d\n",
       process_table[i].pid,
       process_table[i].state,
       process_table[i].pc,
       process_table[i].burst_time);
  }

  return 0;
}
