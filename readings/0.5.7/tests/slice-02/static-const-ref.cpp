template <const int& R> int get() { return R; }
template <const int (&R)[2]> int sum() { return R[0] + R[1]; }
int main() {
    static const int arr[2] = {1, 2};
    static const int n = 4;
    constexpr const int* p = &arr[1];
    static const double d = 1.5;
    constexpr const double& rd = d;
    int* bad = arr;
    return get<n>() + sum<arr>() + *p + (int)rd + *bad;
}
