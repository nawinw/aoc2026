#include <Eigen/Dense>
#include <print>
#include <ranges>
#include <regex>
#include <set>

int main(int argc, char* argv[])
{
  // Embed data
  char data[]
  {
    #embed "data.dat" suffix(, 0)
  };

  // Get all location IDs
  std::smatch location_matches;
  std::regex location_pattern("([A-Z]+)");
  std::set<std::string> locations;
  std::string str(data);
  for (auto it = std::sregex_iterator(str.begin(), str.end(), location_pattern); it != std::sregex_iterator(); it++)
  {
    locations.insert(it->str());
  }

  // Create a mapping from location ID to matrix column
  std::unordered_map<std::string, int> id_map;
  for (const auto& location: locations)
  {
    if (!id_map.contains(location))
      id_map[location] = id_map.size();
  }

  // Get the instructions
  std::vector<std::string> instructions;
  for (const auto& line: std::views::split(std::string_view(data), '\n'))
  {
    std::string inst(line.begin(), line.end());
    instructions.push_back(inst);
  }

  // Create matrix to store linear set of equations
  int m = id_map.size() * 2; // Need two columns for each ID (x, y)
  Eigen::MatrixXd A = Eigen::MatrixXd::Zero(instructions.size() * 2, m); // Need 2 rows per instruction (x, y)
  Eigen::VectorXd b = Eigen::VectorXd::Zero(instructions.size() * 2);
  
  // Turn instructions into matrix
  for (int i = 0; i < instructions.size(); i++)
  {
    std::string line = instructions[i];
    std::string inst(line.begin(), line.end());
    int id = id_map[inst.substr(0, inst.find(" "))];

    A(i * 2, id * 2) = 1;
    A(i * 2 + 1, id * 2 + 1) = 1;

    if (inst.find("at") != std::string::npos)
    {
      // "at" case
      std::smatch matches;
      std::regex pattern("([0-9]+),([0-9]+)");
      std::regex_search(inst, matches, pattern);
      b(i * 2) = std::stoi(matches[1]);
      b(i * 2 + 1) = std::stoi(matches[2]);
    }
    else if (inst.find("from") != std::string::npos)
    {
      // "from" case
      std::string id2_str = inst.substr(inst.rfind(" ") + 1);
      if (!id_map.contains(id2_str))
        continue;

      int id2 = id_map[id2_str];
      std::smatch matches;
      std::regex pattern("([+-][0-9]+),([+-][0-9]+)");
      std::regex_search(inst, matches, pattern);
      A(i * 2, id2 * 2) = -1;
      A(i * 2 + 1, id2 * 2 + 1) = -1;
      b(i * 2) = std::stoi(matches[1]);
      b(i * 2 + 1) = std::stoi(matches[2]);
    }
    else
    {
      // "between" case
      std::smatch matches;
      std::regex pattern("([A-Z]+) is between ([A-Z]+) and ([A-Z]+)");
      std::regex_search(inst, matches, pattern);

      if (!id_map.contains(matches[2]))
        continue;
      if (!id_map.contains(matches[3]))
        continue;

      int id2 = id_map[matches[2]];
      int id3 = id_map[matches[3]];
      A(i * 2, id2 * 2) = -0.5;
      A(i * 2 + 1, id2 * 2 + 1) = -0.5;
      A(i * 2, id3 * 2) = -0.5;
      A(i * 2 + 1, id3 * 2 + 1) = -0.5;
    }
  }

  Eigen::VectorXd x = A.colPivHouseholderQr().solve(b).array().round();
  
  int shovel_id = id_map["X"];
  std::println("{},{}", x(shovel_id*2), x(shovel_id*2+1));

  return 0;
}