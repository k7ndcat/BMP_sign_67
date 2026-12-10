# Сборка

В текущем main библиотека bmp_core объединяет src/bmp.cpp и src/watermark.cpp.
Заголовки находятся в include. Нужны CMake >= 3.16 и компилятор C++17.

Из корня репозитория:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Каталог build создаётся локально и исключён из Git правильным .gitignore.
Код приложения main.cpp и парсер интегрируются отдельно из ветки
cli-arguments-and-paths. Приведённые команды проверяют существующие модули;
исполняемой программы bmp_sign в текущем main пока нет.

[Назад к проекту](../README.md).
