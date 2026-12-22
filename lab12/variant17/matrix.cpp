#include "matrix.h"

long long positiveMinimum(const long long matrix[][LIMIT], int rows, int cols) {
    long long minimum = 0;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            const long long value = matrix[i][j];
            if (value > 0 && (minimum == 0 || value < minimum)) {
                minimum = value;
            }
        }
    }
    return minimum;
}

void subtractMinimum(long long matrix[][LIMIT], int rows, int cols, long long minimum) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            matrix[i][j] -= minimum;
        }
    }
}
