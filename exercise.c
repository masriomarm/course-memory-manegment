#include "snekstack.h"
#include "stdlib.h"

void scary_double_push(stack_t *s) {
  // ?
  stack_push(s, (void*)1337);

  int* temp = malloc(sizeof(int));
  if(!temp) return;

  *temp = 1024;

  stack_push(s, temp);
}
