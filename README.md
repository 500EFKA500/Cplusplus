# Cplusplus · Лабиринт

## Четыре проекта учебной практики

| Проект | Материалы |
| --- | --- |
| [Cplusplus](https://github.com/500EFKA500/Cplusplus) | [Игра](Task3/Task3.cpp), [исходная версия](practice/baseline/Task3.cpp), [тест генератора](practice/test.cpp) |
| [AndroidApp](https://github.com/500EFKA500/AndroidApp) | [Калькулятор, семь тестов и веб-версия](https://github.com/500EFKA500/AndroidApp/tree/main/practice) |
| [FocusBoard](https://github.com/500EFKA500/FocusBoard) | [Открыть доску задач](https://500efka500.github.io/FocusBoard/) · [Снимок](practice/images/FocusBoard.png) |
| [WeatherScope](https://github.com/500EFKA500/WeatherScope) | [Открыть прогноз погоды](https://500efka500.github.io/WeatherScope/) · [Снимок](practice/images/WeatherScope.png) |

## 1. Генерация лабиринта

Откройте Cplusplus.sln в Visual Studio и выберите Task3 запускаемым проектом. Альтернативный способ сборки приведён ниже.

Игрок P начинает в клетке (1, 1). Найдите выход E в клетке (13, 13). На поле есть два сундука C и два противника M. Для шага введите W, A, S или D и нажмите Enter. Команда 0 завершает игру.

![Лабиринт в Windows](practice/images/game.png)

Генератор идёт в глубину, выбирая случайного непосещённого соседа на расстоянии двух клеток. Он открывает стену между клетками и запоминает новую позицию. В тупике генератор возвращается к предыдущей позиции.

[Блок-схема](practice/images/1.png) · [Фрагмент генератора](practice/images/2.png)

## 2. Сборка и проверка

Запустите из корня репозитория в **x64 Native Tools Command Prompt for VS** с установленными MSVC и Windows SDK.

~~~bat
practice\check.cmd
chcp 65001
practice\build\game.exe
~~~

Сценарий собирает игру и два варианта теста. Флаг BASELINE выбирает копию исходного файла до оптимизации. Для каждой версии используются значения srand от 1 до 1 000 включительно. Сравнивайте версии в одной среде, поскольку последовательность rand зависит от реализации.

| Что проверяем | Результат в MSVC |
| --- | --- |
| Границы, свободный старт и один выход в заданной точке | 1 000 из 1 000 |
| Два сундука и два противника | 1 000 из 1 000 |
| Путь от старта к выходу при независимом обходе в ширину | 1 000 из 1 000 |
| Команды x, w, 0 со старта | Неверная команда, стена, завершение. Счётчик остаётся нулевым |

[Пример вывода](practice/sample.txt) · [Фрагмент обхода](practice/images/4.png) · [Полный тест](practice/test.cpp)

## 3. Оптимизация

В стек попадают только нечётные координаты от 1 до 13. Каждая пара посещается один раз, поэтому достаточно 7 × 7 позиций вместо 15 × 15. При четырёхбайтовом int два массива занимают **392 байта вместо 1 800**. Экономия составляет 1 408 байт (78,2 % объёма этих массивов).

Сравнение fc /b файлов before.bin и after.bin по 225 000 байт не выявило различий. Файлы и журнал session.txt создаются в practice/build.

[Изменения кода](practice/images/5.png) · [Сравнение памяти](practice/images/6.png)

## 4. Мобильное приложение

[Вычислительный модуль](https://github.com/500EFKA500/AndroidApp/blob/main/expo-calculator/calculator.mjs) проверен в Node.js. Для снимков использована браузерная сборка React Native Web. [Фрагмент функции evaluate](practice/images/7.png) · [Два состояния калькулятора](practice/images/8.png) · [Проект на Kotlin](https://github.com/500EFKA500/AndroidApp/tree/main/android-studio-app).
