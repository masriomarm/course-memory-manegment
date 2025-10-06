#include <stdlib.h>

#include "snekobject.h"

snek_object_t *new_snek_integer(int value) {
  // ?
  snek_object_t* ret = malloc(sizeof(snek_object_t));
  if (ret) {
    ret->kind = INTEGER;
    ret->data.v_int = value;
  }

  return ret;
}
