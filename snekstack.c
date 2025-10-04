#include "snekstack.h"
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

void stack_push(stack_t *stack, void *obj) {
  // ?
  if (stack->count == stack->capacity)
  {
    int multiplier = 2;
    void** new_ptr = realloc(stack->data, multiplier * stack->capacity);
    if (!new_ptr) {
      return;
    } else {
      stack->capacity *= multiplier;
      stack->data = new_ptr;
    }
  }

  stack->data[stack->count] = obj;
  stack->count += 1;
}

// don't touch below this line

stack_t *stack_new(size_t capacity) {
  stack_t *stack = malloc(sizeof(stack_t));
  if (stack == NULL) {
    return NULL;
  }

  stack->count = 0;
  stack->capacity = capacity;
  stack->data = malloc(stack->capacity * sizeof(void *));
  if (stack->data == NULL) {
    free(stack);
    return NULL;
  }

  return stack;
}
