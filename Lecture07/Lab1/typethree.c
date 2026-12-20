#include <stdio.h>
// with arguments and no return value
void print_sum(int a, int b){
  printf("sum: %d\n", a+b);
}

int main(void){
  print_sum(5, 21);

  return 0;
}
