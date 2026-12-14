# multiple definition

## Команда

```bash
g++ -std=c++23 a.cpp b.cpp -o app
```

## Ошибка

```text
/usr/bin/ld: ... multiple definition of `test()'
/usr/bin/ld: ... first defined here
collect2: error: ld returned 1 exit status
```

## Причина

`test()` определена в `header.h` без `inline`. Заголовок включён и в `a.cpp`,
и в `b.cpp`, поэтому в двух объектных файлах появились две одинаковые
функции. `#pragma once` защищает только от повторного включения в одной
единице трансляции и здесь не помогает.

## Исправление

Оставить в `header.h` только объявление, а определение перенести в один `.cpp`:

```cpp
void test();
```

или пометить функцию `inline`.
