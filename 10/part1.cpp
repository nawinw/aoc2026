#include <algorithm>
#include <mdspan>
#include <print>
#include <ranges>
#include <regex>
#include <string_view>

template<typename T>
uint64_t shortest_path(T& submap, int i0, int j0)
{
  // Create a vector of valid directions
  std::vector<std::pair<int,int>> dirs;
  dirs.push_back(std::make_pair(-1, 0));
  dirs.push_back(std::make_pair(1, 0));
  dirs.push_back(std::make_pair(0, 1));
  dirs.push_back(std::make_pair(0, -1));

  // Map to track visited tiles
  std::vector<int> visited(submap.size());
  auto visited_map = std::mdspan(visited.data(), submap.extent(0), submap.extent(1));

  // Nodes to explore
  std::vector<std::pair<int,int>> current;
  current.push_back(std::make_pair(i0, j0));
  visited_map[i0, j0] = true;

  // Loop unti the destination is found via Dijkstra's algo
  uint64_t dist = 0;
  while(true)
  {
    std::vector<std::pair<int,int>> next;
    dist++;

    while(!current.empty())
    {
      auto [i, j] = current.back();
      current.pop_back();
      for (const auto& [di, dj]: dirs)
      {
        int new_i = i + di;
        int new_j = j + dj;
        if (new_i >= 0 && new_i < submap.extent(0) && new_j >= 0 && new_j < submap.extent(1) && !visited_map[new_i, new_j])
        {
          if (submap[new_i, new_j] == '@')
            return dist;

          if (submap[new_i, new_j] == '.')
          {
            visited_map[new_i, new_j] = true;
            next.push_back(std::make_pair(new_i, new_j));
          }
        }
      }
    }
    current = next;
  }
}

uint64_t calc_region(std::string_view region_data)
{
  int rows = std::ranges::count(region_data.begin(), region_data.end(), '\n') + 1;
  int cols = region_data.find("\n") + 1;

  auto map = std::mdspan(region_data.data(), rows, cols);
  auto submap = std::submdspan(map, std::full_extent, std::pair{0, cols - 1});\

  uint64_t total = 0;
  for (int i = 0; i < submap.extent(0); i++)
  {
    for (int j = 0; j < submap.extent(1); j++)
    {
      if (submap[i, j] == 'S')
        total += shortest_path(submap, i, j);
      // std::print("{}", submap[i, j]);
    }
    // std::println();
  }

  return total;
}

int main(int argc, char* argv[])
{
  // Embed data
  char data[]
  {
    #embed "data.dat" suffix(, 0)
  };

  // Parse the locations first to create a mapping from location to index
  uint64_t total = 1;
  for (const auto& region_data: std::string(data) | std::views::split(std::string_view{"\n\n"}))
    total *= calc_region(std::string_view(region_data.begin(), region_data.end()));

  std::println("{}", total);
}
