struct I { virtual int v() = 0; virtual ~I() {} };
template <class T> struct D : I { D() {} int v() override; virtual int w(); };
