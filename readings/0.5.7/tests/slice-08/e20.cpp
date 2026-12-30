#include <cstdio>
#include <iterator>
#include <list>
#include <regex>
#include <string>
int main() {
  std::list<char> l{'a', 'b'};
  auto b = std::next(l.begin());
  auto f = std::regex_constants::match_prev_avail;
  std::regex r("\\bb");
  std::match_results<std::list<char>::iterator> m;
  std::string out;
  std::regex_replace(std::back_inserter(out), b, l.end(), r, std::string("X"), f);
  std::printf("%d %d %s\n", std::regex_search(b, l.end(), r, f), std::regex_search(b, l.end(), m, r, f), out.c_str());
}
