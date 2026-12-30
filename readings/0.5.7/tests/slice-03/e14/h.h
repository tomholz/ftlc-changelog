struct S {
    int v;
    friend inline int peek(const S& s);
};
int peek(const S& s) { return s.v; }
int other();
