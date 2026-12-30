template <class T> concept Small = sizeof(T) < 4;
struct Small {};
int main() { return 0; }
