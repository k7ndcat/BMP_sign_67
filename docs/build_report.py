from pathlib import Path
import shutil,html,json
from reportlab.platypus import SimpleDocTemplate,Paragraph,Spacer,Preformatted,Image,PageBreak,Table,TableStyle
from reportlab.lib.styles import ParagraphStyle
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib import colors
from reportlab.lib.pagesizes import A4
d=Path(__file__).resolve().parent
p=d.parent
a=d/'report-assets'

fonts=Path('/System/Library/Fonts/Supplemental')
for n,f in [('Body','Arial.ttf'),('Bold','Arial Bold.ttf'),('Mono','Courier New.ttf')]:pdfmetrics.registerFont(TTFont(n,str(fonts/f)))
styles={'text':ParagraphStyle('text',fontName='Body',fontSize=11,leading=15,spaceAfter=9),'title':ParagraphStyle('title',fontName='Bold',fontSize=20,leading=25,spaceAfter=14),'head':ParagraphStyle('head',fontName='Bold',fontSize=13,leading=17,spaceBefore=10,spaceAfter=7),'code':ParagraphStyle('code',fontName='Mono',fontSize=9,leading=12,spaceAfter=10),'small':ParagraphStyle('small',fontName='Body',fontSize=9,leading=12,spaceAfter=8)}
W,H=A4;story=[Spacer(1,1),PageBreak()]
def txt(s,style='text'):story.append(Paragraph(html.escape(s),styles[style]))
def code(s):story.append(Preformatted(s,styles['code']))
def pic(name,width=495):
 im=Image(str(a/(name+'.jpg')));im.drawHeight=im.imageHeight*width/im.imageWidth;im.drawWidth=width;story.append(im)
def cover(c,doc):
 c.saveState()
 c.setFillColor(colors.black)
 def line(value,y,size=14,font='Body'):
  c.setFont(font,size);c.drawCentredString(W/2,y,value)
 line('Лабораторная работа',H-90,18,'Bold')
 line('Инструментальные средства разработки ПО',H-125,14)
 line('Лабораторная работа 6',H-225,16)
 line('Водяной знак на BMP',H-260,18,'Bold')
 line('Храпов Пётр Дмитриевич',H-375)
 line('Сухарев Антон Евгеньевич',H-402)
 line('Шушпанова Мария Александровна',H-429)
 line('М3105',H-480)
 line('Университет ИТМО',105)
 line('2026',75)
 c.restoreState()
def footer(c,doc):
 c.setFont('Body',9);c.setFillColor(colors.HexColor('#64748b'));c.drawRightString(W-48,27,str(doc.page))
txt('Водяной знак на BMP','title')
txt('Отчёт по командной лабораторной работе','head')
txt('1. Описание задачи','head')
txt('Разработать консольное приложение на C++17 для чтения несжатого 24-битного BMP, наложения полупрозрачного водяного знака и сохранения результата в новый BMP. Изображения обрабатываются без сторонних библиотек.')
txt('В проекте используется знак «67» из watermark.bmp. Цвет каждого канала усредняется: (исходный + знак) / 2. Знак масштабируется примерно до 10% площади основы с сохранением пропорций и размещается в одном из четырёх углов. Площадь округляется до целого числа пикселей.')
txt('2. Распределение работы','head')
for s in ['Шушпанова Мария — класс ImageBMP, чтение/запись BMP и тесты этого класса.','Сухарев Антон — смешивание, масштабирование, четыре угла и модульные тесты знака.','Храпов Пётр — класс Arguments, проверки путей, main, общая сборка CMake и интеграционные тесты на трёх изображениях.']:txt(s)
txt('3. Сборка и запуск','head')
code('cmake -S . -B build\ncmake --build build\nctest --test-dir build --output-on-failure\n\n./build/bmp_sign tests/images/gradient_321x181.bmp \\\n  result/example.bmp top-left')
txt('Команды выполняются из корня проекта; result создаётся при настройке CMake. Вход и выход передаются аргументами, угол необязателен. По умолчанию выбран bottom-right. Выходной файл должен быть новым, watermark.bmp находится в текущей папке.','small')
txt('4. Выполненная проверка','head')
txt('Локально выполнены 20 тестов CTest и 12 отдельных запусков CLI: чёрный фон 97×63, белый фон 121×81, градиент 321×181; каждое изображение — в четырёх углах. Все проверки прошли.')
txt('Полные BMP и журналы находятся в result/. Эта папка добавлена в .gitignore и не включается в репозиторий. Скриншоты отчёта сохранены отдельно в docs/report-assets/.','small')
story.append(PageBreak());txt('5. Сборка и вывод команд','title');pic('console',490)
for name,title in [('black_97x63','Чёрный фон:'),
                   ('white_121x81','Белый фон:'),
                   ('gradient_321x181','Градиент:')]:
 story.append(PageBreak())
 txt(title,'title')
 for corner in ['top-left','top-right','bottom-left','bottom-right']:
  im=Image(str(a/f'{name}_{corner}.png'))
  scale=min(450/im.imageWidth,155/im.imageHeight)
  im.drawWidth=im.imageWidth*scale
  im.drawHeight=im.imageHeight*scale
  story.append(im)
  story.append(Spacer(1,8))
doc=SimpleDocTemplate(str(d/'report_final.pdf'),pagesize=A4,leftMargin=48,rightMargin=48,topMargin=40,bottomMargin=45,title='Водяной знак на BMP — отчёт',author='Шушпанова Мария; Сухарев Антон; Храпов Пётр')
doc.build(story,onFirstPage=cover,onLaterPages=footer)
md='''# Лабораторная работа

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
'''
(d/'report.md').write_text(md)
f=p/'README.md';s=f.read_text()
if '(docs/report_final.pdf)' not in s:s+='\n- [Отчёт с результатами](docs/report_final.pdf) · [редактируемый текст](docs/report.md).\n'
f.write_text(s)
print(d/'report_final.pdf')
