# Аргументы командной строки

Код: `include/arguments.h`, `src/arguments.cpp`; вызов — `src/main.cpp`.
Ответственный: Храпов Пётр.

```cpp
class Arguments {
public:
    std::filesystem::path input;
    std::filesystem::path output;
    Corner position = Corner::BottomRight;

    static Arguments parse(int argc, const char* const argv[]);
    static Corner parsePosition(std::string_view value);
    static const char* positionName(Corner position);
    void validatePaths() const;
};
```

## Разбор

`argc` — количество элементов, включая имя программы; `argv` — массив строк.
Допускаются 3 или 4 элемента: имя, вход, выход и необязательный угол.
`parse` проверяет количество аргументов и пустые значения, сохраняет пути,
вызывает `parsePosition` для угла. Без угла используется `BottomRight`.

| Строка | Значение Corner |
|---|---|
| top-left | TopLeft |
| top-right | TopRight |
| bottom-left | BottomLeft |
| bottom-right | BottomRight |

`Corner` объявлен Антоном в `watermark.h`; `Position` в `position.h` — только
псевдоним этого же типа. Отдельного перечисления и преобразований нет.
Неизвестный угол вызывает `std::invalid_argument`.
`positionName` выполняет обратное преобразование для вывода.

## Проверка путей

`validatePaths` проверяет непустые пути, расширение `.bmp` без учёта регистра,
наличие обычного входного файла и возможность его открытия, существование
выходной папки. Вход и выход не должны совпадать, в том числе через ссылки.
Существующий выход, включая висячую символическую ссылку, отклоняется.
Проверка не создаёт выход и не изменяет существующие файлы.
Это проверка путей; структуру BMP затем проверяет `ImageBMP::load`.
Проверка не гарантирует успешную последующую запись: ошибка обрабатывается при save.

## Работа main

1. `--help` выводит справку.
2. `Arguments::parse` и `arguments.validatePaths()` проверяют команду.
3. `ImageBMP::load` загружает вход и `watermark.bmp` из текущей папки.
4. Функции Антона масштабируют знак и накладывают его в выбранном углу.
5. `ImageBMP::save` сохраняет результат.

Коды завершения: 0 — успех/справка; 2 — неверные аргументы; 1 — ошибка
путей, BMP, загрузки знака или записи. Исключения перехватываются в main.

```sh
./build/bmp_sign tests/images/gradient_321x181.bmp build/example.bmp top-left
./build/bmp_sign --help
```

Автотесты разбора и путей находятся в `tests/test_arguments.cpp`.
