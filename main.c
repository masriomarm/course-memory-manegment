#include "snekobject.h"

int main(void) {
  snek_object_t *foo = new_snek_integer(1);

  snek_object_t *array = new_snek_array(1);
  snek_array_set(array, 0, foo);

  refcount_dec(foo);
  refcount_dec(array);
}
