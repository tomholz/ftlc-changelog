#include <string>
#include <iterator>
#include <type_traits>
#include <cstdio>
int f(wchar_t*) { return 1; }
template <class T> requires (!std::is_pointer_v<T>) int f(T) { return 2; }
int main() {
  std::wstring w = L"abc";
  w.insert(w.begin() + 1, 2, L'x');
  w.erase(w.cbegin());
  std::printf("%d %d %d %d\n", f(w.begin()), (int)std::is_pointer_v<std::wstring::const_iterator>, (int)w.size(),
    (int)std::is_same_v<std::wstring::reverse_iterator, std::reverse_iterator<std::wstring::iterator>>);
}
