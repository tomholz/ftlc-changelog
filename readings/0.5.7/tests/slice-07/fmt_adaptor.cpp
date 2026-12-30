#include <format>
#include <iostream>
#include <queue>
#include <stack>
int main() {
  std::stack<int> s;
  std::queue<int> q;
  std::priority_queue<int> p;
  for (int i : {1, 3, 2}) s.push(i), q.push(i), p.push(i);
  std::cout << std::format("{} {} {} {::02}", s, q, p, s) << '\n';
}
