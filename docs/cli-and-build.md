# Сборка

Общая библиотека core объединяет src/arguments.cpp, src/bmp.cpp и src/watermark.cpp.
Заголовки находятся в include. Нужны CMake >= 3.16 и компилятор C++17.

Из корня репозитория:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Каталог build создаётся локально и исключён из Git правильным .gitignore.
Программа `bmp_sign` разбирает аргументы, проверяет пути, загружает основу
и `watermark.bmp`, масштабирует знак, накладывает его и сохраняет новый BMP.

```sh
./build/bmp_sign tests/images/gradient_321x181.bmp result/example.bmp top-left
```

Папка result создаётся при настройке CMake и исключена из Git. В проекте
один корневой CMakeLists.txt. Общая сборка и интеграция — часть Храпова Петра.
`add_library` собирает общий код, `add_executable` создаёт программы,
`target_link_libraries` подключает библиотеку, `add_test` регистрирует тест.
Два `foreach` создают 12 запусков общей проверки для трёх изображений и четырёх углов.

[Назад к проекту](../README.md).
