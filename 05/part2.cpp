#include <functional>
#include <numeric>
#include <print>
#include <ranges>
#include <set>
#include <unordered_map>
#include <vector>

std::vector<std::copyable_function<int(int)>> buttons;
std::unordered_map<int, std::unordered_map<int, bool > > visited;

void calc_numbers(int n, std::set<int>& out)
{
  out.insert(n);

  // Try pressing all the buttons
  for (int i = 0; i < buttons.size(); i++)
  {
    if (!visited[n][i])
    {
      visited[n][i] = true;

      int new_n = buttons[i](n);
      if (new_n <= 9999 && new_n != n)
        calc_numbers(new_n, out);
    }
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
  calc_numbers(0, result);
  // std::println("{}", result);
  std::println("{}", std::accumulate(result.begin(), result.end(), 0));

  return 0;
}