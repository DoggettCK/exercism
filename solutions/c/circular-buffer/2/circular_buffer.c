#include "circular_buffer.h"
#include <errno.h>
#include <stdlib.h>

circular_buffer_t *new_circular_buffer(size_t capacity) {
  if (capacity <= 0) {
    errno = EINVAL;
    return NULL;
  }

  buffer_value_t *values = calloc(capacity, sizeof *values);

  if (!values) {
    return NULL;
  }

  circular_buffer_t *buffer = malloc(sizeof(*buffer));

  if (!buffer) {
    free(values);
    return NULL;
  }

  *buffer = (circular_buffer_t){.capacity = capacity, .values = values};

  return buffer;
}

void delete_buffer(circular_buffer_t *buffer) {
  if (!buffer) {
    return;
  }

  free(buffer->values);
  free(buffer);
}

void clear_buffer(circular_buffer_t *buffer) {
  if (!buffer) {
    return;
  }
  buffer->read_index = 0;
  buffer->count = 0;
}

int16_t read(circular_buffer_t *buffer, buffer_value_t *value) {
  if (!buffer || !value) {
    errno = EINVAL;
    return EXIT_FAILURE;
  }

  if (buffer->count == 0) {
    errno = ENODATA;
    return EXIT_FAILURE;
  }

  *value = buffer->values[buffer->read_index];
  buffer->read_index = (buffer->read_index + 1) % buffer->capacity;
  buffer->count--;

  return EXIT_SUCCESS;
}

int16_t write(circular_buffer_t *buffer, buffer_value_t value) {
  if (!buffer) {
    errno = EINVAL;
    return EXIT_FAILURE;
  }

  if (buffer->count == buffer->capacity) {
    errno = ENOBUFS;
    return EXIT_FAILURE;
  }

  size_t write_index = (buffer->read_index + buffer->count) % buffer->capacity;

  buffer->values[write_index] = value;
  buffer->count++;

  return EXIT_SUCCESS;
}

int16_t overwrite(circular_buffer_t *buffer, buffer_value_t value) {
  if (!buffer) {
    errno = EINVAL;
    return EXIT_FAILURE;
  }

  if (buffer->count == buffer->capacity) {
    buffer_value_t oldest;
    read(buffer, &oldest);
  }

  return write(buffer, value);
}
