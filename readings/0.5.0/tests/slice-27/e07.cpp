// An explicit specialization of a variable template is a definition, also when nothing uses it.
#include <cstdio>
struct Note { Note(int n) { std::printf("made %d\n", n); } };
template <class T> Note v = 1;
template <> Note v<int> = 2;
int main() { std::puts("main"); }
