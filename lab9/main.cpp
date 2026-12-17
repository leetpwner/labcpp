#include <fstream>
#include <iostream>

const int LIMIT = 100;
const int CAPACITY = LIMIT * LIMIT / 2;
const int COUNT = 3;

bool readMatrix(std::ifstream& input, int matrix[][LIMIT], int& rows, int& cols, double& v) {
    bool valid = (input >> rows >> cols >> v) && rows > 0 && rows <= LIMIT
                 && cols > 0 && cols <= LIMIT && v > 0;
    for (int i = 0; valid && i < rows; ++i) {
        for (int j = 0; valid && j < cols; ++j) {
            valid = bool(input >> matrix[i][j]);
        }
    }
    return valid;
}

int makeArray(const int matrix[][LIMIT], int rows, int cols, double v, char name, int result[]) {
    const int start = name == 'b' ? rows - rows / 2 : 0;
    const int end = name == 'a' ? rows / 2 : rows;
    const int width = name == 'c' ? cols / 2 : cols;

    int length = 0;
    for (int i = start; i < end; ++i) {
        for (int j = 0; j < width; ++j) {
            if (matrix[i][j] < -v || matrix[i][j] > v) {
                result[length++] = matrix[i][j];
            }
        }
    }
    return length;
}

int minimum(const int values[], int length) {
    int smallest = values[0];
    for (int i = 1; i < length; ++i) {
        if (values[i] < smallest) {
            smallest = values[i];
        }
    }
    return smallest;
}

void removeMultiples(int values[], int& length, long long divisor) {
    int kept = 0;
    for (int i = 0; i < length; ++i) {
        if (values[i] % divisor != 0) {
            values[kept++] = values[i];
        }
    }
    length = kept;
}

void writeArray(std::ofstream& output, char name, const int values[], int length) {
    output << name << " (" << length << "):";
    if (length == 0) {
        output << " пусто";
    }
    for (int i = 0; i < length; ++i) {
        output << ' ' << values[i];
    }
    output << '\n';
}

int main(int argc, char* argv[]) {
    int status = 1;
    std::ifstream input;
    if (argc == 3) {
        input.open(argv[1]);
    }
    if (argc != 3) {
        std::cerr << "Запуск: lab9 input.txt output.txt\n";
    } else if (!input) {
        std::cerr << "Ошибка открытия файла.\n";
    } else {
        const char names[] = "abc";
        int matrix[LIMIT][LIMIT], arrays[COUNT][CAPACITY];
        int rows[COUNT], cols[COUNT], length[COUNT];
        double v;
        bool valid = true;
        for (int k = 0; k < COUNT && valid; ++k) {
            valid = readMatrix(input, matrix, rows[k], cols[k], v);
            for (int p = 0; p < k && valid; ++p) {
                valid = rows[k] != rows[p] || cols[k] != cols[p];
            }
            if (valid) {
                length[k] = makeArray(matrix, rows[k], cols[k], v, names[k], arrays[k]);
            }
        }
        input.close();
        std::ofstream output(argv[2]);
        if (!output) {
            std::cerr << "Ошибка открытия файла.\n";
        } else if (!valid) {
            output << "Ошибка ввода или совпадение размеров.\n";
        } else {
            for (int k = 0; k < COUNT; ++k) {
                if (rows[k] % 2 != 0) {
                    output << names[k] << ": нечётное число строк.\n";
                }
                if (cols[k] % 2 != 0) {
                    output << names[k] << ": нечётное число столбцов.\n";
                }
                writeArray(output, names[k], arrays[k], length[k]);
            }
            if (length[0] && length[1] && length[2]) {
                for (int k = 1; k < COUNT; ++k) {
                    removeMultiples(arrays[0], length[0], minimum(arrays[k], length[k]));
                    output << (k == 1 ? "После первого удаления " : "После второго удаления ");
                    writeArray(output, 'a', arrays[0], length[0]);
                }
            } else {
                output << "Есть пустой массив. Удаление не выполняется.\n";
            }
            status = 0;
        }
    }
    return status;
}
