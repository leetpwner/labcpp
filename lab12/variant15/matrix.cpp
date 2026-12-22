#include "matrix.h"

int matrixMaximum(const int matrix[][LIMIT], int rows, int cols) {
    int maximum = matrix[0][0];
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] > maximum) {
                maximum = matrix[i][j];
            }
        }
    }
    return maximum;
}

int countAbove(const int row[], int length, int threshold) {
    int count = 0;
    for (int j = 0; j < length; ++j) {
        if (row[j] > threshold) {
            ++count;
        }
    }
    return count;
}
