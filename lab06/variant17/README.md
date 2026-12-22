# Лабораторная работа № 6. Обработка двумерного массива

**Вариант 17 · C++17**

## 1. Постановка задачи

Проверить, все ли строки прямоугольной целочисленной матрицы упорядочены по возрастанию. Вычислить общую сумму элементов тех строк, первый элемент которых положителен.

Возрастание строгое. Если все строки возрастают, при суммировании рассматривается вся матрица. При нарушении рассматриваются строки с первой неупорядоченной включительно до конца матрицы. Поиск первой неупорядоченной строки прекращается досрочно в обоих вложенных циклах. Суммирование в обоих случаях выполняется одним проходом в `main`.

## 2. Таблицы данных

| Класс | Имя | Смысл | Тип | Структура | Диапазон |
| --- | --- | --- | --- | --- | --- |
| Входные данные | `m, n` | Число строк и столбцов соответственно | цел. | простая переменная | 1…100 |
|  | `a` | Матрица из m строк и n столбцов | цел. | двумерный массив (до 100 × 100) |  |
|  | `argc` | Число аргументов | цел. | простая переменная | 3 |
|  | `argv` | Имена программы и файлов | char* | массив указателей |  |
| Выходные данные | `firstUnordered == m` | Признак, что все строки строго возрастают | лог. | простая переменная |  |
|  | `firstUnordered + 1` | Номер первой строки с нарушением, если она обнаружена | цел. | простая переменная | 1…m |
|  | `sum` | Общая сумма элементов выбранных строк | цел. (long long) | простая переменная |  |
|  | `exitCode` | Код завершения | цел. | простая переменная | 0 или 1 |
| Промежуточные данные | `field, fieldCount` | Индекс поля и общее число ожидаемых полей | цел. | простая переменная |  |
|  | `index` | Порядковый индекс элемента при чтении с начала матрицы | цел. | простая переменная | 0…m × n − 1 |
|  | `i` | Индекс строки | цел. | простая переменная | 0…m − 1 |
|  | `j` | Индекс столбца | цел. | простая переменная | 0…n − 1 |
|  | `firstUnordered` | Индекс первой неупорядоченной строки. Значение m означает, что все строки возрастают | цел. | простая переменная | 0…m |
|  | `start` | Индекс первой строки для суммирования | цел. | простая переменная | 0…m − 1 |
|  | `input` | Входной файл | FILE* | простая переменная |  |
|  | `output` | Выходной файл | FILE* | простая переменная |  |
|  | `writeFailed` | Ошибка записи | лог. | простая переменная |  |
|  | `token` | Текст числа | симв. | массив символов (33) |  |
|  | `separator` | Разделитель | симв. | простая переменная |  |
|  | `end` | Указатель на конец числа | char* | простая переменная |  |
|  | `fields` | Число прочитанных полей | цел. | простая переменная | −1…2 |
|  | `value` | Значение до проверки диапазона | цел. | простая переменная |  |

`maxRows = maxColumns = 100` — предельные размеры матрицы.

## 3. Входная форма

```text
<m> <n>
<a₁₁> <a₁₂> … <a₁ₙ>
<a₂₁> <a₂₂> … <a₂ₙ>
…
<aₘ₁> <aₘ₂> … <aₘₙ>
```

Размеры от 1 до 100. Ввести `m × n` целых чисел типа `int` по строкам, до 32 символов на число со знаком. Примеры — [ordered.txt](ordered.txt) и [unordered.txt](unordered.txt).

## 4. Выходная форма

Когда все строки строго возрастают, выходной файл содержит две строки.

```text
Все строки упорядочены по возрастанию: да
Общая сумма = <сумма>
```

Если выявлено нарушение, выводится также номер первой обнаруженной строки. Нумерация начинается с единицы.

```text
Все строки упорядочены по возрастанию: нет
Номер первой неупорядоченной строки = <номер>
Общая сумма = <сумма>
```

## 5. Аномалии

Программа выдаёт сообщение в стандартный поток ошибок и присваивает `exitCode = 1` при неверном числе аргументов, ошибке открытия, чтения или записи файла, размере вне диапазона от 1 до 100, недопустимом значении либо нехватке входных данных.

## 6. Метод

1. Прочитать размеры и элементы через `fscanf`. Проверить преобразование каждого поля функцией `strtol` и диапазон `int`. После проверки размеров прочитать `m × n` элементов по строкам.
2. Начать с `firstUnordered = m`. При первой паре `a[i][j−1] ≥ a[i][j]` запомнить индекс строки и прекратить оба цикла. Строка из одного числа всегда упорядочена.
3. Если нарушений нет, начать с нулевой строки, иначе с первой неупорядоченной. До конца матрицы суммировать все элементы строк с `a[i][0] > 0`.

## 7. Тестовые примеры

| № теста | Входные данные | Ожидаемые результаты | Смысл теста |
| ---: | --- | --- | --- |
| 1 | `m = 4, n = 18`<br>`a = {{-17, -16, -15, -14, -13, -12, -11, -10, -9, -8, -7, -6, -5, -4, -3, -2, -1, 0}, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17}, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18}, {20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37}}` | `Все строки возрастают — да`<br>`Сумма = 684` | Обрабатывается вся матрица. В сумму входят строки 3 и 4 (171 + 513). |
| 2 | `m = 4, n = 18`<br>`a = {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18}, {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 18}, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17}, {3, 2, 1, -1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15}}` | `Все строки возрастают — нет`<br>`Первая неупорядоченная строка = 2`<br>`Сумма = 74` | Равные соседи во второй строке нарушают возрастание. В сумму входят строки 2 и 4 (188 − 114). |
| 3 | `m = 3, n = 2`<br>`a = {{2, 1}, {-3, -4}, {3, 3}}` | `Все строки возрастают — нет`<br>`Первая неупорядоченная строка = 1`<br>`Сумма = 9` | Первая строка сразу нарушает порядок. Она включается в сумму. |
| 4 | `m = 3, n = 2`<br>`a = {{1, 2}, {0, 3}, {5, -7}}` | `Все строки возрастают — нет`<br>`Первая неупорядоченная строка = 3`<br>`Сумма = −2` | Нарушение в последней строке. В её сумме учитывается отрицательный элемент. |
| 5 | `m = 4, n = 1`<br>`a = {{-2}, {0}, {2147483647}, {2147483647}}` | `Все строки возрастают — да`<br>`Сумма = 4294967294` | В каждой строке один элемент. Сумма превышает верхнюю границу 32-битного `int`. |
| 6 | `m = 1, n = 3`<br>`a = {{-2147483648, 0, 2147483647}}` | `Все строки возрастают — да`<br>`Сумма = 0` | Проверяются минимальное и максимальное значения 32-битного `int` и случай без подходящих строк. |
| 7 | `m = 100, n = 100`<br>`Каждая строка = {1, 2, …, 100}` | `Все строки возрастают — да`<br>`Сумма = 505000` | Обрабатывается весь массив максимального размера. |
| 8 | `m = 101, n = 1` или `m = 1, n = 101` | Ошибка ввода, код 1 | Превышение предела по каждой оси |

## 8. Блок-схемы

### Основная программа

```mermaid
flowchart TD
    start(["Начало"]) --> init["exitCode = 0, input = nullptr"]
    init --> arguments{"argc = 3?"}
    subgraph badArguments ["Ошибка аргументов"]
        argsError[/"Вывести форму запуска"/] --> argsFailure["exitCode = 1"]
        argsFailure --> argsJoin
    end
    subgraph validArguments ["Оба имени файла заданы"]
        openInput["Открыть входной файл"] --> inputOpen{"Входной файл открыт?"}
        subgraph noInput ["Ошибка открытия для чтения"]
            inputError[/"Сообщить об ошибке открытия"/] --> inputFailure["exitCode = 1"]
            inputFailure --> inputOpenJoin
        end
        inputOpen -->|+| inputOpenJoin((" "))
        inputOpen -->|−| inputError
        inputOpenJoin --> argsJoin
    end
    arguments -->|+| openInput
    arguments -->|−| argsError
    argsJoin((" "))
    argsJoin --> initData["Объявить a[100][100], m = 0, n = 0"]
    initData --> readGate{"exitCode = 0?"}
    subgraph reading ["Чтение входного файла"]
        initFields["fieldCount = 2"]
        initFields --> readFields[/"Считать размеры и проверить диапазон от 1 до 100. Затем считать элементы"/]
        readFields --> closeInput["Закрыть входной файл"]
        closeInput --> readJoin
    end
    readGate -->|+| initFields
    readGate -->|−| readJoin((" "))
    readJoin --> initResult["firstUnordered = m, sum = 0"]
    initResult --> calcGate{"exitCode = 0?"}
    subgraph calculate ["Проверка строк и суммирование"]
        search["Найти firstUnordered"] --> startJoin["start = 0 при firstUnordered = m, иначе firstUnordered"]
        startJoin --> sum["Суммировать элементы выбранных строк"]
        sum --> calcJoin
    end
    calcGate -->|+| search
    calcGate -->|−| calcJoin((" "))
    calcJoin --> writeGate{"exitCode = 0?"}
    subgraph writing ["Запись результата"]
        openOutput["Открыть выходной файл"] --> outputOpen{"Выходной файл открыт?"}
        subgraph noOutput ["Ошибка открытия для записи"]
            outputError[/"Сообщить об ошибке открытия"/] --> outputFailure["exitCode = 1"]
            outputFailure --> outputJoin
        end
        subgraph validOutput ["Выходной файл открыт"]
            reportStatus[/"Вывести подпись для признака упорядоченности"/] --> ordered{"firstUnordered = m?"}
            subgraph reportOrdered ["Нарушений нет"]
                writeYes[/"Вывести «да»"/] --> indexJoin
            end
            subgraph reportFound ["Нарушение обнаружено"]
                writeIndex[/"Вывести «нет» и firstUnordered + 1"/] --> indexJoin
            end
            ordered -->|+| writeYes
            ordered -->|−| writeIndex
            indexJoin((" "))
            indexJoin --> writeSum[/"Вывести sum"/]
            writeSum --> closeOutput["Проверить запись и закрыть выходной файл"]
            closeOutput --> written{"Запись и закрытие успешны?"}
            subgraph badWrite ["Ошибка записи"]
                writeError[/"Сообщить об ошибке записи"/] --> writeFailure["exitCode = 1"]
                writeFailure --> writeJoin
            end
            written -->|+| writeJoin((" "))
            written -->|−| writeError
            writeJoin --> outputJoin
        end
        outputOpen -->|+| reportStatus
        outputOpen -->|−| outputError
        outputJoin((" "))
        outputJoin --> exitJoin
    end
    writeGate -->|+| openOutput
    writeGate -->|−| exitJoin((" "))
    exitJoin --> returnCode["return exitCode"]
    returnCode --> finish(["Конец"])
```

### Фрагмент main. Поиск первой неупорядоченной строки

```mermaid
flowchart TD
    start(["Начало"]) --> initialize["firstUnordered = m"]
    subgraph rowLoop ["Внешний цикл for"]
        rowStart["i = 0"] --> rowEntry((" "))
        rowEntry --> rowCondition{"i ≤ m − 1 и firstUnordered = m?"}
        subgraph rowBody ["Тело внешнего цикла"]
            rowBodyEntry((" ")) --> columnStart
            subgraph columnLoop ["Внутренний цикл for"]
                columnStart["j = 1"] --> columnEntry((" "))
                columnEntry --> columnCondition{"j ≤ n − 1 и firstUnordered = m?"}
                subgraph columnBody ["Тело внутреннего цикла"]
                    columnBodyEntry((" ")) --> violation{"a[i][j − 1] ≥ a[i][j]?"}
                    subgraph found ["Нарушение обнаружено"]
                        save["firstUnordered = i"] --> comparisonJoin
                    end
                    violation -->|+| save
                    violation -->|−| comparisonJoin((" "))
                    comparisonJoin --> columnStep
                end
                columnCondition -->|+| columnBodyEntry
                columnCondition -->|−| columnLoopExit((" "))
                columnStep["j = j + 1"]
                columnStep --> columnEntry
            end
            columnLoopExit --> rowBodyExit((" "))
        end
        rowCondition -->|+| rowBodyEntry
        rowCondition -->|−| rowLoopExit((" "))
        rowBodyExit --> rowStep["i = i + 1"]
        rowStep --> rowEntry
    end
    initialize --> rowStart
    rowLoopExit --> finish(["Конец"])
```

### Фрагмент main. Суммирование элементов выбранных строк

```mermaid
flowchart TD
    start(["Начало"])
    subgraph rowLoop ["Цикл по обрабатываемым строкам"]
        rowEntry((" ")) --> rows{{"i = start, m − 1, шаг 1"}}
        subgraph rowBody ["Тело внешнего цикла"]
            rowBodyEntry((" ")) --> positive{"a[i][0] > 0?"}
            subgraph selected ["Строка с положительным первым элементом"]
                selectedEntry((" ")) --> columnEntry
                subgraph columnLoop ["Цикл по элементам строки"]
                    columnEntry((" ")) --> columns{{"j = 0, n − 1, шаг 1"}}
                    subgraph columnBody ["Тело внутреннего цикла"]
                        columnBodyEntry((" ")) --> add["sum = sum + a[i][j]"]
                        add --> columnEntry
                    end
                    columns -->|+| columnBodyEntry
                    columns -->|−| columnLoopExit((" "))
                end
                columnLoopExit --> selectedExit((" "))
            end
            positive -->|+| selectedEntry
            positive -->|−| selectionJoin((" "))
            selectedExit --> selectionJoin
            selectionJoin --> rowEntry
        end
        rows -->|+| rowBodyEntry
        rows -->|−| rowLoopExit((" "))
    end
    start --> rowEntry
    rowLoopExit --> finish(["Конец"])
```

## 9. Сборка и запуск

```sh
cd lab06/variant17
c++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o /tmp/lab06
/tmp/lab06 ordered.txt /tmp/lab06-ordered-result.txt
/tmp/lab06 unordered.txt /tmp/lab06-unordered-result.txt
```
