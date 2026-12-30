struct z { int a[0]; };
union u { struct z s; };
void copy_z(struct z *d, struct z *s) { *d = *s; }
void copy_u(union u *d, union u *s) { *d = *s; }
