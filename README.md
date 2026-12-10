# BMP_sign_67

Программа на C++17 добавляет полупрозрачный водяной знак **X7** на 24-битное
BMP-изображение без сжатия и сохраняет результат в новый BMP.

Знак занимает около **10% площади фотографии** с сохранением пропорций и
располагается в одном из четырёх углов: слева сверху, справа сверху,
слева снизу или справа снизу. Положение передаётся через `enum class Position`.

Варианты реализации: изменение пикселей фотографии по маске 67 либо
наложение отдельно сформированного шаблона 67. Полупрозрачность достигается
смешиванием цветов.

## Участники и вклад

| Участник | Часть проекта | Работа |
|---|---|---|
| <a href="https://github.com/Kalaymaga"><img src="https://avatars.githubusercontent.com/u/324606076?v=4&s=64" width="48" height="48" alt="Kalaymaga"></a><br>[Шушпанова Мария (@Kalaymaga)](https://github.com/Kalaymaga) | Класс ImageBMP, чтение и запись BMP, хранение пикселей и интерфейс изображения. | [PR #3](https://github.com/k7ndcat/BMP_sign_67/pull/3) — на ревью |
| <a href="https://github.com/suhAnton1934"><img src="https://avatars.githubusercontent.com/u/324606381?v=4&s=64" width="48" height="48" alt="suhAnton1934"></a><br>[Сухарев Антон (@suhAnton1934)](https://github.com/suhAnton1934) | Логика водяного знака, размер 10% площади и размещение в четырёх углах. | [Задача #1](https://github.com/k7ndcat/BMP_sign_67/issues/1) |
| <a href="https://github.com/k7ndcat"><img src="https://avatars.githubusercontent.com/u/186107003?v=4&s=64" width="48" height="48" alt="k7ndcat"></a><br>[Храпов Пётр (@k7ndcat)](https://github.com/k7ndcat) | Парсинг аргументов, сборка, итоговая проверка путей и C++-тесты. | [PR #4](https://github.com/k7ndcat/BMP_sign_67/pull/4) — на ревью |

Интерфейс изображения и маски согласовывается совместно.
Сдача каждой части — push в ветку `main`.

## Парсинг аргументов

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/bmp_sign tests/images/gradient_321x181.bmp build/result.bmp top-left
```

Формат: `bmp_sign INPUT.bmp OUTPUT.bmp [POSITION]`.
Положение: `top-left`, `top-right`, `bottom-left`, `bottom-right`;
без последнего аргумента — `bottom-right`. Справка: `bmp_sign --help`.

`include/position.h` содержит общий `enum class Position` для передачи положения
в обработчик знака. `Arguments` хранит два пути и выбранное положение.
`parseArguments` разбирает команду, `validatePaths` проверяет пути.

Проверяются расширение `.bmp` без учёта регистра, существование и доступность
входа, существование выходной папки, совпадение входа и выхода, включая ссылки.
Выход должен быть новым: существующие файлы и ссылки отклоняются.
Проверка путей не создаёт выход и не изменяет вход. Проверка содержимого BMP
и фактических ошибок записи будет выполняться классом `ImageBMP`.

Сейчас приложение проверяет аргументы и пути, печатает выбранные значения
и завершается; обработка BMP ещё не подключена, результат не создаётся.
Коды завершения: `0` — успешная проверка/справка, `2` — ошибка аргументов,
`1` — ошибка пути.

## C++-тесты и изображения

```sh
ctest --test-dir build --output-on-failure
```

Работают проверки парсинга, путей и BMP-примеров. Подготовлены 12 заготовок
наложения: три изображения × четыре угла. Они помечены `Skipped` до подключения
`ImageBMP` и функции знака. [Описание тестов](tests/README.md).

| Изображение | Размер |
|---|---|
| [Градиент](tests/images/gradient_321x181.bmp) | 321×181 |
| [Чёрный фон](tests/images/black_64x64.bmp) | 64×64 |
| [Белый фон](tests/images/white_121x81.bmp) | 121×81 |

Все изображения — несжатые BMP v3 24 bpp. Они воспроизводимо генерируются на C++:

```sh
./build/generate_test_images tests/images
```
