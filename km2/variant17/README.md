# КМ 2. Строки матрицы с отрицательной суммой

**Вариант 17 · C++17**

## 1. Постановка задачи

Даны две прямоугольные целочисленные матрицы и положительная величина `limit`. Для каждой матрицы, все элементы которой удовлетворяют условию `|a[i][j]| < limit`, вывести её номер и количество строк с отрицательной суммой элементов. Если подходят обе матрицы, вывести оба результата. Если не подходит ни одна, вывести сообщение. Строка с нулевой суммой в подсчёт не входит.

Матрицы хранятся в двух отдельных двумерных массивах фиксированного размера `a` и `b`. Проверка элементов и подсчёт суммы отдельной строки выполняются в подпрограмме `checkRow`. При первом нарушении границы заканчивается проверка строки и остальных строк этой матрицы.

## 2. Таблицы данных

### Основная программа

| Класс | Имя | Смысл | Тип | Структура | Диапазон |
| --- | --- | --- | --- | --- | --- |
| Входные данные | `argc` | Число аргументов | цел. | простая переменная | 3 |
|  | `argv` | Имена программы и файлов | char* | массив указателей |  |
|  | `a, b` | Две матрицы | цел. | двумерный массив (до 100 × 100) |  |
|  | `rowsA, colsA, rowsB, colsB` | Размеры матриц | цел. | простая переменная | 1…100 |
|  | `limit` | Положительная граница модуля | цел. | простая переменная | > 0 |
| Выходные данные | `countA, countB` | Число строк с отрицательной суммой или −1 | цел. | простая переменная | −1…100 |
|  | `exitCode` | Код завершения | цел. | простая переменная | 0 или 1 |
| Промежуточные данные | `input` | Входной файл | std::ifstream | поток |  |
|  | `output` | Выходной файл | std::ofstream | поток |  |
|  | `i` | Индекс строки | цел. | простая переменная |  |
|  | `rowResult` | Результат проверки строки | цел. | простая переменная | −1, 0, 1 |

`maxSize = 100` — предел по каждой оси. `outsideLimit = −1` обозначает нарушение границы.

### checkRow

| Класс | Имя | Смысл | Тип | Структура | Диапазон |
| --- | --- | --- | --- | --- | --- |
| Входные данные | `row` | Строка матрицы | цел. | одномерный массив |  |
|  | `columns` | Число столбцов | цел. | простая переменная | 1…100 |
|  | `limit` | Строгая граница модуля | цел. | простая переменная | > 0 |
| Выходные данные | `result` | Результат проверки строки | цел. | простая переменная | −1, 0, 1 |
| Промежуточные данные | `j` | Индекс столбца | цел. | простая переменная | 0…columns − 1 |
|  | `element` | Текущий элемент | цел. | простая переменная |  |
|  | `withinLimit` | Все элементы в допустимых пределах | лог. | простая переменная |  |
|  | `sum` | Сумма элементов строки | цел. (long long) | простая переменная |  |

## 3. Входная форма

```text
<limit>
<строки первой матрицы> <столбцы первой матрицы>
<элементы первой матрицы по строкам>
<строки второй матрицы> <столбцы второй матрицы>
<элементы второй матрицы по строкам>
```

Пример — `4  1 1  0  1 2  -1 -2`. Числа разделяются пробельными символами. Известная функция `readData` читает их через `>>`, проверяет размеры каждой матрицы до заполнения массива и возвращает `false` при ошибке чтения или недопустимых размерах. Положительность `limit` проверяет основная программа.

## 4. Выходная форма

Известная функция `writeResult` записывает через `<<` по строке для каждой матрицы с неотрицательным счётчиком. Нумерация матриц начинается с единицы. Если подходят обе, результат первой идёт первым.

```text
Матрица 1: <число строк с отрицательной суммой>
Матрица 2: <число строк с отрицательной суммой>
```

Если обе матрицы отклонены, файл содержит одну строку.

```text
Подходящих матриц нет
```

## 5. Аномалии

Программа сообщает об ошибке в стандартный поток ошибок и завершается с кодом 1 в следующих случаях.

- Передано неверное число аргументов.
- Входной файл недоступен, данные отсутствуют или не читаются как целые числа типа `int`, размер выходит за диапазон от 1 до 100 либо `limit` неположителен.
- Выходной файл не открывается для записи или поток сигнализирует об ошибке после записи и закрытия.

При ошибке ввода выходной файл не открывается. Сообщение об отсутствии подходящих матриц является обычным результатом с кодом 0.

## 6. Метод

1. Проверять матрицы независимо. Передать в `checkRow` строку, число столбцов и `limit`.
2. Пока `−limit < element < limit`, накапливать сумму в `long long`. Сравнение без взятия модуля допустимо и для минимального `int`.
3. При нарушении вернуть −1, заменить этим значением счётчик и прекратить обход текущей матрицы. Иначе прибавить к счётчику 1 при отрицательной сумме и 0 в остальных случаях.

## 7. Тестовые примеры

| № теста | Входные данные | Ожидаемые результаты | Смысл теста |
| ---: | --- | --- | --- |
| 1 | `limit = 5`<br>`rows = 3, cols = 2`<br>`a = {{-2, 1}, {-1, 1}, {0, -3}}`<br>`rows = 1, cols = 2`<br>`b = {{-5, -1}}` | `Матрица 1: 2` | Подходит первая — строка с нулевой суммой пропущена |
| 2 | `limit = 5`<br>`rows = 1, cols = 2`<br>`a = {{0, 5}}`<br>`rows = 2, cols = 1`<br>`b = {{-4}, {0}}` | `Матрица 2: 1` | Подходит вторая |
| 3 | `limit = 4`<br>`rows = 1, cols = 1`<br>`a = {{0}}`<br>`rows = 1, cols = 2`<br>`b = {{-1, -2}}` | `Матрица 1: 0`<br>`Матрица 2: 1` | Подходят обе |
| 4 | `limit = 3`<br>`rows = 1, cols = 1`<br>`a = {{3}}`<br>`rows = 1, cols = 1`<br>`b = {{-3}}` | `Подходящих матриц нет` | Ни одна не подходит — значения на обеих границах отклонены |
| 5 | `limit = 5`<br>`rows = 2, cols = 1`<br>`a = {{-1}, {5}}`<br>`rows = 1, cols = 1`<br>`b = {{0}}` | `Матрица 2: 0` | Нарушение после подходящей строки — накопленный результат первой матрицы отброшен |
| 6 | `limit = 2147483647`<br>`rows = 1, cols = 2`<br>`a = {{-2147483646, -2147483646}}`<br>`rows = 1, cols = 1`<br>`b = {{-2147483648}}` | `Матрица 1: 1` | Крайние значения 32-разрядного `int` — сумма первой строки равна −4294967292 |
| 7 | `limit = 2`<br>`a — 100 × 100, все элементы −1`<br>`b — 100 × 100, все элементы 1` | `Матрица 1: 100`<br>`Матрица 2: 0` | Максимальные размеры |
| 8 | `limit = 5`<br>`rows = 1, cols = 1`<br>`a = {{0}}`<br>`rows = 1, cols = 101` | Диагностика в стандартном потоке ошибок, код 1 | Недопустимый размер второй матрицы |
| 9 | `limit = 5`<br>`rows = 1, cols = 1`<br>`a = {{0}}`<br>`rows = 1, cols = 2`<br>`b = {{-1}}` | Диагностика в стандартном потоке ошибок, код 1 | У второй матрицы не хватает элемента |
| 10 | `limit = 0`<br>`rows = 1, cols = 1`<br>`a = {{0}}`<br>`rows = 1, cols = 1`<br>`b = {{0}}` | Диагностика в стандартном потоке ошибок, код 1 | Нулевой предел |

## 8. Блок-схемы

### Основная программа `main`

```mermaid
flowchart TD
    start(["Начало"]) --> init["Объявить a и b, обнулить countA, countB и exitCode"]
    init --> args{"argc = 3?"}
    args -->|−| argsError[/"Попросить указать два файла"/]
    argsError --> argsFailure["exitCode = 1"]
    argsFailure --> inputJoin((" "))

    subgraph inputStage ["Чтение данных"]
        openInput["Открыть входной файл"] --> inputOpen{"Входной файл открыт?"}
        inputOpen -->|−| openInputError[/"Сообщить об ошибке открытия"/]
        openInputError --> openInputFailure["exitCode = 1"]
        inputOpen -->|+| read[["Вызвать readData для a и b"]]
        read --> validData{"Чтение успешно и limit больше 0?"}
        validData -->|−| dataError[/"Сообщить о некорректном вводе"/]
        dataError --> dataFailure["exitCode = 1"]
        validData -->|+| closeInput((" "))
        dataFailure --> closeInput
        closeInput --> endInput["Выйти из блока и закрыть входной поток"]
        endInput --> inputExit((" "))
        openInputFailure --> inputExit
    end

    args -->|+| openInput
    inputExit --> inputJoin
    inputJoin --> ready{"exitCode = 0?"}
    ready -->|−| finishJoin((" "))

    subgraph rowsAStage ["Проверка строк матрицы a"]
        initRowA["i = 0"] --> rowEntryA((" "))
        rowEntryA --> rowLoopA{"i меньше rowsA и countA отличается от outsideLimit?"}
        rowLoopA -->|+| callRowA[["rowResult = checkRow(a[i], colsA, limit)"]]
        callRowA --> outsideA{"rowResult = outsideLimit?"}
        outsideA -->|+| rejectA["countA = outsideLimit"]
        outsideA -->|−| addA["countA = countA + rowResult"]
        rejectA --> rowJoinA((" "))
        addA --> rowJoinA
        rowJoinA --> nextRowA["Увеличить i"]
        nextRowA --> rowEntryA
        rowLoopA -->|−| rowsExitA((" "))
    end

    subgraph rowsBStage ["Проверка строк матрицы b"]
        initRowB["i = 0"] --> rowEntryB((" "))
        rowEntryB --> rowLoopB{"i меньше rowsB и countB отличается от outsideLimit?"}
        rowLoopB -->|+| callRowB[["rowResult = checkRow(b[i], colsB, limit)"]]
        callRowB --> outsideB{"rowResult = outsideLimit?"}
        outsideB -->|+| rejectB["countB = outsideLimit"]
        outsideB -->|−| addB["countB = countB + rowResult"]
        rejectB --> rowJoinB((" "))
        addB --> rowJoinB
        rowJoinB --> nextRowB["Увеличить i"]
        nextRowB --> rowEntryB
        rowLoopB -->|−| rowsExitB((" "))
    end

    ready -->|+| initRowA
    rowsExitA --> initRowB
    subgraph outputStage ["Запись результата"]
        openOutput["Открыть выходной файл"] --> outputOpen{"Выходной файл открыт?"}
        outputOpen -->|−| openOutputError[/"Сообщить об ошибке открытия"/]
        openOutputError --> openOutputFailure["exitCode = 1"]
        outputOpen -->|+| write[["Вызвать writeResult(output, countA, countB)"]]
        write --> closeOutput["Закрыть выходной поток"]
        closeOutput --> written{"Поток в исправном состоянии?"}
        written -->|−| writeError[/"Сообщить об ошибке записи"/]
        writeError --> writeFailure["exitCode = 1"]
        written -->|+| writeJoin((" "))
        writeFailure --> writeJoin
        writeJoin --> outputExit((" "))
        openOutputFailure --> outputExit
    end
    rowsExitB --> openOutput
    outputExit --> finishJoin
    finishJoin --> returnCode["Вернуть exitCode"]
    returnCode --> finish(["Конец"])
```

### Подпрограмма `checkRow`

```mermaid
flowchart TD
    start(["Начало"]) --> init["sum = 0, withinLimit = true, j = 0"]
    init --> loopEntry
    subgraph scan ["Проверка элементов строки"]
        loopEntry((" ")) --> loop{"j меньше columns и withinLimit?"}
        loop -->|+| check["element = row[j]. Вычислить withinLimit по строгим границам"]
        check --> inside{"withinLimit?"}
        inside -->|+| add["sum = sum + element"]
        inside -->|−| stepJoin((" "))
        add --> stepJoin
        stepJoin --> next["Увеличить j"]
        next --> loopEntry
        loop -->|−| loopExit((" "))
    end
    loopExit --> initResult["result = outsideLimit"]
    initResult --> valid{"withinLimit?"}
    valid -->|−| resultJoin((" "))
    subgraph countRow ["Строка прошла проверку"]
        negative{"sum меньше 0?"}
        negative -->|+| counted["result = 1"]
        negative -->|−| skipped["result = 0"]
        counted --> countExit((" "))
        skipped --> countExit
    end
    valid -->|+| negative
    countExit --> resultJoin
    resultJoin --> returnResult["Вернуть result"]
    returnResult --> finish(["Конец"])
```

## 9. Сборка и запуск

В [main.cpp](main.cpp) функции `readData` и `writeResult` только объявлены. Проверка компиляции из корня проекта

```sh
cd km2/variant17
c++ -std=c++17 -Wall -Wextra -Wpedantic -c main.cpp -o /tmp/km2.o
```

Пример с внешними определениями в `io.cpp` и входными данными из раздела 7

```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic /tmp/km2.o io.cpp -o /tmp/km2
/tmp/km2 input.txt /tmp/km2-result.txt
```
