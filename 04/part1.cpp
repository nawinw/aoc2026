#include <ranges>
#include <print>
#include <set>

int count_inst(std::string_view str)
{
  // Try increasingly large instruction lengths
  int count = 0;
  while(true)
  {
    count++;
    bool valid = true;

    // All characters positioned [instruction length] away from each other must be the same or ?
    for (int i = 0; i < str.length(); i++)
    {
      std::set<char> letters;
      for (int j = i; j < str.length(); j += count)
      {
        if (str[j] != '?')
          letters.insert(str[j]);
      }

      if (letters.size() >= 2)
      {
        valid = false;
        break;
      }
    }

    if (valid)
      return count;
  }
  return 0;
}

int main(int argc, char* argv[])
{
  // Embed data
  char lines[]
  {
    #embed "data.dat" suffix(, 0)
  };

  // Count needed instructions per line
  int total = 0;
  for (const auto& line: std::views::split(std::string_view(lines), '\n'))
  {
    int count = count_inst(std::string_view(line));
    total += count;
  }

  std::println("total: {}", total);

  return 0;
}