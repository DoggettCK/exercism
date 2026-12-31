#include "meetup.h"

namespace meetup {
using date = boost::gregorian::date;
using days = boost::gregorian::days;
using weeks = boost::gregorian::weeks;
using months = boost::gregorian::months;
using weekdays = boost::date_time::weekdays;
using boost::date_time::Friday;
using boost::date_time::Monday;
using boost::date_time::Saturday;
using boost::date_time::Sunday;
using boost::date_time::Thursday;
using boost::date_time::Tuesday;
using boost::date_time::Wednesday;

namespace {

boost::gregorian::date teenth(date d, weekdays wday) {
  date teenth_date{d.year(), d.month(), 13};

  while (teenth_date.day_of_week() != wday) {
    teenth_date += days{1};
  }

  return teenth_date;
}

date nth(date d, weekdays wday, int n) {
  date nth_date{d.year(), d.month(), 1};

  while (nth_date.day_of_week() != wday) {
    nth_date += days{1};
  }

  nth_date += weeks{n - 1};

  return nth_date;
}

date last(date d, weekdays wday) {
  date last_date{d.year(), d.month(), 1};
  last_date += months{1};
  last_date -= days{1};

  while (last_date.day_of_week() != wday) {
    last_date -= days{1};
  }

  return last_date;
}
} // namespace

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
