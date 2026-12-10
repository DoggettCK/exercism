#include "circular_buffer.h"
#include <errno.h>

static size_t advance_index(size_t index, size_t capacity) {
  return (index + 1) % capacity;
}

circular_buffer_t *new_circular_buffer(size_t capacity) {
  if (capacity <= 0) {
    return NULL;
  }

  circular_buffer_t *buffer = malloc(sizeof(circular_buffer_t));

  if (!buffer) {
    return NULL;
  }

  buffer->values = malloc(capacity * sizeof(buffer_value_t));

  if (!buffer->values) {
    free(buffer);
    return NULL;
  }

  buffer->capacity = capacity;
  buffer->read_index = 0;
  buffer->write_index = 0;
  buffer->count = 0;

  return buffer;
}

void delete_buffer(circular_buffer_t *buffer) {
  if (buffer) {
    free(buffer->values);
    free(buffer);
  }
}

void clear_buffer(circular_buffer_t *buffer) {
  if (buffer) {
    buffer->read_index = 0;
    buffer->write_index = 0;
    buffer->count = 0;
  }
}

int16_t read(circular_buffer_t *buffer, buffer_value_t *read_value) {
  if (!buffer || buffer->count == 0) {
    errno = ENODATA;
    return EXIT_FAILURE;
  }

  *read_value = buffer->values[buffer->read_index];

  buffer->read_index = advance_index(buffer->read_index, buffer->capacity);
  buffer->count--;

  return EXIT_SUCCESS;
}

int16_t write(circular_buffer_t *buffer, buffer_value_t value) {
  if (!buffer || buffer->count == buffer->capacity) {
    errno = ENOBUFS;
    return EXIT_FAILURE;
  }

  buffer->values[buffer->write_index] = value;
  buffer->write_index = advance_index(buffer->write_index, buffer->capacity);
  buffer->count++;

  return EXIT_SUCCESS;
}

int16_t overwrite(circular_buffer_t *buffer, buffer_value_t value) {
  if (!buffer) {
    return EXIT_FAILURE;
  }

  if (buffer->count == buffer->capacity) {
    buffer->read_index = advance_index(buffer->read_index, buffer->capacity);
  } else {
    buffer->count++;
  }

  buffer->values[buffer->write_index] = value;
  buffer->write_index = advance_index(buffer->write_index, buffer->capacity);

  return EXIT_SUCCESS;
}
