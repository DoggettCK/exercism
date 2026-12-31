#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace circular_buffer {

template <typename T> class circular_buffer {
public:
  circular_buffer(size_t capacity)
      : values_(capacity), read_index_(0), count_(0), capacity_(capacity) {}
  void write(T value);
  void overwrite(T value);
  void clear();
  T read();

private:
  std::vector<T> values_;
  size_t read_index_;
  size_t count_;
  size_t capacity_;
  size_t read_index;
};

// implementation
template <typename T> void circular_buffer<T>::write(T value) {
  if (count_ == capacity_) {
    throw std::domain_error("Buffer is full");
  }

  std::size_t write_index = (read_index_ + count_) % capacity_;
  values_[write_index] = value;
  ++count_;
}

template <typename T> void circular_buffer<T>::overwrite(T value) {
  if (count_ == capacity_) {
    T _ = read();
  }

  write(value);
}

template <typename T> void circular_buffer<T>::clear() {
  count_ = 0;
  read_index_ = 0;
}

template <typename T> T circular_buffer<T>::read() {
  if (count_ == 0) {
    throw std::domain_error("Buffer is empty");
  }

  T value = values_[read_index_];
  read_index_ = (read_index_ + 1) % capacity_;
  --count_;

  return value;
}

//
} // namespace circular_buffer
