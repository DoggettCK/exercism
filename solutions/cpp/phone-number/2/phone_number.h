#pragma once

#include <string>

namespace phone_number {

class phone_number {
public:
  explicit phone_number(const std::string &number);
  std::string number() const;
  std::string area_code() const;
  std::string exchange_code() const;
  std::string subscriber_number() const;

private:
  std::string number_;
};

} // namespace phone_number
