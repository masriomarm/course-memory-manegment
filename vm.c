#include "vm.h"
#include <stdlib.h>

vm_t *vm_new() {
  // ?
  vm_t* ret = malloc(sizeof(vm_t));
  if (ret)
  {
    ret->frames = stack_new(8);
    ret->objects = stack_new(8);
  }

  return ret;
}

void vm_free(vm_t *vm) {
  // ?
  if (vm)
  {
    stack_free(vm->frames);
    stack_free(vm->objects);
    free(vm);
  }
}

