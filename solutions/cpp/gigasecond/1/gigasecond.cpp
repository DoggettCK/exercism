#include "gigasecond.h"

namespace gigasecond {
namespace {
constexpr long gigasecond_in_seconds = 1'000'000'000;
}

boost::posix_time::ptime advance(const boost::posix_time::ptime &start) {
  return start + boost::posix_time::seconds(gigasecond_in_seconds);
}
} // namespace gigasecond
