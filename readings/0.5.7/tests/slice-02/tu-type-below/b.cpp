enum status { ok, bad };
using code = long;
int b() { status s = bad; code c = 4; return s + (int)c; }
