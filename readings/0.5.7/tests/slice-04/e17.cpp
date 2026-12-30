// Function names in parentheses inside templates that are never instantiated.
#include <cstdio>
struct R {};
template <class T> struct S {
    int (first)(T);
    R (second)(int);
    R* (third)(int);
    R& (fourth)(int);
    T (fifth)(int);
};
template <class T> int (sixth)(T t) { return int(sizeof t); }
int main() { std::printf("%d\n", sixth(1)); }
