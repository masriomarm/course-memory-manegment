#include "vm.h"
#include "snekobject.h"
#include "stack.h"
#include <stddef.h>

void mark(vm_t *vm) {
  // ?
  size_t size_frames = vm->frames->count;
  for (size_t indx = 0; indx < size_frames; indx++) {
    frame_t *frame = vm->frames->data[indx];
    size_t size_references = frame->references->count;
    for (size_t indx_ref = 0 ; indx_ref < size_references; indx_ref++)
    {
      snek_object_t* obj = frame->references->data[indx_ref];
      obj->is_marked = true;
    }
  }
}

// don't touch below this line

void frame_reference_object(frame_t *frame, snek_object_t *obj) {
  stack_push(frame->references, obj);
}

vm_t *vm_new() {
  vm_t *vm = malloc(sizeof(vm_t));
  if (vm == NULL) {
    return NULL;
  }

  vm->frames = stack_new(8);
  vm->objects = stack_new(8);
  return vm;
}

void vm_free(vm_t *vm) {
  // Free the stack frames, and then their container
  for (int i = 0; i < vm->frames->count; i++) {
    frame_free(vm->frames->data[i]);
  }
  stack_free(vm->frames);

  // Free the objects, and then their container
  for (int i = 0; i < vm->objects->count; i++) {
    snek_object_free(vm->objects->data[i]);
  }
  stack_free(vm->objects);

  free(vm);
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

void vm_track_object(vm_t *vm, snek_object_t *obj) {
  stack_push(vm->objects, obj);
}
