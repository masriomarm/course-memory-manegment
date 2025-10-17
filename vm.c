#include "vm.h"
#include "snekobject.h"
#include "stack.h"
#include <stddef.h>

void vm_free(vm_t *vm) {
  // ?
  size_t size = vm->frames->count;
  for (size_t indx = 0; indx < size; indx++) {
    frame_t *frame = stack_pop(vm->frames);
    if (frame)
      frame_free(frame);
  }
  stack_free(vm->frames);

  size = vm->objects->count;
  for (size_t indx = 0; indx < size; indx++)
  {
    snek_object_t *obj = stack_pop(vm->objects);
    if (obj)
      snek_object_free(obj);
  }
  stack_free(vm->objects);

  free(vm);
}

// don't touch below this line

vm_t *vm_new() {
  vm_t *vm = malloc(sizeof(vm_t));
  if (vm == NULL) {
    return NULL;
  }

  vm->frames = stack_new(8);
  vm->objects = stack_new(8);
  return vm;
}

void vm_track_object(vm_t *vm, snek_object_t *obj) {
  stack_push(vm->objects, obj);
}

void vm_frame_push(vm_t *vm, frame_t *frame) {
  stack_push(vm->frames, frame);
}

frame_t *vm_new_frame(vm_t *vm) {
  frame_t *frame = malloc(sizeof(frame_t));
  frame->references = stack_new(8);

  vm_frame_push(vm, frame);
  return frame;
}

void frame_free(frame_t *frame) {
  stack_free(frame->references);
  free(frame);
}
