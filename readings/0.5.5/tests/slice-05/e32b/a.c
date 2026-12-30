int co_await = 5;
int twice(int co_yield) { co_await; int co_return = co_yield * 2; return co_return; }
int get(void) { return co_await + 1; }
struct s { int co_await; };
int fld(struct s *p) { { int co_await = p->co_await; (void)co_await; } return p->co_await; }
int neg(void) { return co_await -1; }
int main(void) { struct s v = {3}; return twice(2) == 4 && get() == 6 && fld(&v) == 3 && neg() == 4 ? 0 : 7; }
