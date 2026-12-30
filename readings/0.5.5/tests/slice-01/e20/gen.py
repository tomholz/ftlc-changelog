body = "".join("    if constexpr (N == %d) r += sizeof(T) * %d;\n" % (1000 + i, i) for i in range(1500))
print("template <int N, class T> constexpr auto deep(T t) {\n    unsigned long r = 0;\n" + body +
      "    if constexpr (N > 0) return r + 1 + deep<N - 1>(t); else return r;\n}")
print("int main() { return deep<150>(1) == 150 ? 0 : 1; }")
