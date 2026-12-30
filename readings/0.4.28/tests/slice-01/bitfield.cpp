struct S { int a : 3; int b; };
int main() {
  auto p = &S::a;
  S s{1, 2};
  return s.*p;
}
