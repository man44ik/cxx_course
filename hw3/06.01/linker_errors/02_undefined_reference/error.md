# undefined reference

## Команда

```bash
g++ -std=c++23 main.cpp -o app
```

## Ошибка

```text
/usr/bin/ld: ... undefined reference to `f()'
collect2: error: ld returned 1 exit status
```

## Причина

`f()` объявлена в `header.h` и определена в `f.cpp`, но `f.cpp` не передан
компоновщику. В объектном файле `main.o` есть только требование на символ `f`,
а определения нет.

## Исправление

Добавить `f.cpp` в сборку:

```bash
g++ -std=c++23 main.cpp f.cpp -o app
```
