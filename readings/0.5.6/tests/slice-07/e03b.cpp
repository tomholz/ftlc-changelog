// Members of std::string: what is well-formed, what is noexcept, and results with self-references.
#include <cstdio>
#include <initializer_list>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
struct SV {
  operator std::string_view() const { return "xy"; }
};
struct Both {
  operator std::string_view() const { return "xy"; }
  operator const char*() const { return "xy"; }
};
template <class S, class... A> concept can_append = requires(S& s, A... a) { s.append(a...); };
template <class S, class... A> concept can_assign = requires(S& s, A... a) { s.assign(a...); };
template <class S, class... A> concept can_insert = requires(S& s, A... a) { s.insert(a...); };
template <class S, class... A> concept can_replace = requires(S& s, A... a) { s.replace(a...); };
template <class S, class... A> concept can_compare = requires(S& s, A... a) { s.compare(a...); };
template <class S, class... A> concept can_find = requires(S& s, A... a) { s.find(a...); };
template <class S, class... A> concept can_starts = requires(S& s, A... a) { s.starts_with(a...); };
template <class S, class... A> concept can_push = requires(S& s, A... a) { s.push_back(a...); };
template <class S, class... A> concept can_copy = requires(S& s, A... a) { s.copy(a...); };
template <class S, class... A> concept can_resize = requires(S& s, A... a) { s.resize(a...); };
using S = std::string;
struct D : S {
  using S::append;
  using S::find;
};
template <class F> void what(const char* n, F f) {
  try {
    f();
    std::printf("%s ok\n", n);
  } catch (const std::exception& e) {
    std::printf("%s %s\n", n, e.what());
  }
}
int main() {
  std::printf("A %d%d%d%d%d%d\n", can_append<S, double>, can_append<S, int, int>, can_append<S, SV>, can_append<S, Both>, can_append<S, int*>, can_append<const S, const char*>);
  std::printf("B %d%d%d\n", can_assign<S, int*>, can_assign<S, std::vector<char>>, can_assign<S, const wchar_t*>);
  std::printf("C %d%d%d%d\n", can_insert<S, int, char>, can_insert<S, int, const char*>, can_insert<S, int, SV>, can_insert<S, int, int*>);
  std::printf("D %d%d%d\n", can_replace<S, int, int, char>, can_replace<S, int, int, SV>, can_replace<S, int, int, int*>);
  std::printf("E %d%d%d%d\n", can_compare<S, int>, can_compare<S, char>, can_compare<S, SV>, can_compare<S, int, int, SV>);
  std::printf("F %d%d%d%d\n", can_find<S, int*>, can_find<S, SV>, can_find<S, double>, can_find<S, std::vector<int>>);
  std::printf("G %d%d%d\n", can_starts<S, int*>, can_starts<S, SV>, can_starts<S, S>);
  std::printf("H %d%d%d%d\n", can_push<S, const char*>, can_copy<S, const char*, int>, can_resize<S, const char*>, can_push<const S, char>);
  const S c = "abcabc";
  std::printf("I %d%d%d%d%d%d\n", noexcept(c.compare("a")), noexcept(c.compare(c)), noexcept(c.find("a")), noexcept(c.find(SV{})), noexcept(c.starts_with("a")), noexcept(c.substr(1)));
  S s = "abcdef";
  s.append(s);
  s.append(s.c_str() + 1, 3);
  s.insert(2, s);
  s.insert(1, s.c_str() + 2);
  s.replace(0, 3, s);
  s.replace(1, 2, s.data() + 4, 5);
  s.assign(s.c_str() + 3, 20);
  std::printf("J %s\n", s.c_str());
  s = "0123456789";
  s.insert(s.begin() + 1, {'a', 'b'});
  s.replace(s.begin(), s.begin() + 2, {'c', 'd', 'e'});
  s.append({'x', 'y'});
  std::vector<int> v{65, 66};
  s.append(v.begin(), v.end());
  s.erase(s.begin() + 3);
  std::printf("K %s %d %d %d\n", s.c_str(), (int)s.find(SV{}), (int)s.rfind("d", 1), (int)s.find_last_not_of("AB", S::npos, 2));
  D d;
  d.append("q").append(2, 'r');
  std::printf("L %s %d\n", d.c_str(), (int)d.find('r'));
  what("substr", [&] { (void)c.substr(9); });
  what("erase", [&] { S t = "a"; t.erase(5); });
  what("insert", [&] { S t = "a"; t.insert(5, "x"); });
  what("insert3", [&] { S t = "a"; t.insert(5, 2, 'x'); });
  what("replace", [&] { S t = "a"; t.replace(5, 1, "x"); });
  what("compare", [&] { (void)c.compare(9, 1, "x"); });
  what("compare5", [&] { (void)c.compare(0, 1, c, 9, 1); });
  what("append3", [&] { S t; t.append(c, 9, 1); });
  what("append3sv", [&] { S t; t.append(std::string_view("ab"), 9, 1); });
  what("assign3", [&] { S t; t.assign(c, 9, 1); });
  what("copy", [&] { char b[2]; c.copy(b, 1, 9); });
  what("resize", [&] { S t; t.resize(S::npos); });
  what("reserve", [&] { S t; t.reserve(S::npos); });
  what("appendn", [&] { S t = "a"; t.append(S::npos, 'a'); });
}
