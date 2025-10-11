#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "snekobject.h"

void refcount_dec(snek_object_t *obj) {
  // ?
  if (obj) {
    switch (obj->kind) {
    case VECTOR3:
    case ARRAY:
    case INTEGER:
    case FLOAT:
    case STRING:
      break;
    }
    obj->refcount--;
    if (!obj->refcount) {
      refcount_free(obj);
    }
  }
}

void refcount_free(snek_object_t *obj) {
  // ?
  if (obj) {
    switch (obj->kind) {

    case INTEGER:
    case FLOAT: {
      free(obj);
    } break;
    case STRING: {
      free(obj->data.v_string);
      free(obj);
    } break;

    case VECTOR3: {
      {
        refcount_dec(obj->data.v_vector3.x);
        refcount_dec(obj->data.v_vector3.y);
        refcount_dec(obj->data.v_vector3.z);
      }
      free(obj);
    } break;
    case ARRAY: {
      {
        for (size_t index = 0; index < obj->data.v_array.size; index++)
          refcount_dec(obj->data.v_array.elements[index]);
      }
      free(obj->data.v_array.elements);
      free(obj);
    } break;
    default:
      break;
    }
  }
}

void refcount_inc(snek_object_t *obj) {
  // ?
  if (obj) {
    obj->refcount++;
  }
}

snek_object_t *_new_snek_object() {
  // ?
  snek_object_t* obj = malloc(sizeof(snek_object_t));
  if (obj)
  {
    memset(obj, 0, sizeof(snek_object_t));
    obj->refcount = 1;
  }

  return obj;
}

snek_object_t *snek_add(snek_object_t *a, snek_object_t *b) {
  // ?
  if (!a || !b) {
    return NULL;
  }

  snek_object_t *ret = NULL;

  switch (a->kind) {
  case INTEGER: {
    switch (b->kind) {
    case INTEGER: {
      int temp = a->data.v_int + b->data.v_int;
      ret = new_snek_integer(temp);
    } break;
    case FLOAT: {
      float temp = a->data.v_int + b->data.v_float;
      ret = new_snek_float(temp);
    } break;

    // invalid operations.
    case STRING:
    case VECTOR3:
    case ARRAY:
      break;
    }
  } break;

  case FLOAT: {
    switch (b->kind) {
    case INTEGER: {
      float temp = a->data.v_float + b->data.v_int;
      ret = new_snek_integer(temp);
    } break;
    case FLOAT: {
      float temp = a->data.v_float + b->data.v_float;
      ret = new_snek_float(temp);
    } break;

    // invalid operations.
    case STRING:
    case VECTOR3:
    case ARRAY:
      break;
    }
  } break;

  case STRING: {
    switch (b->kind) {
    case STRING: {
      size_t lenA = strlen(a->data.v_string);
      size_t lenB = strlen(b->data.v_string);
      size_t combined_len = lenA + lenB + 1;
      char *combined_string = malloc(combined_len);
      if (combined_string == NULL) {
        return NULL;
      }

      strcpy(combined_string, a->data.v_string);

      strcat(combined_string, b->data.v_string);

      ret = new_snek_string(combined_string);
      free(combined_string);
    } break;

      // invalid operations
    case INTEGER:
    case FLOAT:
    case VECTOR3:
    case ARRAY:
      break;
    }
  } break;

  case VECTOR3: {
    switch (b->kind) {
    case VECTOR3: {
      snek_object_t *x = snek_add(a->data.v_vector3.x, b->data.v_vector3.x);
      snek_object_t *y = snek_add(a->data.v_vector3.y, b->data.v_vector3.y);
      snek_object_t *z = snek_add(a->data.v_vector3.z, b->data.v_vector3.z);
      ret = new_snek_vector3(x, y, z);
    } break;

    // invalid operations
    case INTEGER:
    case FLOAT:
    case STRING:
    case ARRAY:
      break;
    }
  } break;

  case ARRAY: {
    switch (b->kind) {
    case ARRAY: {
      ret = new_snek_array(a->data.v_array.size + b->data.v_array.size);
      for (size_t index = 0; index < a->data.v_array.size; index++) {
        snek_array_set(ret, index, snek_array_get(a, index));
      }
      for (size_t index = a->data.v_array.size; index < b->data.v_array.size;
           index++) {
        snek_array_set(ret, index, snek_array_get(b, index));
      }
    } break;

    // invalid operations
    case INTEGER:
    case FLOAT:
    case STRING:
    case VECTOR3:
      break;
    }
  } break;
  }
  return ret;
}

// don't touch below this line

int snek_length(snek_object_t *obj) {
  if (obj == NULL) {
    return -1;
  }

  switch (obj->kind) {
  case INTEGER:
    return 1;
  case FLOAT:
    return 1;
  case STRING:
    return strlen(obj->data.v_string);
  case VECTOR3:
    return 3;
  case ARRAY:
    return obj->data.v_array.size;
  default:
    return -1;
  }
}

snek_object_t *new_snek_array(size_t size) {
  snek_object_t *obj = _new_snek_object();

  snek_object_t **elements = calloc(size, sizeof(snek_object_t *));
  if (elements == NULL) {
    free(obj);
    return NULL;
  }

  obj->kind = ARRAY;
  obj->data.v_array = (snek_array_t){.size = size, .elements = elements};
  return obj;
}

bool snek_array_set(snek_object_t *array, size_t index, snek_object_t *value) {
  if (array == NULL || value == NULL) {
    return false;
  }

  if (array->kind != ARRAY) {
    return false;
  }

  if (index >= array->data.v_array.size) {
    return false;
  }

  // Set the value directly now (already checked size constraint)
  snek_object_t* obj_old = array->data.v_array.elements[index];
  if (obj_old) {
    refcount_dec(obj_old);
  }
  refcount_inc(value);
  array->data.v_array.elements[index] = value;
  return true;
}

snek_object_t *snek_array_get(snek_object_t *array, size_t index) {
  if (array == NULL) {
    return NULL;
  }

  if (array->kind != ARRAY) {
    return NULL;
  }

  if (index >= array->data.v_array.size) {
    return NULL;
  }

  // Get the value directly now (already checked size constraint)
  return array->data.v_array.elements[index];
}

snek_object_t *new_snek_vector3(
    snek_object_t *x, snek_object_t *y, snek_object_t *z
) {
  if (x == NULL || y == NULL || z == NULL) {
    return NULL;
  }

  snek_object_t *obj = _new_snek_object();

  obj->kind = VECTOR3;
  x->refcount++;
  y->refcount++;
  z->refcount++;
  obj->data.v_vector3 = (snek_vector_t){.x = x, .y = y, .z = z};

  return obj;
}

snek_object_t *new_snek_integer(int value) {
  snek_object_t *obj = _new_snek_object();

  obj->kind = INTEGER;
  obj->data.v_int = value;
  return obj;
}

snek_object_t *new_snek_float(float value) {
  snek_object_t *obj = _new_snek_object();

  obj->kind = FLOAT;
  obj->data.v_float = value;
  return obj;
}

snek_object_t *new_snek_string(char *value) {
  snek_object_t *obj = _new_snek_object();

  int len = strlen(value);
  char *dst = malloc(len + 1);
  if (dst == NULL) {
    free(obj);
    return NULL;
  }

  strcpy(dst, value);

  obj->kind = STRING;
  obj->data.v_string = dst;
  return obj;
}
