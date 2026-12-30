namespace M {
template <class T> struct Box { T v[4]; };
template <class T> int get(T) { return 200; }
namespace K { const int k = 3000; }
}
using namespace M;
int other() { return sizeof(Box<int>) + get(0) + K::k; }
