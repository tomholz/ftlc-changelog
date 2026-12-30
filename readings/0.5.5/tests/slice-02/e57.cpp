#include <cstdio>
#include <exception>
static void hello() { puts("fn"); }
int main() { auto p = std::make_exception_ptr("text"); try { std::rethrow_exception(p); } catch (const char* s) { puts(s); } auto q = std::make_exception_ptr(hello); try { std::rethrow_exception(q); } catch (void (*f)()) { f(); } }
