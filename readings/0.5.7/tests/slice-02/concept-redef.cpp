template <class T> concept Small = sizeof(T) < 4;
int Small = 3;
int main() { return 0; }
