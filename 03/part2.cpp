#include <algorithm>
#include <print>
#include <mdspan>

template<typename T>
int count_squares(T submap, int i, int j)
{
  int count = 0;
  
  if (submap[i, j] == '#')
  {
    // Check all possible corners
    for (int i2 = 0; i2 < submap.extent(0); i2++)
    {
      for (int j2 = 0; j2 < submap.extent(1); j2++)
      {
        if (i == i2 && j == j2)
          continue;

        auto v = std::make_pair(i2 - i, j2 - j);
        bool valid = true;
        int new_i = i;
        int new_j = j;
        for (int n = 0; n < 3; n++)
        {
          new_i += v.first;
          new_j += v.second;
          if (new_i < 0 || new_j < 0 || new_i >= submap.extent(0) || new_j >= submap.extent(1) || submap[new_i, new_j] != '#')
          {
            valid = false;
            break;
          }
          v = std::make_pair(-v.second, v.first);
        }
        if (valid)
          count++;
      }
    }
  }

  return count;
}

int main(int argc, char* argv[])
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


  // Count squares (but fancier)
  int count = 0;
  for (int i = 0; i < submap.extent(0); i++)
  {
    for (int j = 0; j < submap.extent(1); j++)
    {
      count += count_squares(submap, i, j);
      submap[i, j] = '.';
    }
  }
  std::println("count: {}", count);

  return 0;
}