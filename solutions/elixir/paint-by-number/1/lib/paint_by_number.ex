defmodule PaintByNumber do
  import Math

  def palette_bit_size(color_count) do
    1..32
    |> Stream.map(&pow(2, &1))
    |> Enum.find_index(&(&1 >= color_count))
    |> Kernel.+(1)
  end

  def empty_picture(), do: <<>>

  def test_picture(), do: <<0::2, 1::2, 2::2, 3::2>>

  def prepend_pixel(picture, color_count, pixel_color_index) do
    bit_size = palette_bit_size(color_count)

    <<pixel_color_index::size(bit_size), picture::bitstring>>
  end

  def get_first_pixel(<<>>, _), do: nil

  def get_first_pixel(picture, color_count) do
    bit_size = palette_bit_size(color_count)

    <<pixel::size(bit_size), _::bitstring>> = picture

    pixel
  end

  def drop_first_pixel(<<>>, _), do: <<>>

  def drop_first_pixel(picture, color_count) do
    bit_size = palette_bit_size(color_count)

    <<_::size(bit_size), dropped::bitstring>> = picture

    dropped
  end

  def concat_pictures(picture1, picture2) do
    <<picture1::bitstring, picture2::bitstring>>
  end
end
