#include <algorithm>
#include <print>
#include <string>

int main(int argc, char* argv[])
{
  // Embed data
  char data[]
  {
#embed "data.dat"
  };

  // Greedily rearrange input to maximize distance
  std::string priority = "rvbgyo";
  std::sort(data, data + sizeof(data), [priority](char a, char b) { return priority.find(a) < priority.find(b); } );

  // Rest is copied from part 1

  // Letter order
  std::string order = "roygbv";

  int dist = 0;
  for (int i = 0; i < sizeof(data); i++)
  {
    do
    {
      dist++;
    } while(data[i] != order[dist % order.size()]);
  }

  std::println("distance: {}", dist);

  return 0;
}