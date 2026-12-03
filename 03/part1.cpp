#include <algorithm>
#include <print>
#include <mdspan>

int main(void)
{
  // Create a 2D mdspan from data
  char data[]
  {
    #embed "data.dat" suffix(, 0)
  };

  int rows = std::ranges::count(data, data + sizeof(data), '\n') + 1;
  int cols = std::string_view(data).find("\n") + 1;

  std::layout_stride::mapping<std::dextents<std::size_t, 2>> mapping;
  auto map = std::mdspan(data, rows, cols);
  auto submap = std::submdspan(map, std::full_extent, std::pair{0, cols - 1});

  // Count squares
  int count = 0;
  for (int i = 0; i < submap.extent(0); i++)
  {
    for (int j = 0; j < submap.extent(1); j++)
    {
      for (int l = 1; i + l < submap.extent(0) && j + l < submap.extent(1); l++)
      {
          if (submap[i, j] & submap[i + l, j] & submap[i + l, j + l] & submap[i, j + l] == '#')
            count++;
      }
    }
  }
  std::println("count: {}", count);

  return 0;
}