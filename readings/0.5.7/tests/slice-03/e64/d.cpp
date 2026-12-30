extern "C" { static int cfun(long v, long w) { return int(v + w); } }
int other() { return cfun(5, 6); }
