namespace N {
enum Color { Red = 20 };
typedef int Num;
template <class T> int tf(T) { return 300; }
template <class T> struct Tc { int v = 4000; };
namespace Sub { const int k = 50000; }
}
using namespace N;
int other() { Num n = Red; Color c = Red; return n * 0 + c + tf(0) + Tc<int>().v + Sub::k + (int)sizeof(Num) * 100000; }
