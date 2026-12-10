defmodule RemoteControlCar do
  @enforce_keys [:nickname]
  defstruct battery_percentage: 100,
            distance_driven_in_meters: 0,
            nickname: "none"

  def new() do
    %RemoteControlCar{nickname: "none"}
  end

  def new(nickname) do
    %RemoteControlCar{nickname: nickname}
  end

  def display_distance(%RemoteControlCar{distance_driven_in_meters: distance}) do
    case distance do
      1 -> "1 meter"
      n -> "#{n} meters"
    end
  end

  def display_battery(%RemoteControlCar{battery_percentage: battery_percentage}) do
    case battery_percentage do
      0 -> "Battery empty"
      n -> "Battery at #{n}%"
    end
  end

  def drive(%RemoteControlCar{battery_percentage: 0} = remote_car), do: remote_car

  def drive(%RemoteControlCar{} = remote_car) do
    %RemoteControlCar{
      remote_car
      | battery_percentage: max(0, remote_car.battery_percentage - 1),
        distance_driven_in_meters: remote_car.distance_driven_in_meters + 20
    }
  end
end
