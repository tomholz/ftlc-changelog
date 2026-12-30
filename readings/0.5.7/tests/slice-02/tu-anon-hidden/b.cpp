int counter = 50;
static int bump() { return counter += 5; }
int b() { return bump() + counter; }
