#include "meetup.h"

namespace meetup {

namespace {
using date = boost::gregorian::date;
using days = boost::gregorian::days;
using weeks = boost::gregorian::weeks;
using weekdays = boost::date_time::weekdays;

date on_or_after(date d, weekdays w) {
  while (d.day_of_week() != w) {
    d += days{1};
  }

  return d;
}

date teenth(date month_start, weekdays w) {
  return on_or_after(month_start + days{12}, w);
}

date nth(date month_start, weekdays w, int n) {
  return on_or_after(month_start, w) + weeks{n - 1};
}

date last(date month_start, weekdays w) {
  return on_or_after(month_start.end_of_month() - days{6}, w);
}
} // namespace

using boost::gregorian::Friday;
using boost::gregorian::Monday;
using boost::gregorian::Saturday;
using boost::gregorian::Sunday;
using boost::gregorian::Thursday;
using boost::gregorian::Tuesday;
using boost::gregorian::Wednesday;

date scheduler::monteenth() const { return teenth(month_start_, Monday); }
date scheduler::tuesteenth() const { return teenth(month_start_, Tuesday); }
date scheduler::wednesteenth() const { return teenth(month_start_, Wednesday); }
date scheduler::thursteenth() const { return teenth(month_start_, Thursday); }
date scheduler::friteenth() const { return teenth(month_start_, Friday); }
date scheduler::saturteenth() const { return teenth(month_start_, Saturday); }
date scheduler::sunteenth() const { return teenth(month_start_, Sunday); }

date scheduler::first_monday() const { return nth(month_start_, Monday, 1); }
date scheduler::first_tuesday() const { return nth(month_start_, Tuesday, 1); }
date scheduler::first_wednesday() const {
  return nth(month_start_, Wednesday, 1);
}
date scheduler::first_thursday() const {
  return nth(month_start_, Thursday, 1);
}
date scheduler::first_friday() const { return nth(month_start_, Friday, 1); }
date scheduler::first_saturday() const {
  return nth(month_start_, Saturday, 1);
}
date scheduler::first_sunday() const { return nth(month_start_, Sunday, 1); }

date scheduler::second_monday() const { return nth(month_start_, Monday, 2); }
date scheduler::second_tuesday() const { return nth(month_start_, Tuesday, 2); }
date scheduler::second_wednesday() const {
  return nth(month_start_, Wednesday, 2);
}
date scheduler::second_thursday() const {
  return nth(month_start_, Thursday, 2);
}
date scheduler::second_friday() const { return nth(month_start_, Friday, 2); }
date scheduler::second_saturday() const {
  return nth(month_start_, Saturday, 2);
}
date scheduler::second_sunday() const { return nth(month_start_, Sunday, 2); }

date scheduler::third_monday() const { return nth(month_start_, Monday, 3); }
date scheduler::third_tuesday() const { return nth(month_start_, Tuesday, 3); }
date scheduler::third_wednesday() const {
  return nth(month_start_, Wednesday, 3);
}
date scheduler::third_thursday() const {
  return nth(month_start_, Thursday, 3);
}
date scheduler::third_friday() const { return nth(month_start_, Friday, 3); }
date scheduler::third_saturday() const {
  return nth(month_start_, Saturday, 3);
}
date scheduler::third_sunday() const { return nth(month_start_, Sunday, 3); }

date scheduler::fourth_monday() const { return nth(month_start_, Monday, 4); }
date scheduler::fourth_tuesday() const { return nth(month_start_, Tuesday, 4); }
date scheduler::fourth_wednesday() const {
  return nth(month_start_, Wednesday, 4);
}
date scheduler::fourth_thursday() const {
  return nth(month_start_, Thursday, 4);
}
date scheduler::fourth_friday() const { return nth(month_start_, Friday, 4); }
date scheduler::fourth_saturday() const {
  return nth(month_start_, Saturday, 4);
}
date scheduler::fourth_sunday() const { return nth(month_start_, Sunday, 4); }

date scheduler::last_monday() const { return last(month_start_, Monday); }
date scheduler::last_tuesday() const { return last(month_start_, Tuesday); }
date scheduler::last_wednesday() const { return last(month_start_, Wednesday); }
date scheduler::last_thursday() const { return last(month_start_, Thursday); }
date scheduler::last_friday() const { return last(month_start_, Friday); }
date scheduler::last_saturday() const { return last(month_start_, Saturday); }
date scheduler::last_sunday() const { return last(month_start_, Sunday); }

} // namespace meetup
