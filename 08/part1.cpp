#include <print>
#include <regex>
#include <iostream>

int main(int argc, char* argv[])
{
  // Embed data
  char data[]
  {
    #embed "data.dat" suffix(, 0)
  };

  std::regex pattern("Seed: ([a-z]+)\nPassword start: ([0-9]+)\nPassword length: ([0-9]+)");
  std::smatch matches;
  std::string text(data);
  std::regex_match(text, matches, pattern);

  std::string seed = matches[1];
  int start = std::stoi(matches[2]);
  int length = std::stoi(matches[3]);

  int N = 1;
  while (seed.length() <= start + length)
  {
    std::string str = seed.substr(N - 1, N);
    std::reverse(str.begin(), str.end());
    seed += str;
    N++;
  }

  std::println("{}", seed.substr(start - 1, length));

  return 0;
}