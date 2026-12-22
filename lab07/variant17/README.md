# Лабораторная работа № 7. Строки

**Вариант 17 · C++17**

## 1. Постановка задачи

Из каждой строки файла выбрать слова заданной длины. Сохранить порядок, между словами оставить один пробел. Вывести исходные данные и два результата — со стандартными строковыми функциями и при посимвольном обходе.

## 2. Таблицы данных

| Класс | Имя | Смысл | Тип | Структура | Диапазон |
| --- | --- | --- | --- | --- | --- |
| Входные данные | `argv[1], argv[2]` | Пути входного и выходного файлов | char* | строка |  |
|  | `length` | Заданная длина слова | цел. (size_t) | простая переменная | ≥ 0 |
|  | `source` | Исходный текст после первого пробела | char* | строка |  |
| Выходные данные | `result` | Результат отбора с завершающим `\0` | симв. | массив символов (maxRecordSize + 1) |  |
| Промежуточные данные | `record` | Буфер записи | симв. | массив символов (maxRecordSize + 2) |  |
|  | `pos` | Позиция записи | цел. (size_t) | простая переменная | 0…maxRecordSize + 1 |
|  | `recordTooLong` | Запись превышает допустимый размер | лог. | простая переменная |  |
|  | `number` | Номер записи | цел. (size_t) | простая переменная | ≥ 1 |
|  | `sourceStart` | Начало текста | цел. (size_t) | простая переменная |  |
|  | `start, end` | Начальная позиция и позиция сразу после текущего слова | цел. (size_t) | простая переменная |  |
|  | `wordLength` | Длина текущего слова | цел. (size_t) | простая переменная |  |
|  | `separator` | Индекс разделителя | цел. (size_t) | простая переменная |  |
|  | `digit` | Значение цифры | цел. (size_t) | простая переменная | 0…9 |
|  | `maxLength` | Максимальная длина | цел. (size_t) | простая переменная |  |
|  | `writePos, i, j` | Позиции записи, обхода и копирования | цел. (size_t) | простая переменная |  |
|  | `success` | Успешность обработки | лог. | простая переменная |  |
|  | `fileError` | Ошибка сравнения путей | std::error_code | простая переменная |  |
|  | `recordsValid` | Все прочитанные записи имеют корректный формат | лог. | простая переменная |  |

`maxRecordSize = 2 097 152` — предел длины записи в байтах.

## 3. Входная форма

Одна запись на строку — десятичная длина, пробел и текст. Ввод заканчивается в конце файла. Пример — `3   cat   a dog elephant`. После первого пробела текст может быть пустым.

Размер записи до 2 МиБ без LF или CRLF. Последняя запись может не иметь перевода строки. Слова разделяются только пробелами, знаки препинания входят в слово. Длина измеряется в кодовых точках UTF-8.

## 4. Выходная форма

Для записи `3   cat   a dog elephant` файл содержит следующий блок.

```text
Запись 1
Длина = 3
Исходная строка = «  cat   a dog elephant»
Со стандартными функциями = «cat dog»
Без стандартных функций = «cat dog»
```

Блоки разделяются пустой строкой. Если подходящих слов нет, результат выводится как `«»`. Пустой входной файл даёт пустой выходной файл.

## 5. Аномалии

Код 1 означает ошибку. Проблемы с аргументами, совпадение файлов и ошибки ввода-вывода сообщаются в `stderr`.

Если длина отсутствует, не помещается в `std::size_t` или за ней нет пробела, в файл записывается исходная запись и `Ошибка формата`. Для слишком длинной записи выводится `Ошибка формата. Запись длиннее 2097152 байтов`. Обработка продолжается со следующей строки.

## 6. Метод

1. Прочитать запись, убрать CR перед LF и дописать `\0`. До первого пробела накапливать длину, проверяя `length ≤ (maxLength − digit) / 10`.
2. В первом способе найти конец слова через `strcspn`, подходящее слово скопировать через `memcpy`. Во втором выполнить поиск и копирование циклами.
3. В обоих способах считать только первые байты символов UTF-8, пропуская байты продолжения 128–191. Между выбранными словами ставить один пробел. Каждый результат завершать `\0` и выводить до повторного использования буфера.

## 7. Тестовые примеры

Оба способа должны дать одинаковые результаты. Первые шесть записей — в [input.txt](input.txt).

| № теста | Входные данные | Ожидаемые результаты | Смысл теста |
| ---: | --- | --- | --- |
| 1 | `length = 3`<br>source = `«  cat   a dog elephant»` | `«cat dog»` | Начальные и повторяющиеся пробелы |
| 2 | `length = 2`<br>source = `«ёж кот 🐈я»` | `«ёж 🐈я»` | Двухбайтовые и четырёхбайтовые символы UTF-8 |
| 3 | `length = 5`<br>source = `«один книга   кошка три»` | `«книга кошка»` | Кириллица и несколько слов нужной длины |
| 4 | `length = 4`<br>source = `«abc de»` | `«»` | Подходящих слов нет |
| 5 | `length = 0`<br>source = `«a bb»` | `«»` | Нулевая длина |
| 6 | `length = 3`<br>source = `«  дом  лес  кит»` | `«дом лес кит»` | Последнее слово без пробела после него |
| 7 | `length = 3`<br>source = `«   »` | `«»` | Исходная строка состоит из пробелов |
| 8 | `length = 5`<br>source = `«»` | `«»` | Пустая исходная строка |
| 9 | `length = 0`<br>2 097 150 букв `a`, затем CRLF | `«»` | Запись с префиксом `0 ` имеет ровно 2 МиБ |
| 10 | `length = 0`<br>2 097 151 буква `a`, затем CRLF и запись `3 cat` | Сообщение о превышении для первой записи, `«cat»` для второй | Чтение после слишком длинной записи |

## 8. Блок-схемы

### Основная программа

```mermaid
flowchart TD
    start(["Начало"]) --> prepare["Проверить аргументы и открыть разные файлы"]
    prepare --> ready{"Входной и выходной файлы открыты?"}
    subgraph openingError ["Ошибка подготовки"]
        openingReport[/"Вывести сообщение об ошибке"/] --> openingCode["Код завершения = 1"]
        openingCode --> exitJoin
    end
    subgraph working ["Файлы открыты"]
        init["recordsValid = истина"]
        subgraph recordLoop ["Цикл for по записям"]
            initNumber["number = 1"] --> loopEntry((" "))
            loopEntry --> read[["Считать запись до LF или конца файла и определить recordTooLong"]]
            read --> readOk{"Запись прочитана?"}
            subgraph recordBody ["Обработка одной записи"]
                writeNumber[/"Вывести номер записи"/] --> sizeCheck{"Превышен предел размера записи?"}
                subgraph oversized ["Запись длиннее допустимого"]
                    writeSizeError[/"Вывести сообщение о превышении предела"/] --> setSizeError["recordsValid = ложь"]
                    setSizeError --> sizeCheckJoin
                end
                subgraph withinLimit ["Запись укладывается в предел"]
                    parse["Разобрать цифры length и найти начало исходного текста"] --> valid{"Формат корректен?"}
                    subgraph validRecord ["Корректная запись"]
                        writeSource[/"Вывести length и source"/] --> calculate[["Получить результат со стандартными функциями"]]
                        calculate --> writeResults[/"Вывести первый результат"/]
                        writeResults --> manual[["Получить результат ручным способом в том же массиве"]]
                        manual --> writeManual[/"Вывести строку result"/]
                        writeManual --> validationJoin
                    end
                    subgraph invalidRecord ["Ошибка формата"]
                        writeFormatError[/"Вывести запись и сообщение об ошибке"/] --> setInvalid["recordsValid = ложь"]
                        setInvalid --> validationJoin
                    end
                    valid -->|+| writeSource
                    valid -->|−| writeFormatError
                    validationJoin((" "))
                    validationJoin --> sizeCheckJoin
                end
                sizeCheck -->|+| writeSizeError
                sizeCheck -->|−| parse
                sizeCheckJoin((" "))
                sizeCheckJoin --> writeBlank[/"Вывести пустую строку"/]
                writeBlank --> nextRecord
            end
            readOk -->|+| writeNumber
            nextRecord["Увеличить number"]
            nextRecord --> loopEntry
            readOk -->|−| loopExit((" "))
        end
        init --> initNumber
        loopExit --> close["Закрыть выходной файл и проверить состояние потоков"]
        close --> streamOk{"Чтение и запись успешны?"}
        subgraph ioSuccess ["Ввод и вывод завершены"]
            cleanRecords{"Все записи корректны?"}
            subgraph cleanRecordsBranch ["Все записи корректны"]
                successCode["Код завершения = 0"] --> recordsJoin
            end
            subgraph invalidRecordsBranch ["Обнаружены ошибки формата"]
                badFormatCode["Код завершения = 1"] --> recordsJoin
            end
            cleanRecords -->|+| successCode
            cleanRecords -->|−| badFormatCode
            recordsJoin((" "))
            recordsJoin --> ioJoin
        end
        subgraph ioError ["Ошибка ввода или вывода"]
            ioReport[/"Вывести сообщение об ошибке"/] --> ioCode["Код завершения = 1"]
            ioCode --> ioJoin
        end
        streamOk -->|+| cleanRecords
        streamOk -->|−| ioReport
        ioJoin((" "))
        ioJoin --> exitJoin
    end
    ready -->|+| init
    ready -->|−| openingReport
    exitJoin((" "))
    exitJoin --> finish(["Конец"])
```

### Отбор слов со стандартными функциями

```mermaid
flowchart TD
    start(["Начало"]) --> init["end = 0, writePos = 0"]
    subgraph wordsLoop ["Цикл for по словам"]
        initStart["start = 0"] --> loopEntry((" "))
        loopEntry --> found{"source[start] не равен нулю?"}
        subgraph wordBody ["Обработка одного слова"]
            findEnd["Найти end через strcspn"] --> measure["wordLength = 0"]
            subgraph lengthLoop ["Цикл подсчёта длины слова"]
                lengthEntry((" ")) --> countBytes{{"i = start, end − 1, 1"}}
                subgraph lengthBody ["Обработка байта слова"]
                    begins{"source[i] начинает кодовую точку?"}
                    subgraph newCharacter ["Начало кодовой точки"]
                        increase["Увеличить wordLength"] --> characterJoin
                    end
                    begins -->|+| increase
                    begins -->|−| characterJoin((" "))
                    characterJoin --> lengthEntry
                end
                countBytes -->|+| begins
                countBytes -->|−| lengthExit((" "))
            end
            measure --> lengthEntry
            lengthExit --> matches{"end больше start и wordLength = length?"}
            subgraph collect ["Подходящее слово"]
                needsSpace{"writePos ≠ 0?"}
                subgraph spaceBranch ["Перед словом нужен пробел"]
                    addSpace["Добавить пробел и увеличить writePos"] --> spaceJoin
                end
                needsSpace -->|+| addSpace
                needsSpace -->|−| spaceJoin((" "))
                spaceJoin --> addWord["Скопировать слово через memcpy и увеличить writePos"]
                addWord --> matchesJoin
            end
            matches -->|+| needsSpace
            matches -->|−| matchesJoin((" "))
            matchesJoin --> next
        end
        found -->|+| findEnd
        next["Если source[end] — пробел, увеличить end. Затем start = end"]
        next --> loopEntry
        found -->|−| loopExit((" "))
    end
    init --> initStart
    loopExit --> result[/"Записать нулевой байт в result[writePos]"/]
    result --> finish(["Конец"])
```

### Отбор слов без стандартных функций обработки строк

```mermaid
flowchart TD
    start(["Начало"]) --> input[/"Получить source, length и буфер result"/]
    input --> init["end = 0, writePos = 0"]
    subgraph wordsLoop ["Цикл for по словам"]
        initStart["start = 0"] --> loopEntry((" "))
        loopEntry --> remaining{"source[start] не равен нулю?"}
        subgraph body ["Тело внешнего цикла"]
            initWord["end = start, wordLength = 0"]
            subgraph scanLoop ["Поиск конца слова и подсчёт длины"]
                scanEntry((" ")) --> scan{"source[end] не ноль и не пробел?"}
                subgraph scanBody ["Обработка байта слова"]
                    begins{"source[end] начинает кодовую точку?"}
                    subgraph newCharacter ["Начало кодовой точки"]
                        increase["Увеличить wordLength"] --> characterJoin
                    end
                    begins -->|+| increase
                    begins -->|−| characterJoin((" "))
                    characterJoin --> nextByte
                end
                scan -->|+| begins
                nextByte["Увеличить end"]
                nextByte --> scanEntry
                scan -->|−| scanExit((" "))
            end
            initWord --> scanEntry
            scanExit --> matches{"end больше start и wordLength = length?"}
            subgraph collect ["Подходящее слово"]
                needsSpace{"writePos ≠ 0?"}
                subgraph spaceBranch ["Перед словом нужен пробел"]
                    addSpace["Записать пробел в result[writePos] и увеличить writePos"] --> spaceJoin
                end
                needsSpace -->|+| addSpace
                needsSpace -->|−| spaceJoin((" "))
                subgraph copyLoop ["Цикл копирования байтов слова"]
                    copyEntry((" ")) --> copy{{"j = start, end − 1, 1"}}
                    subgraph copyBody ["Тело копирования"]
                        addByte["Скопировать source[j] в result[writePos] и увеличить writePos"] --> copyEntry
                    end
                    copy -->|+| addByte
                    copy -->|−| copyExit((" "))
                end
                spaceJoin --> copyEntry
                copyExit --> collectExit((" "))
            end
            matches -->|+| needsSpace
            matches -->|−| matchesJoin((" "))
            collectExit --> matchesJoin
            matchesJoin --> advance
        end
        remaining -->|+| initWord
        advance["Если source[end] — пробел, увеличить end. Затем start = end"]
        advance --> loopEntry
        remaining -->|−| loopExit((" "))
    end
    init --> initStart
    loopExit --> result[/"Записать нулевой байт в result[writePos]"/]
    result --> finish(["Конец"])
```

## 9. Сборка и запуск

```sh
cd lab07/variant17
c++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o /tmp/lab07
/tmp/lab07 input.txt /tmp/lab07-result.txt
```
