int main() {
  const int n = 5;
  auto f = [](auto x) { const int* p = &n; return *p + x; };
  return f(1) == 6 ? 0 : 1;
}
