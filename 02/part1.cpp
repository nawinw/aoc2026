#include <print>
#include <string>

int main(int argc, char* argv[])
{
  // Embed data
  char data[]
  {
#embed "data.dat"
  };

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