struct Node { struct In { int Node; int get() { return Node + 1; } }; };
template <class T> struct Tm { struct In { T Tm; T get() { return Tm + 1; } }; };
int main() { Node::In i{4}; Tm<int>::In j{5}; return i.get() == 5 && j.get() == 6 ? 0 : 1; }
