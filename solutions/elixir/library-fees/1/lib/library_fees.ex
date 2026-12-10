defmodule LibraryFees do
  def datetime_from_string(string) do
    NaiveDateTime.from_iso8601!(string)
  end

  def before_noon?(datetime) do
    datetime.hour < 12
  end

  def return_date(checkout_datetime) do
    days_left = if before_noon?(checkout_datetime), do: 28, else: 29

    checkout_datetime
    |> NaiveDateTime.to_date()
    |> Date.add(days_left)
  end

  def days_late(planned_return_date, actual_return_datetime) do
    actual_return_datetime
    |> NaiveDateTime.to_date()
    |> Date.diff(planned_return_date)
    |> max(0)
  end

  def monday?(datetime) do
    datetime
    |> NaiveDateTime.to_date()
    |> Date.day_of_week()
    |> Kernel.==(1)
  end

  def calculate_late_fee(checkout, return, rate) do
    planned_return_date =
      checkout
      |> datetime_from_string()
      |> return_date()

    actual_return_datetime =
      return
      |> datetime_from_string()

    days_late = days_late(planned_return_date, actual_return_datetime)

    discount_rate = if monday?(actual_return_datetime), do: rate / 2, else: rate

    if days_late <= 0 do
      0
    else
      floor(days_late * discount_rate)
    end
  end
end
