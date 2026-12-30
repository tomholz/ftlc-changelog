#include <vector>
namespace N { struct Shape { int w = 3, h = 4; }; struct Size { int n = 5; }; }
namespace N { Shape make() { return Shape(); } }
int other() { std::vector<N::Shape> v(2); N::Size z; N::Shape s = N::make(); return s.w * s.h + v[1].h + z.n; }
