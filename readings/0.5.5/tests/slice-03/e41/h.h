struct Mem { ~Mem() {} };
struct Base { virtual ~Base() = default; virtual int f() { return 1; } };
struct Der : Base { Mem m; int f() override { return 2; } };
