int main(void) {
    unsigned a = 0x100, b = 0x200, c = 0x300, d = 0x400, e = 0x500, r = 0;
    __asm__("addb %h1, %b0\naddb %h2, %b0\naddb %h3, %b0\naddb %h4, %b0\naddb %h5, %b0" : "+q"(r) : "r"(a), "r"(b), "r"(c), "r"(d), "r"(e));
    return r == 15 ? 0 : 1;
}
