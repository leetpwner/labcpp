#include "matrix.h"

bool readMatrix(std::ifstream& input, int matrix[][LIMIT], int& rows, int& cols, int& threshold) {
    bool valid = (input >> rows >> cols >> threshold) && rows > 0 && rows <= LIMIT
                 && cols > 0 && cols <= LIMIT;
    for (int i = 0; valid && i < rows; ++i) {
        for (int j = 0; valid && j < cols; ++j) {
            valid = bool(input >> matrix[i][j]);
        }
    }
    return valid;
}

void writeArray(std::ofstream& output, char name, const int counts[], int length) {
    output << name << ":";
    for (int i = 0; i < length; ++i) {
        output << ' ' << counts[i];
    }
    output << '\n';
}
