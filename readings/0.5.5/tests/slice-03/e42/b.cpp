namespace M { struct N { struct T { char c; }; }; }
using namespace M;
int other() { return sizeof(N::T); }
