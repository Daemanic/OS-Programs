#include <stdio.h>
// without arguments but with return value
int fixed_num(void){
  return 85;
}

int main(void){
  int num = fixed_num();
  printf("got: %d\n", num);

  return 0;
}
