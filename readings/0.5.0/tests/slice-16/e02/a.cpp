namespace std { struct thing { int v; }; }
namespace user {
namespace std { struct thing { char c; }; }
int size_of_global = sizeof(::std::thing);
}
int main() { return user::size_of_global == sizeof(int) ? 0 : 1; }
