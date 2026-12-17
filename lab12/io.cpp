#include "matrix.h"

bool readMatrix(std::ifstream& input, long long matrix[][LIMIT], int& rows, int& cols) {
    bool valid = (input >> rows >> cols) && rows > 0 && rows <= LIMIT
                 && cols > 0 && cols <= LIMIT;
    for (int i = 0; valid && i < rows; ++i) {
        for (int j = 0; valid && j < cols; ++j) {
            int value;
            valid = bool(input >> value);
            if (valid) {
                matrix[i][j] = value;
            }
        }
    }
    return valid;
}

void writeMatrix(std::ofstream& output, const long long matrix[][LIMIT], int rows, int cols,
                 char name, long long minimum) {
    output << name << " (min = " << minimum << "):\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            output << matrix[i][j] << (j + 1 == cols ? '\n' : ' ');
        }
    }
}
