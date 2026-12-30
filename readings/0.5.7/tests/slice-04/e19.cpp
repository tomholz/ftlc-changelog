// The message about an undefined function with a class parameter passed by value.
struct Big { int a[20]; Big(const Big&); Big(); ~Big(); };
void missing(Big, int);
int main() { missing(Big(), 1); }
