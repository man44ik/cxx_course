# 06.02. Модульная реализация класса `Rational`

Решение задачи `06.02`: предыдущее решение `06.01` переведено с пары
`Rational.h` + `Rational.cpp` на модуль `rational`.

## Состав

```text
06.02/
├── Rational.cppm
├── Rational_details.cppm
├── Rational.cpp
├── main.cpp
└── README.md
```

### `Rational.cppm` — основной интерфейсный юнит

```cpp
export module rational;

import std;
export import :details;

export namespace math
{
    class Rational { /* ... */ };
}
```

- `export module rational;` объявляет основной интерфейсный юнит модуля.
- Класс `Rational` и все объявленные рядом компоненты находятся в
  собственном пространстве имён `math`.
- Используется экспорт пространства имён: `export namespace math`.
- `import std;` заменяет заголовочные файлы стандартной библиотеки.
- `export import :details;` реэкспортирует интерфейсный раздел `:details`.

### `Rational_details.cppm` — интерфейсный раздел модуля

```cpp
export module rational:details;

import std;

export namespace math
{
    class Rational;

    std::istream & operator>>(std::istream &, Rational       &);
    std::ostream & operator<<(std::ostream &, Rational const &);
}
```

Это **раздел** (module partition), а не подмодуль. Имя модуля остаётся
`rational`; двоеточие отделяет имя раздела. Раздел доступен только внутри
модуля `rational`, снаружи его можно использовать лишь через реэкспорт из
основного интерфейсного юнита. Подмодули с точкой в имени, например
`rational.details`, в решении не используются.

В разделе сгруппированы объявления потоковых операторов. Основной
интерфейсный юнит реэкспортирует раздел, а класс `Rational` объявляет те же
операторы дружественными — поэтому они имеют доступ к приватным полям.

### `Rational.cpp` — юнит реализации

```cpp
module rational;

import std;
import :details;

namespace math
{
    Rational & Rational::operator+=(Rational const & other) { /* ... */ }

    void Rational::reduce() { /* ... */ }

    std::istream & operator>>(std::istream &, Rational &);
    std::ostream & operator<<(std::ostream &, Rational const &);
}
```

- `module rational;` без `export` — это юнит реализации модуля.
- Здесь находятся реализации `operator+=`, `Rational::reduce` и потоковых
  операторов. Тела функций повторяют `06.01`; отличия только в модульной
  обвязке и пространстве имён `math`.
- Небольшие функции-члены (`operator-=`, `operator*=`, `operator/=`,
  префиксные и постфиксные `++`/`--`, арифметические дружественные
  операторы и `operator<=>`) определены прямо в классе в интерфейсном юните,
  как и в `06.01`.

### `main.cpp`

```cpp
import rational;
import std;
```

- Файл не содержит ни одного `#include`.
- Тесты проверяют арифметику, инкременты и декременты, сравнения,
  трёхстороннее сравнение, сокращение дробей, отрицательный знаменатель и
  потоковый ввод/вывод.
- Вместо макроса `assert` используется функция `test`, потому что макросы
  не импортируются модулем `std`.
- Как и в `06.01`, программа не выводит результаты тестов; при ошибке
  печатается имя неудавшейся проверки.

## Сборка

Требуется GCC 16 или новее с поддержкой модулей. Сборка выполняется одной
командой:

```bash
g++ -std=c++23 -fmodules --compile-std-module \
    -Wall -Wextra -Wpedantic -Werror \
    Rational_details.cppm Rational.cppm Rational.cpp main.cpp -o app
```

Запуск:

```bash
./app
```

Порядок файлов важен: сначала раздел `:details`, затем основной интерфейсный
юнит, затем юнит реализации и `main.cpp`. GCC собирает модули в порядке
перечисления и складывает их интерфейсы в `gcm.cache`.

Удаление сгенерированных файлов:

```bash
rm -rf app gcm.cache
```

`g++ 16` использует флаг `-fmodules` (экспериментальная поддержка модулей),
а `--compile-std-module` собирает модуль `std` и модуль заголовка
`<bits/stdc++.h>`. Для примеров из старого репозитория встречается
`-fmodules-ts`; в этом решении используется актуальный флаг `-fmodules`.
