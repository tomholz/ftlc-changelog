#pragma once
struct Mem { ~Mem(); };
struct Base { virtual ~Base() = default; virtual int f() { return 1; } };
Base* make();
