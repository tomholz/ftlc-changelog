#define CAT(x) ::std::x
int y=::std::abs(1);
int f(){return ::std::abs(2)+CAT(abs)(3)<::std::abs(4);}
