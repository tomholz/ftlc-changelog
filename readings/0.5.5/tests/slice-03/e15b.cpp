struct S { S() = delete("needs an int"); S(int) {} };
int main() { S s; }
