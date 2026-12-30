int count(const unsigned char *p) {
  int n = 0;
  if (!*p) return 0;
  do {
    n += *p == ',' || *p == ';';
    ++p;
  } while (*p);
  return n;
}
