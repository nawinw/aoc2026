#include <algorithm>
#include <mdspan>
#include <iostream>
#include <print>
#include <unordered_map>
#include <vector>

enum Direction
{
  O = 0, // Obstruction
  U = 1,
  D = 2,
  L = 4,
  R = 8,
  X = -1 // Damaged trace
};

int main(int argc, char* argv[])
{
  // Embed data
  char data[]
  {
    #embed "data.dat" suffix(, 0)
  };

  // Create 2D map from data
  int rows = std::ranges::count(data, data + sizeof(data), '\n') + 1;
  int cols = std::string_view(data).find("\n") + 1;

  auto map = std::mdspan(data, rows, cols);
  auto submap = std::submdspan(map, std::full_extent, std::pair{0, cols - 1});

  // Define traces and their connects
  std::unordered_map<char, int> tile2connects;
  tile2connects['#'] = O;
  tile2connects['.'] = -1;
  tile2connects['|'] = U | D;
  tile2connects['-'] = L | R;
  tile2connects['F'] = D | R;
  tile2connects['7'] = D | L;
  tile2connects['L'] = U | R;
  tile2connects['J'] = U | L;

  // Define cost of traces
  std::unordered_map<char, int> cost;
  cost['|'] = 2;
  cost['-'] = 3;
  cost['F'] = 5;
  cost['7'] = 7;
  cost['L'] = 11;
  cost['J'] = 13;

  // Define traces that we can use
  std::vector<char> traces({'|','-','F','7','L','J'});
  
  // Define coordinate offset,
  // and if tile at offset has a connect in a certain direction,
  // then flag the current tile as having a connect in the opposite direction.
  std::vector<std::tuple<int, int, int, int>> dirs;
  dirs.push_back(std::make_tuple(-1, 0, D, U));
  dirs.push_back(std::make_tuple(1, 0, U, D));
  dirs.push_back(std::make_tuple(0, -1, R, L));
  dirs.push_back(std::make_tuple(0, 1, L, R));

  // Keep updating map until we run out of things to change
  bool changed;
  do
  {
    changed = false;
    for (int i = 0; i < submap.extent(0); i++)
    {
      for (int j = 0; j < submap.extent(1); j++)
      {
        for (int k = 0; k < 2 && submap[i, j] == '.'; k++)
        {
          int connections = 0;
          for (const auto& dir: dirs)
          {
            int new_i = i + std::get<0>(dir);
            int new_j = j + std::get<1>(dir);
            if (new_i < 0 || new_i >= submap.extent(0) || new_j < 0 || new_j >= submap.extent(1))
              continue;

            if (std::get<2>(dir) & tile2connects[submap[new_i, new_j]])
              connections |= std::get<3>(dir);
          }

          // See if any of the traces can be put here
          for (const auto& trace: traces)
          {
            if (connections == tile2connects[trace])
            {
              submap[i, j] = trace;
              changed = true;
              break;
            }
          }
          // Switch back forth between treating damaged traces as obstructions and free spaces
          tile2connects['.'] = -1 - tile2connects['.'];
        }
      }
    }
  } while (changed);

  uint64_t total = 0;
  for (int i = 0; i < submap.extent(0); i++)
  {
    for (int j = 0; j < submap.extent(1); j++)
    {
      uint64_t position_factor = 1 + i + j * 1000;
      if (cost.contains(submap[i, j]))
        total += position_factor * cost[submap[i, j]];
  
        // std::print("{}", submap[i, j]);
    }
    // std::println();
  }

  std::println("{}", total);

  return 0;
}