#include <cstdio>

int main() {
    const int maxSize = 1000;
    int a[maxSize];
    int n, low, high;
    int exitCode = 0;

    bool valid = std::fscanf(stdin, "%d", &n) == 1 && n >= 1 && n <= maxSize;
    for (int i = 0; valid && i < n; ++i) {
        valid = std::fscanf(stdin, "%d", &a[i]) == 1;
    }
    if (valid) {
        valid = std::fscanf(stdin, "%d%d", &low, &high) == 2 && low <= high;
    }

    if (valid) {
        int end = n;
        for (int i = n - 1; i >= 0 && end == n; --i) {
            if (a[i] < 0) {
                end = i;
            }
        }

        long long sum = 0;
        for (int i = 0; i < end; ++i) {
            if (a[i] < low || a[i] > high) {
                sum += a[i];
            }
        }
        std::printf("%lld\n", sum);
    } else {
        std::fprintf(stderr, "Некорректные входные данные.\n");
        exitCode = 1;
    }
    return exitCode;
}
