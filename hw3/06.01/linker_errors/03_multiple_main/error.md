# multiple definition of `main'

## Команда

```bash
g++ -std=c++23 main1.cpp main2.cpp -o app
```

## Ошибка

```text
/usr/bin/ld: ... multiple definition of `main'
/usr/bin/ld: ... first defined here
collect2: error: ld returned 1 exit status
```

## Причина

В проекте две функции `main`: в `main1.cpp` и `main2.cpp`. В исполняемой
программе может быть только одна точка входа.

## Исправление

Оставить один `main` и не передавать второй файл в компоновку. Если второй
файл нужен, переименовать его `main` или вынести полезный код в отдельную
функцию.
