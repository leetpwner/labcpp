# Лабораторная работа № 4. Обработка одномерного массива

**Вариант 17 · C++17**

## 1. Постановка задачи

Проверить, есть ли в целочисленном массиве A хотя бы один нечётный элемент. Если такой элемент есть, вывести номер первого из них и найти минимум разностей A[i]² − A[i − 1]² для всех соседних пар. Если все элементы A чётные, по массивам координат X и Y подсчитать число точек внутри круга радиуса R с центром в начале координат, включая границу. Вычислить среднее арифметическое расстояний от начала координат до всех заданных точек.

Каждый массив содержит n = 17 + 1 = 18 элементов. Все данные читаются из входного файла с помощью `fscanf`, результат записывается в выходной файл с помощью `fprintf`. Имена файлов передаются аргументами командной строки.

## 2. Таблицы данных

| Назначение | Имя | Тип | Смысл |
| --- | --- | --- | --- |
| Входные | `size` | `int` | Размер массивов n. 18 |
| Входные | `a` | `int[18]` | Исходный массив A. Целые числа |
| Входные | `x`, `y` | `long double[18]` для каждого массива | Абсциссы и ординаты точек. Конечные вещественные числа |
| Входные | `radius` | `long double` | Радиус R. Конечное число, R ≥ 0 |
| Выходные | `firstOdd` | `int` | Индекс первого нечётного элемента. Значение −1 означает, что все элементы чётные. Номер в файле равен `firstOdd + 1` |
| Выходные | `minDifference` | `long long` | Минимальная разность квадратов соседних элементов. Целое число |
| Выходные | `count` | `int` | Число точек в пределах круга. От 0 до 18 |
| Выходные | `average` | `long double` | Среднее расстояние до всех точек. Два знака после десятичной точки |
| Промежуточные | `i` | `int` | Индекс элемента массива. От 0 до 17 |
| Промежуточные | `difference` | `long long` | Текущая разность квадратов. Целое число |
| Промежуточные | `distance` | `long double` | Расстояние до текущей точки. Неотрицательное число |
| Промежуточные | `exitCode` | `int` | Код завершения программы. 0 при успехе, 1 при ошибке |
| Константа | `expectedSize` | `const int` | Размер массивов 18 |
| Промежуточные | `value, current, previous` | `long long` | Число при чтении и соседние элементы перед возведением в квадрат |
| Входные | `argc`, `argv` | `int`, `char**` | Число аргументов и пути к файлам |
| Служебные | `file`, `inputValid`, `writeFailed` | `FILE*`, `bool`, `bool` | Файл, корректность ввода и ошибка записи |

## 3. Входная форма

```text
18
<A₁> … <A₁₈>
<X₁> … <X₁₈>
<Y₁> … <Y₁₈>
<R>
```

Координаты точки — `X[i]` и `Y[i]`. Дробная часть отделяется точкой. Примеры — [odd.txt](odd.txt) и [even.txt](even.txt).

## 4. Выходная форма

Сначала печатаются массивы A, X, Y и радиус. Затем выводятся строки для соответствующей ветви.

Если найден нечётный элемент, файл заканчивается следующими строками.

```text
Номер первого нечётного элемента массива A = <номер от 1 до 18>
Минимальная разность квадратов соседних элементов массива A = <минимум>
```

Если все элементы A чётные, в конце файла будут следующие строки.

```text
В массиве A нет нечётных элементов
Количество точек в пределах круга = <количество>
Среднее расстояние от начала координат = <среднее с двумя знаками после точки>
```

## 5. Аномалии

- Передано меньше двух имён файлов.
- Входной файл невозможно открыть для чтения.
- Размер отличается от 18, часть данных отсутствует, вместо числа указано другое значение, координата не является конечным числом или радиус недопустим.
- Выходной файл невозможно открыть для записи либо при записи возникла ошибка.

Программа печатает диагностику в стандартный поток ошибок и завершает работу с кодом 1.

## 6. Метод

1. Найти первый нечётный элемент. При его обнаружении прекратить поиск и вывести номер с единицы.
2. Если он найден, вычислить минимум `A[i]² − A[i−1]²` по всем соседним парам. Перед возведением в квадрат перевести числа в `long long`.
3. Иначе для каждой точки вычислить `d = hypot(x[i], y[i])`. При `d ≤ R` увеличить счётчик. В среднее включить все точки, прибавляя `d / 18` независимо от положения.

## 7. Тестовые примеры

| № | Входные данные | Ожидаемый результат | Что проверяется |
| --- | --- | --- | --- |
| 1 | 18<br>2 -4 -3 1 8 0 2 2 2 2 2 2 2 2 2 2 2 2<br>0 3 -3 6 0 0 0 0 0 0 0 0 0 0 0 0 0 0<br>0 4 -4 8 1 1 1 1 1 1 1 1 1 1 1 1 1 1<br>5 | Номер 3, минимум −64 | Первый нечётный элемент — отрицательный. Минимум (0² − 8²) получен в паре, где оба элемента чётные. |
| 2 | 18<br>2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2<br>0 3 -3 6 0 0 0 0 0 0 0 0 0 0 0 0 0 0<br>0 4 -4 8 1 1 1 1 1 1 1 1 1 1 1 1 1 1<br>5 | 17 точек, среднее 1.89 | Две точки на границе включены в подсчёт. Точка (6, 8) лежит снаружи, её расстояние 10 участвует в среднем 34 ÷ 18. |
| 3 | В A сначала −2147483648, затем 16 нулей и 1. X и Y состоят из нулей, R = 5 | Номер 18, минимум −4611686018427387904 | Поиск до последнего элемента и вычисление квадратов в `long long`. |
| 4 | В A только нули. Все 18 точек равны (1.5, 0), R = 1 | 0 точек, среднее 1.50 | Среднее вычисляется, даже когда все точки снаружи. |
| 5 | В A только нули. Одна точка (1, 0), остальные 17 в начале координат, R = 0 | 17 точек, среднее 0.06 | При нулевом радиусе учитываются точки в начале координат. |

## 8. Блок-схемы

### Основная программа

```mermaid
flowchart TD
    start(["Начало"]) --> init["exitCode = 0. Подготовить переменные и массивы"]
    init --> arguments{"argc ≤ 2?"}
    subgraph argumentsError ["Недостаточно аргументов"]
        missingArgs[/"Недостаточно параметров"/] --> argsFailure["exitCode = 1"]
        argsFailure --> argsJoin
    end
    subgraph argumentsReady ["Аргументов достаточно"]
        openInput["Открыть входной файл"] --> inputOpen{"Входной файл открыт?"}
        subgraph inputOpenError ["Входной файл не открыт"]
            inputError[/"Ошибка открытия для чтения"/] --> inputFailure["exitCode = 1"]
            inputFailure --> inputOpenJoin
        end
        inputOpen -->|−| inputError
        inputOpen -->|+| inputOpenJoin((" "))
        inputOpenJoin --> argsJoin
    end
    arguments -->|+| missingArgs
    arguments -->|−| openInput
    argsJoin((" "))
    argsJoin --> readGate{"exitCode = 0?"}
    subgraph inputReady ["Чтение входных данных"]
        read[/"Считать и проверить n, A, X, Y и R"/] --> closeInput["Закрыть входной файл"]
        closeInput --> valid{"Данные корректны?"}
        subgraph dataError ["Ошибка входных данных"]
            invalidData[/"Некорректные входные данные"/] --> dataFailure["exitCode = 1"]
            dataFailure --> dataJoin
        end
        valid -->|−| invalidData
        valid -->|+| dataJoin((" "))
        dataJoin --> readJoin
    end
    readGate -->|+| read
    readGate -->|−| readJoin((" "))
    readJoin --> processGate{"exitCode = 0?"}
    subgraph process ["Вычисление и запись результата"]
        openOutput["Открыть выходной файл"] --> outputOpen{"Выходной файл открыт?"}
        subgraph outputOpenError ["Выходной файл не открыт"]
            outputError[/"Ошибка открытия для записи"/] --> outputFailure["exitCode = 1"]
            outputFailure --> outputOpenJoin
        end
        subgraph outputReady ["Выходной файл открыт"]
            echoInput[/"Вывести A, X, Y и R"/] --> search["Найти firstOdd"]
            search --> oddFound{"firstOdd ≠ −1?"}
            subgraph oddReport ["Есть нечётный элемент"]
                difference["Найти минимальную разность квадратов"] --> oddResult[/"Вывести firstOdd + 1 и минимальную разность"/]
                oddResult --> resultJoin
            end
            subgraph evenReport ["Все элементы чётные"]
                points["Подсчитать точки и найти среднее расстояние"] --> pointResult[/"Вывести сообщение, количество и среднее"/]
                pointResult --> resultJoin
            end
            oddFound -->|+| difference
            oddFound -->|−| points
            resultJoin((" "))
            resultJoin --> closeOutput["Проверить запись и закрыть выходной файл"]
            closeOutput --> written{"Запись и закрытие успешны?"}
            subgraph writeErrorBranch ["Ошибка записи или закрытия"]
                writeError[/"Ошибка записи"/] --> writeFailure["exitCode = 1"]
                writeFailure --> writeJoin
            end
            written -->|−| writeError
            written -->|+| writeJoin((" "))
            writeJoin --> outputOpenJoin
        end
        outputOpen -->|−| outputError
        outputOpen -->|+| echoInput
        outputOpenJoin((" "))
        outputOpenJoin --> exitJoin
    end
    processGate -->|+| openOutput
    processGate -->|−| exitJoin((" "))
    exitJoin --> returnCode["return exitCode"]
    returnCode --> finish(["Конец"])
```

### Поиск первого нечётного элемента в main

```mermaid
flowchart TD
    start(["Начало"]) --> init["firstOdd = −1"]
    subgraph searchLoop ["Цикл for с досрочным выходом"]
        initIndex["i = 0"] --> loopEntry((" "))
        loopEntry --> condition{"i ≤ n − 1 и firstOdd = −1?"}
        subgraph searchBody ["Тело цикла"]
            odd{"A[i] % 2 ≠ 0?"}
            subgraph oddBranch ["Если элемент нечётный"]
                found["firstOdd = i"] --> ifExit
            end
            odd -->|+| found
            odd -->|−| ifExit((" "))
            ifExit --> increment
        end
        condition -->|+| odd
        increment["i = i + 1"]
        increment --> loopEntry
        condition -->|−| loopExit((" "))
    end
    init --> initIndex
    loopExit --> finish(["Конец"])
```

### Минимальная разность квадратов в main

```mermaid
flowchart TD
    start(["Начало"]) --> init["minDifference = LLONG_MAX"]
    subgraph differenceLoop ["Цикл for по соседним парам"]
        loopEntry((" ")) --> loop{{"i = 1, n − 1, 1"}}
        subgraph differenceBody ["Тело цикла"]
            difference["difference = A[i]² − A[i − 1]²"] --> smaller{"difference меньше minDifference?"}
            subgraph smallerBranch ["Если разность меньше минимума"]
                update["minDifference = difference"] --> ifExit
            end
            smaller -->|+| update
            smaller -->|−| ifExit((" "))
            ifExit --> loopEntry
        end
        loop -->|+| difference
        loop -->|−| loopExit((" "))
    end
    init --> loopEntry
    loopExit --> finish(["Конец"])
```

### Подсчёт точек и среднего расстояния в main

```mermaid
flowchart TD
    start(["Начало"]) --> init["count = 0, average = 0"]
    subgraph pointsLoop ["Цикл for по точкам"]
        loopEntry((" ")) --> loop{{"i = 0, n − 1, 1"}}
        subgraph pointsBody ["Тело цикла"]
            distance["distance = hypot(X[i], Y[i])"] --> inside{"distance ≤ R?"}
            subgraph insideBranch ["Если точка в пределах круга"]
                countPoint["count = count + 1"] --> ifExit
            end
            inside -->|+| countPoint
            inside -->|−| ifExit((" "))
            ifExit --> addDistance["average = average + distance / n"]
            addDistance --> loopEntry
        end
        loop -->|+| distance
        loop -->|−| loopExit((" "))
    end
    init --> loopEntry
    loopExit --> finish(["Конец"])
```

## 9. Сборка и запуск

```sh
cd lab4
c++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o /tmp/lab4
/tmp/lab4 odd.txt /tmp/lab4-odd-result.txt
/tmp/lab4 even.txt /tmp/lab4-even-result.txt
```
