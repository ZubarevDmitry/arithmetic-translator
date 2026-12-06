# Arithmetic Translator

Транслятор арифметических выражений на C++17.

## Возможности

- Операторы `+`, `-`, `*`, `/`, `^`, унарные знаки и скобки.
- Константы `PI`, `E`, `F`, переменные и присваивание `a=5`.
- Функции `exp(x)`, `log(x)`, `pow(x,y)`, `min(...)`, `max(...)`, `sum(...)`.
- Вывод токенов, обратной польской записи и ошибок.

## Требования

Git, CMake 3.24+, GCC с поддержкой C++17 и GNU Make. Команды `gcc`, `g++` и `make` должны быть в `PATH`.

## Сборка и запуск (Windows, MinGW)

```powershell
git clone -b dmitry_zubarev_lab3 https://github.com/ZubarevDmitry/arithmetic-translator.git
cd arithmetic-translator
cmake -S . -B build -G "MinGW Makefiles" "-DCMAKE_MAKE_PROGRAM=$((Get-Command make).Source)" -DCMAKE_CXX_COMPILER=g++ -DCMAKE_C_COMPILER=gcc
cmake --build build
.\build\translator.exe
```

При первой конфигурации CMake скачивает GoogleTest. Для выхода из транслятора введите `exit`.

## Тестирование

```powershell
ctest --test-dir build --output-on-failure
```
