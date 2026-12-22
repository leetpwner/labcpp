#ifndef MATRIX_H
#define MATRIX_H

#include <fstream>

const int LIMIT = 100;

bool readMatrix(std::ifstream& input, int matrix[][LIMIT], int& rows, int& cols, int& threshold);
void writeArray(std::ofstream& output, char name, const int counts[], int length);
int matrixMaximum(const int matrix[][LIMIT], int rows, int cols);
int countAbove(const int row[], int length, int threshold);

#endif
