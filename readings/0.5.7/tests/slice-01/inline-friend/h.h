struct A { int v; friend inline int peek(A a); }; int peek(A a) { return a.v; }
