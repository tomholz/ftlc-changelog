template <class T> concept Q = sizeof(T) > 2 ? true : false;
int main() { return Q<int> ? 0 : 1; }
