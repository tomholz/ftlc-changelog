#ifdef SWAP
struct S { thread_local static int a; };
#else
struct S { static thread_local int a; };
#endif
