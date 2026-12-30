template <class T> struct Never { static_assert(sizeof(T) == 0, "instantiated"); };
Never<int>* global = nullptr;
int main() { Never<long>* local = nullptr; return global || local; }
