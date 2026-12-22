# Лабораторная работа № 4. Обработка одномерного массива

**Вариант 17 · C++17**

## 1. Постановка задачи

Проверить, есть ли в целочисленном массиве A хотя бы один нечётный элемент. Если такой элемент есть, вывести номер первого из них и найти минимум разностей A[i]² − A[i − 1]² для всех соседних пар. Если все элементы A чётные, по массивам координат X и Y подсчитать число точек внутри круга радиуса R с центром в начале координат, включая границу. Вычислить среднее арифметическое расстояний от начала координат до всех заданных точек.

Каждый массив содержит n = 17 + 1 = 18 элементов. Все данные читаются из входного файла с помощью `fscanf`, результат записывается в выходной файл с помощью `fprintf`. Имена файлов передаются аргументами командной строки.

## 2. Таблицы данных

| Класс | Имя | Смысл | Тип | Структура | Диапазон |
| --- | --- | --- | --- | --- | --- |
| Входные данные | `size` | Размер массивов | цел. | простая переменная | 18 |
|  | `a` | Исходный массив A. Целые числа | цел. | одномерный массив (18) |  |
|  | `x, y` | Абсциссы и ординаты точек. Конечные вещественные числа | вещ. (long double) | одномерный массив (18) |  |
|  | `radius` | Радиус круга | вещ. (long double) | простая переменная | ≥ 0 |
|  | `argc` | Число аргументов | цел. | простая переменная | ≥ 3 |
|  | `argv` | Имена программы и файлов | char* | массив указателей |  |
| Выходные данные | `firstOdd` | Индекс первого нечётного элемента или −1 | цел. | простая переменная | −1…17 |
|  | `minDifference` | Минимальная разность квадратов соседних элементов. Целое число | цел. (long long) | простая переменная |  |
|  | `count` | Число точек в круге | цел. | простая переменная | 0…18 |
|  | `average` | Среднее расстояние до всех точек. Два знака после десятичной точки | вещ. (long double) | простая переменная | ≥ 0 |
|  | `exitCode` | Код завершения | цел. | простая переменная | 0 или 1 |
| Промежуточные данные | `i` | Индекс элемента массива | цел. | простая переменная | 0…17 |
|  | `difference` | Текущая разность квадратов. Целое число | цел. (long long) | простая переменная |  |
|  | `distance` | Расстояние до текущей точки. Неотрицательное число | вещ. (long double) | простая переменная | ≥ 0 |
|  | `value, current, previous` | Число при чтении и соседние элементы перед возведением в квадрат | цел. (long long) | простая переменная |  |
|  | `file` | Файл данных | FILE* | простая переменная |  |
|  | `inputValid` | Корректность ввода | лог. | простая переменная |  |
|  | `writeFailed` | Ошибка записи | лог. | простая переменная |  |

`expectedSize = 18` — размер каждого массива.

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

| № теста | Входные данные | Ожидаемые результаты | Смысл теста |
| ---: | --- | --- | --- |
| 1 | `size = 18`<br>`a = {2, -4, -3, 1, 8, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}`<br>`x = {0, 3, -3, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}`<br>`y = {0, 4, -4, 8, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}`<br>`radius = 5` | `Номер 3`<br>`минимум −64` | Первый нечётный элемент — отрицательный. Минимум (0² − 8²) получен в паре, где оба элемента чётные. |
| 2 | `size = 18`<br>`a = {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}`<br>`x = {0, 3, -3, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}`<br>`y = {0, 4, -4, 8, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}`<br>`radius = 5` | `17 точек`<br>`среднее 1.89` | Две точки на границе включены в подсчёт. Точка (6, 8) лежит снаружи, её расстояние 10 участвует в среднем 34 ÷ 18. |
| 3 | `size = 18`<br>`a = {-2147483648, 16 нулей, 1}`<br>`x, y — по 18 нулей`<br>`radius = 5` | `Номер 18`<br>`минимум −4611686018427387904` | Поиск до последнего элемента и вычисление квадратов в `long long`. |
| 4 | `size = 18`<br>`a, y — по 18 нулей`<br>`x — 18 значений 1.5`<br>`radius = 1` | `0 точек`<br>`среднее 1.50` | Среднее вычисляется, даже когда все точки снаружи. |
| 5 | `size = 18`<br>`a, y — по 18 нулей`<br>`x = {1, 17 нулей}`<br>`radius = 0` | `17 точек`<br>`среднее 0.06` | При нулевом радиусе учитываются точки в начале координат. |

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
cd lab04/variant17
c++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o /tmp/lab04
/tmp/lab04 odd.txt /tmp/lab04-odd-result.txt
/tmp/lab04 even.txt /tmp/lab04-even-result.txt
```
