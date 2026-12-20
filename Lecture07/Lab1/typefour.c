#include <stdio.h>
// with arguments and with return value
int add(int a, int b){
  return a+b;
}

int mainn(){
  int result = add(8, 7);
  printf("result: %d\n", result);

  return 0;
}
