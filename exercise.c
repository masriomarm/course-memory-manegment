#include "snekstack.h"
#include "stdlib.h"
#include <string.h>

void stack_push_multiple_types(stack_t *s) {
  // ?
  float* ptr_float = malloc(sizeof(float));
  if(!ptr_float)
    return;
  *ptr_float = 3.14;
  stack_push(s, ptr_float);

  char* temp = "Sneklang is blazingly slow!";
  char* ptr_char = malloc(strlen(temp));
  if(!ptr_char)
  {
    free(ptr_float);
    return;
  }
  strcpy(ptr_char, temp);
  stack_push(s, ptr_char);

  return;
}
