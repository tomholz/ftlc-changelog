#include <stdio.h>
#define TEXT(x) #x
int main() {
    puts(TEXT(::std::size_t));
    puts(TEXT(a = :: std::move(b)));
    return 0;
}
