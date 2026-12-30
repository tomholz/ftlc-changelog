#ifdef __cplusplus
extern "C" {
#endif
int impl(char *p, int n) { return p[0] + n; }
void *impl_address(void) { return (void *)impl; }
#ifdef __cplusplus
}
#endif
