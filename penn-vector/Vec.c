#include "./Vec.h"
#include "./panic.h"
#include <stdlib.h>
#include <string.h>

Vec vec_new(size_t initial_capacity, ptr_dtor_fn ele_dtor_fn) {
  Vec vec;
  vec.length = 0;
  vec.capacity = initial_capacity;
  vec.ele_dtor_fn = ele_dtor_fn;
  if (initial_capacity > 0) {
    vec.data = malloc(initial_capacity * sizeof(ptr_t));
    if (vec.data == NULL) {
      panic("malloc failed in vec_new\n");
    }
  } else {
    vec.data = NULL;
  }
  return vec;
}

ptr_t vec_get(Vec* self, size_t index) {
  if (index >= self->length) {
    panic("index out of bounds in vec_get\n");
  }
  return self->data[index];
}

void vec_set(Vec* self, size_t index, ptr_t new_ele) {
  if (index >= self->length) {
    panic("index out of bounds in vec_set\n");
  }
  if (self->ele_dtor_fn != NULL) {
    self->ele_dtor_fn(self->data[index]);
  }
  self->data[index] = new_ele;
}

void vec_push_back(Vec* self, ptr_t new_ele) {
  if (self->length >= self->capacity) {
    if (self->capacity == 0) {
      vec_resize(self, 1);
    } else {
      vec_resize(self, self->capacity * 2);
    }
  }
  self->data[self->length] = new_ele;
  self->length++;
}

bool vec_pop_back(Vec* self) {
  if (self->length == 0) {
    return false;
  }
  self->length--;
  if (self->ele_dtor_fn != NULL) {
    self->ele_dtor_fn(self->data[self->length]);
  }
  return true;
}

void vec_insert(Vec* self, size_t index, ptr_t new_ele) {
  if (index > self->length) {
    panic("index out of bounds in vec_insert\n");
  }
  if (self->length >= self->capacity) {
    if (self->capacity == 0) {
      vec_resize(self, 1);
    } else {
      vec_resize(self, self->capacity * 2);
    }
  }
  if (index < self->length) {
    memmove(&self->data[index + 1], &self->data[index],
            (self->length - index) * sizeof(ptr_t));
  }
  self->data[index] = new_ele;
  self->length++;
}

void vec_erase(Vec* self, size_t index) {
  if (index >= self->length) {
    panic("index out of bounds in vec_erase\n");
  }
  if (self->ele_dtor_fn != NULL) {
    self->ele_dtor_fn(self->data[index]);
  }
  if (index < self->length - 1) {
    memmove(&self->data[index], &self->data[index + 1],
            (self->length - index - 1) * sizeof(ptr_t));
  }
  self->length--;
}

void vec_resize(Vec* self, size_t new_capacity) {
  if (new_capacity <= self->length) {
    return;
  }
  ptr_t* new_data = realloc(self->data, new_capacity * sizeof(ptr_t));
  if (new_data == NULL) {
    panic("realloc failed in vec_resize\n");
  }
  self->data = new_data;
  self->capacity = new_capacity;
}

void vec_clear(Vec* self) {
  if (self->ele_dtor_fn != NULL) {
    for (size_t i = 0; i < self->length; i++) {
      self->ele_dtor_fn(self->data[i]);
    }
  }
  self->length = 0;
}

void vec_destroy(Vec* self) {
  vec_clear(self);
  free(self->data);
  self->data = NULL;
  self->length = 0;
  self->capacity = 0;
}
