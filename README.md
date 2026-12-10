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

