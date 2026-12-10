#include <cmath>

// daily_rate calculates the daily rate given an hourly rate
double daily_rate(double hourly_rate) { return 8.0 * hourly_rate; }

// apply_discount calculates the price after a discount
double apply_discount(double before_discount, double discount) {
  return before_discount * ((100.0 - discount) / 100.0);
}

// monthly_rate calculates the monthly rate, given an hourly rate and a discount
// The returned monthly rate is rounded up to the nearest integer.
int monthly_rate(double hourly_rate, double discount) {
  double base_rate = 22 * daily_rate(hourly_rate);
  double discounted = apply_discount(base_rate, discount);

  return int(std::ceil(discounted));
}

// days_in_budget calculates the number of workdays given a budget, hourly rate,
// and discount The returned number of days is rounded down (take the floor) to
// the next integer.
int days_in_budget(int budget, double hourly_rate, double discount) {
  int daily = daily_rate(hourly_rate);
  double discounted_daily = apply_discount(daily, discount);

  return int(std::floor(budget / discounted_daily));
}
