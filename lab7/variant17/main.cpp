#include <cstddef>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <system_error>

const std::size_t maxRecordSize = 2 * 1024 * 1024;

bool startsUtf8Character(char byte) {
    // Значения байтов продолжения UTF-8 лежат от 128 до 191.
    const unsigned char value = static_cast<unsigned char>(byte);
    return value < 128 || value > 191;
}

void selectWithStandardFunctions(const char source[], std::size_t length, char result[]) {
    std::size_t writePos = 0;
    std::size_t end = 0;

    for (std::size_t start = 0; source[start] != '\0'; start = end) {
        end = start + std::strcspn(source + start, " ");
        std::size_t wordLength = 0;
        for (std::size_t i = start; i < end; ++i) {
            if (startsUtf8Character(source[i])) {
                ++wordLength;
            }
        }

        if (end > start && wordLength == length) {
            if (writePos != 0) {
                result[writePos++] = ' ';
            }
            const std::size_t wordSize = end - start;
            std::memcpy(result + writePos, source + start, wordSize);
            writePos += wordSize;
        }
        if (source[end] == ' ') {
            ++end;
        }
    }
    result[writePos] = '\0';
}

void selectWithoutStandardFunctions(const char source[], std::size_t length, char result[]) {
    std::size_t writePos = 0;
    std::size_t end = 0;

    for (std::size_t start = 0; source[start] != '\0'; start = end) {
        std::size_t wordLength = 0;
        for (end = start; source[end] != '\0' && source[end] != ' '; ++end) {
            if (startsUtf8Character(source[end])) {
                ++wordLength;
            }
        }
        if (end > start && wordLength == length) {
            if (writePos != 0) {
                result[writePos++] = ' ';
            }
            for (std::size_t j = start; j < end; ++j) {
                result[writePos++] = source[j];
            }
        }
        if (source[end] == ' ') {
            ++end;
        }
    }
    result[writePos] = '\0';
}

bool readRecord(std::istream& input, char record[], bool& recordTooLong) {
    std::size_t pos = 0;
    recordTooLong = false;
    for (char byte; input.get(byte) && byte != '\n';) {
        // Дополнительное место в массиве позволяет принять CR сразу после лимита.
        if (pos <= maxRecordSize) {
            record[pos++] = byte;
        } else {
            recordTooLong = true;
        }
    }
    if (input && !recordTooLong && pos != 0 && record[pos - 1] == '\r') {
        --pos;
    }
    recordTooLong = recordTooLong || pos > maxRecordSize;
    record[pos] = '\0';
    return input || (input.eof() && !input.bad() && pos != 0);
}

bool parseRecord(const char record[], std::size_t& length, std::size_t& sourceStart) {
    const std::size_t maxLength = std::numeric_limits<std::size_t>::max();
    std::size_t separator;
    length = 0;

    for (separator = 0; record[separator] != '\0' && record[separator] != ' '; ++separator) {
        const char symbol = record[separator];
        if (symbol < '0' || symbol > '9') {
            return false;
        }
        const std::size_t digit = static_cast<std::size_t>(symbol - '0');
        if (length > (maxLength - digit) / 10) {
            return false;
        }
        length = length * 10 + digit;
    }
    if (separator == 0 || record[separator] == '\0') {
        return false;
    }

    sourceStart = separator + 1;
    return true;
}

bool processRecords(std::istream& input, std::ostream& output) {
    static char record[maxRecordSize + 2];
    static char result[maxRecordSize + 1];
    bool recordsValid = true;
    bool recordTooLong = false;

    for (std::size_t number = 1; readRecord(input, record, recordTooLong); ++number) {
        output << "Запись " << number << '\n';

        std::size_t length = 0;
        std::size_t sourceStart = 0;
        if (recordTooLong) {
            output << "Ошибка формата. Запись длиннее " << maxRecordSize << " байтов\n";
            recordsValid = false;
        } else if (parseRecord(record, length, sourceStart)) {
            const char* source = record + sourceStart;
            output << "Длина = " << length << '\n' << "Исходная строка = «" << source << "»\n";

            selectWithStandardFunctions(source, length, result);
            output << "Со стандартными функциями = «" << result << "»\n";

            selectWithoutStandardFunctions(source, length, result);
            output << "Без стандартных функций = «" << result << "»\n";
        } else {
            output << "Входная запись = «" << record << "»\nОшибка формата\n";
            recordsValid = false;
        }
        output << '\n';
    }
    return recordsValid;
}

int main(int argc, char* argv[]) {
    std::ifstream input;
    std::error_code fileError;
    bool success = false;

    if (argc == 3) {
        input.open(argv[1]);
    }
    if (argc != 3) {
        std::cerr << "Использование: " << argv[0] << " <входной файл> <выходной файл>\n";
    } else if (!input) {
        std::cerr << "Не удалось открыть входной файл: " << argv[1] << '\n';
    } else if (std::filesystem::equivalent(argv[1], argv[2], fileError)) {
        std::cerr << "Укажите разные входной и выходной файлы\n";
    } else {
        std::ofstream output(argv[2]);
        if (!output) {
            std::cerr << "Не удалось открыть выходной файл: " << argv[2] << '\n';
        } else {
            success = processRecords(input, output);
            output.close();
            if (input.bad() || !input.eof()) {
                std::cerr << "Ошибка чтения входного файла: " << argv[1] << '\n';
                success = false;
            }
            if (!output) {
                std::cerr << "Ошибка записи выходного файла: " << argv[2] << '\n';
                success = false;
            }
        }
    }
    return success ? 0 : 1;
}
