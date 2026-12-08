#include <cmath>
#include <print>
#include <regex>
#include <unordered_map>

// 0 - a
// 1 - b
// 2 - c
// 3 - d
// 4 - e
// 5 - 0
// 6 - 1
// 7 - 0
// 8 - 3
// 9 - 2
//10 - 1
//11 - 4
//12 - 3
//13 - 2

// Starting locations: 0, 1, 3, 6, ...

std::string seed;
std::unordered_map<uint64_t, char> cache;
char passpass(uint64_t i)
{
  if (cache.find(i) != cache.end())
    return cache[i];
  
  // Use arithmetic sum formula and memoization to find out the value at this index
  uint64_t idx = i - seed.length(); // Account for first n characters being the seed

  // Calculate the "base" index (i.e. where the sequence starts)
  uint64_t n = (-1 + std::sqrt(1 + 8*idx)) / 2;
  uint64_t base_idx = n*(n+1)/2;

  // Recurse
  uint64_t next_i = n*2 - (idx - base_idx);
  char value = passpass(next_i);

  // Memoize
  cache[i] = value;

  // Done!
  return value;
}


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

  seed = matches[1];
  uint64_t start = std::stoull(matches[2]);
  int length = std::stoi(matches[3]);

  for (int i = 0; i < seed.length(); i++)
    cache[i] = seed[i];

  std::string result;
  for (int i = 0; i < length; i++)
    result += passpass(start - 1 + i);

  std::println("{}", result);

  return 0;
}