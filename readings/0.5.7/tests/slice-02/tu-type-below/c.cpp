enum status { zero, one, two };
enum code { ten = 10 };
int c() { status s = two; code k = ten; return s + k; }
