defmodule NameBadge do
  def print(id, name, department) do
    id_formatted =
      if is_nil(id) do
        nil
      else
        "[#{id}]"
      end

    department_formatted =
      if is_nil(department) do
        "OWNER"
      else
        String.upcase(department)
      end

    [id_formatted, name, department_formatted]
    |> Enum.reject(&is_nil/1)
    |> Enum.join(" - ")
  end
end
