#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace circular_buffer {

template <typename T> class circular_buffer {
public:
  explicit circular_buffer(std::size_t capacity) : values_(capacity) {}

  T read();
  void write(T value);
  void overwrite(T value);
  void clear() noexcept;

private:
  bool empty() const noexcept { return count_ == 0; }
  bool full() const noexcept { return count_ == values_.size(); }

  std::vector<T> values_;
  size_t read_index_ = 0;
  size_t count_ = 0;
};

// implementation
template <typename T> T circular_buffer<T>::read() {
  if (empty()) {
    throw std::domain_error("circular_buffer: read from empty buffer");
  }

  T value = std::move(values_[read_index_]);
  read_index_ = (read_index_ + 1) % values_.size();
  --count_;

  return value;
}

template <typename T> void circular_buffer<T>::write(T value) {
  if (full()) {
    throw std::domain_error("circular_buffer: write to full buffer");
  }

  values_[(read_index_ + count_) % values_.size()] = std::move(value);
  ++count_;
}

template <typename T> void circular_buffer<T>::overwrite(T value) {
  if (full()) {
    read();
  }

  write(std::move(value));
}

template <typename T> void circular_buffer<T>::clear() noexcept {
  count_ = 0;
  read_index_ = 0;
}

//
} // namespace circular_buffer
