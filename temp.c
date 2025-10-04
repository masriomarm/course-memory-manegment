#include "stdio.h"

int main(void)
{
  int number = 42;
  void *generic_ptr = &number;

  // This doesn't work
  printf("Value of number: %d\n", *generic_ptr);

  // This works: Cast to appropriate type before dereferencing
  printf("Value of number: %d\n", *(int *)generic_ptr);
}
