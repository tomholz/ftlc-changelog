namespace { long counter = 100; long bump() { return counter += 100; } struct Tag { long v = 7, w = 8; }; }
int c() { bump(); return int(counter + sizeof(Tag)); }
