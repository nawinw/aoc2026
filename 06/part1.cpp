#include <cmath>
#include <mdspan>
#include <print>
#include <regex>
#include <unordered_map>

int main(int argc, char* argv[])
{
  // Embed data
  char data[]
  {
    #embed "data.dat"
  };

  std::regex number_pattern("([0-9]+)");
  std::string text(data);
  std::unordered_map<int, int> id2idx;
  for (auto iter = std::sregex_iterator(text.begin(), text.end(), number_pattern); iter != std::sregex_iterator(); iter++)
  {
    int id = std::stoi(iter->str());
    if (!id2idx.contains(id))
      id2idx[id] = id2idx.size();
  }

  int max_id = id2idx.size();
  std::vector<int> buffer(max_id*max_id, 0);
  auto map = std::mdspan(buffer.data(), max_id, max_id);

  // Create distance matrix
  for (const auto& line: std::views::split(text, '\n'))
  {
    std::string str(line.begin(), line.end());
    int id = id2idx[std::stoi(str.substr(0, str.find("-")))];
    std::string dests = str.substr(str.find("-") + 1);
    
    map[id, id] = 0;
    for (const auto& dest: std::views::split(dests, ','))
    {
      int dest_id = id2idx[std::stoi(std::string(dest.begin(), dest.end()))];
      map[id, dest_id] = map[dest_id, id] = 1;
    }
  }


  // Find a corner
  int corner_id;
  for (int i = 0; i < map.extent(0); i++)
  {
    int num_edges = 0;
    for (int j = 0; j < map.extent(1); j++) 
      num_edges += map[i, j];

    if (num_edges == 2)
    {
      corner_id = i;
      break;
    }
  }

  // Common neighbor of neighbors leads towards the center
  int steps = std::sqrt(max_id) / 2;
  std::vector<bool> visited(max_id, false);
  int next_id = corner_id;
  for (int step = 0; step < steps; step++)  
  {
    // Get neighbors of current node
    visited[next_id] = true;
    std::vector<int> neighbors;
    for (int j = 0; j < map.extent(1); j++)
    {
      if (!visited[j] && map[next_id, j])
      {
        visited[j] = true;
        neighbors.push_back(j);
      }
    }

    // Find common neighbor of neighbors
    for (int j = 0; j < map.extent(1); j++)
    {
      if (!visited[j] && map[neighbors[0], j] == 1 && map[neighbors[1], j] == 1)
      {
        next_id = j;
        break;
      }
    }
  }

  for (auto [id, idx]: id2idx)
  {
    if (idx == next_id)
      std::println("{}", id);
  }

  return 0;
}