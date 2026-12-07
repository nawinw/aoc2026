#include <Eigen/Dense>
#include <print>
#include <ranges>
#include <regex>

int main(int argc, char* argv[])
{
  // Embed data
  char data[]
  {
    #embed "data.dat" suffix(, 0)
  };

  // Parse the locations first to create a mapping from location to index
  std::unordered_map<std::string, int> id_map;
  std::vector<std::string> instructions;
  for (const auto& line: std::views::split(std::string_view(data), '\n'))
  {
    std::string inst(line.begin(), line.end());
    instructions.push_back(inst);
    inst = inst.substr(0, inst.find(" "));
    if (!id_map.contains(inst))
      id_map[inst] = id_map.size();
  }

  // Create matrix to store linear set of equations
  int m = id_map.size() * 2; // Need x,y for each ID
  Eigen::MatrixXd A = Eigen::MatrixXd::Zero(m,m);
  Eigen::VectorXd b = Eigen::VectorXd::Zero(m);
  
  // Turn instructions into matrix
  for (const auto& line: instructions)
  {
    std::string inst(line.begin(), line.end());
    int id = id_map[inst.substr(0, inst.find(" "))];

    A(id * 2, id * 2) = 1;
    A(id * 2 + 1, id * 2 + 1) = 1;

    if (inst.find("at") != std::string::npos)
    {
      // "at" case
      std::smatch matches;
      std::regex pattern("([0-9]+),([0-9]+)");
      std::regex_search(inst, matches, pattern);
      b(id * 2) = std::stoi(matches[1]);
      b(id * 2 + 1) = std::stoi(matches[2]);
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
      A(id * 2, id2 * 2) = -1;
      A(id * 2 + 1, id2 * 2 + 1) = -1;
      b(id * 2) = std::stoi(matches[1]);
      b(id * 2 + 1) = std::stoi(matches[2]);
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
      A(id * 2, id2 * 2) = -0.5;
      A(id * 2 + 1, id2 * 2 + 1) = -0.5;
      A(id * 2, id3 * 2) = -0.5;
      A(id * 2 + 1, id3 * 2 + 1) = -0.5;
    }
  }

  Eigen::VectorXd x = A.colPivHouseholderQr().solve(b).array().round();
  
  int shovel_id = id_map["SHOVEL"];
  std::println("{},{}", x(shovel_id*2), x(shovel_id*2+1));

  return 0;
}