# undefined reference to `operator<<'

## Команда

```bash
g++ -std=c++23 main.cpp -o app
```

## Ошибка

```text
/usr/bin/ld: ... undefined reference to `operator<<(std::ostream&, Rational const&)'
collect2: error: ld returned 1 exit status
```

## Причина

В `Rational.h` есть friend-объявление:

```cpp
friend std::ostream & operator<<(std::ostream &, Rational const &);
```

Но определения этой функции нет. Friend-объявление не является определением.

## Исправление

Добавить определение в `.cpp`:

```cpp
std::ostream & operator<<(std::ostream & stream, Rational const & rational)
{
    return stream << "Rational";
}
```

и передать этот `.cpp` в сборку.
