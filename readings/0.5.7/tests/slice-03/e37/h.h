typedef struct { int a; int b; } Pt;
typedef int (*Fn)(Pt*, int);
struct Ops { Fn f; };
#ifdef __cplusplus
extern "C" {
#endif
extern struct Ops ops;
int run(Fn f);
#ifdef __cplusplus
}
#endif
