struct In { wchar_t a[4]; };
struct S { In i; char16_t u[3]; int b; };
S s[2] = {L"abc", u"de", 5, L"xy", u"f", 6};
int main() { return s[0].i.a[2] == L'c' && s[0].u[1] == u'e' && s[0].b == 5 && s[1].i.a[1] == L'y' && s[1].b == 6 ? 0 : 1; }
