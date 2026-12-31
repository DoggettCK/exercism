#pragma once

#include <string>

namespace robot_name {

class robot {
public:
  robot();
  std::string name() const;
  void reset();

private:
  std::string robot_name;
};

} // namespace robot_name
