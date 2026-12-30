#include <cstdio>
#include <type_traits>
struct S { void f(); int d; const int& g(); };
int main() {
  printf("%d%d%d%d\n", std::is_void_v<std::invoke_result_t<void (S::*)(), S&>>, std::is_same_v<std::invoke_result_t<int S::*, S&>, int&>,
    std::is_same_v<std::invoke_result_t<int S::*, const S>, const int&&>, std::is_same_v<std::invoke_result_t<int S::*, volatile S&>, volatile int&>);
}
