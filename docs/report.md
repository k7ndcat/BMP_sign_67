# Лабораторная работа

Инструментальные средства разработки ПО

Лабораторная работа 6

Водяной знак на BMP

Храпов Пётр Дмитриевич

Сухарев Антон Евгеньевич

Шушпанова Мария Александровна

М3105

Университет ИТМО

2026

---

# Водяной знак на BMP

Отчёт по командной лабораторной работе. Проверка: 11.12.2026.

## Задача

Консольное приложение на C++17 читает несжатый 24-битный BMP, накладывает
полупрозрачный знак «67» и сохраняет новый BMP. Каждый канал: `(base + mark) / 2`.
Целевая площадь знака — 10% площади основы с округлением; пропорции сохраняются.
Положение: четыре угла.

## Участники

- Шушпанова Мария: ImageBMP, чтение/запись, BMP-тесты.
- Сухарев Антон: смешивание, масштабирование, углы, тесты знака.
- Храпов Пётр: Arguments, пути, main, CMake и интеграционные тесты.

## Команды

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/bmp_sign tests/images/gradient_321x181.bmp result/example.bmp top-left
```

Запуск из корня проекта. Выход должен быть новым. Знак — `watermark.bmp`.

## Результаты

20/20 тестов CTest и 12 отдельных CLI-запусков успешно выполнены.
Полные BMP и журналы находятся в игнорируемой `result/`.

![](report-assets/console.jpg)

## Чёрный фон:

![](report-assets/black_97x63_top-left.png)

![](report-assets/black_97x63_top-right.png)

![](report-assets/black_97x63_bottom-left.png)

![](report-assets/black_97x63_bottom-right.png)

## Белый фон:

![](report-assets/white_121x81_top-left.png)

![](report-assets/white_121x81_top-right.png)

![](report-assets/white_121x81_bottom-left.png)

![](report-assets/white_121x81_bottom-right.png)

## Градиент:

![](report-assets/gradient_321x181_top-left.png)

![](report-assets/gradient_321x181_top-right.png)

![](report-assets/gradient_321x181_bottom-left.png)

![](report-assets/gradient_321x181_bottom-right.png)

PDF пересобирается: `python3 docs/build_report.py` (установленные ReportLab и
шрифты Arial/Courier New macOS). Иллюстрации лежат рядом в `report-assets/`.
