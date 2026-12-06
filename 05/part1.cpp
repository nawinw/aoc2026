#include <functional>
#include <numeric>
#include <print>
#include <ranges>
#include <set>
#include <unordered_map>
#include <vector>

std::vector<std::copyable_function<int(int)>> buttons;
std::unordered_map<int, std::unordered_map<int, std::set<int> > > cache;

void calc_numbers(int n, int remain, std::set<int>& out)
{
  if (remain == 0)
  {
    // Base case
    out.insert(n);
  }
  else if (cache[n].contains(remain))
  {
    // Memoized result exists
    out.merge(cache[n][remain]);
  }
  else
  {
    // Try pressing all the buttons
    std::set<int> result;
    for (auto& button: buttons)
    {
      calc_numbers(button(n), remain - 1, result);
    }
    cache[n][remain] = result;
    out.merge(result);
  }
}

int main(int argc, char* argv[])
{
  // Embed data
  char data[]
  {
    #embed "data.dat" suffix(, 0)
  };

  // Build buttons
  for (const auto& word: std::views::split(std::string_view(data), ' '))
  {
    std::string_view str(word.begin() + 1, word.end() - 1);
    if (str == "bksp")
    {
      buttons.push_back([](int n) { return n / 10; });
    }
    else if (str == "oct")
    {
      buttons.push_back([](int n) { return std::stoi(std::format("{:o}", n)); });
    }
    else if (str[0] == '*')
    {
      buttons.push_back([str](int n) { return n * (str[1] - '0'); });
    }
    else if (str[0] == '/')
    {
      buttons.push_back([str](int n) { return n / (str[1] - '0'); });
    }
    else if (str.find('>') != std::string::npos)
    {
      char a = str[0];
      char b = str[3];
      buttons.push_back([a, b](int n)
      {
        std::string ret = std::to_string(n);
        std::replace(ret.begin(), ret.end(), a, b);
        return std::stoi(ret);
      });
    }
    else
    {
      buttons.push_back([str](int n) { return n * 10 + str[0] - '0'; });
    }
  }

  // Find the result
  std::set<int> result;
  calc_numbers(0, 3, result);
  // std::println("{}", result);
  std::println("{}", std::accumulate(result.begin(), result.end(), 0));

  return 0;
}