#include <cstdio>
#include <queue>
#include <stack>
struct Range {
  int data[4] = {3, 1, 4, 1};
  int ends = 0;
  int* begin() { return data; }
  int* end() { ++ends; return data + 4; }
};
int main() {
  Range a, b, c;
  std::stack<int> s;
  std::queue<int> q;
  std::priority_queue<int> p;
  s.push_range(a);
  q.push_range(b);
  p.push_range(c);
  std::printf("%zu %zu %zu; end() calls more than twice: %d %d %d\n", s.size(), q.size(), p.size(), a.ends > 2, b.ends > 2, c.ends > 2);
}
