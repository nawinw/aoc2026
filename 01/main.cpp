#include <charconv>
#include <numeric>
#include <print>
#include <ranges>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <map>

int main(int argc, char* argv[])
{
  // Parse file into vector
  char data[]
  {
#embed "data.dat" suffix(, 0)
  };
  std::vector<int> ids;
  for (const auto& line: std::views::split(std::string_view(data), '\n'))
  {
    int id;
    std::from_chars(line.begin(), line.end(), id);
    ids.push_back(id);
  }
  std::println("ids: {}", ids);

  // Count ids
  std::unordered_map<int, int> counts;
  for (int id: ids) counts[id]++;

  // Sort ids by count
  std::vector<std::pair<int, int>> counts2;
  for (auto count: counts)
  {
    counts2.push_back(std::pair(count.first, count.second));
  }
  std::sort(counts2.begin(), counts2.end(), [](auto a, auto b) { return a.second < b.second; } );
  std::println("counts: {}", counts2);

  // Multiply 3 highest counts
  int answer = 1;
  for (int i = 0; i < 3; i++) { answer *= counts2[i].first; }
  std::println("answer: {}", answer);

  return 0;
}