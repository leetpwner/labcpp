#ifndef MATRIX_H
#define MATRIX_H

#include <fstream>

const int LIMIT = 100;
const int COUNT = 3;

bool readMatrix(std::ifstream& input, long long matrix[][LIMIT], int& rows, int& cols);
void writeMatrix(std::ofstream& output, const long long matrix[][LIMIT], int rows, int cols,
                 char name, long long minimum);
long long positiveMinimum(const long long matrix[][LIMIT], int rows, int cols);
void subtractMinimum(long long matrix[][LIMIT], int rows, int cols, long long minimum);

#endif
