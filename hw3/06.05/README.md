# 06.05. Выбор динамической библиотеки во время выполнения

Решение задачи `06.05` на основе примера `06.17`: пользователь вводит имя
динамической библиотеки, программа загружает её через Boost.DLL и вызывает
из неё функцию `test` без пересборки исполняемого файла.

## Состав

```text
06.05/
├── CMakeLists.txt
└── source/
    ├── library_v1.cpp
    ├── library_v2.cpp
    └── main.cpp
```

### `library_v1.cpp`

Экспортирует функцию с C-именем `test`, которая выводит сообщение первой
версии библиотеки. Используются `extern "C"` и
`[[gnu::visibility("default")]]`, чтобы символ можно было найти через
`boost::dll::import_symbol` по имени `"test"`.

### `library_v2.cpp`

То же самое для второй версии библиотеки. Сигнатура `void test()` совпадает
с первой версией, но реализация другая.

### `main.cpp`

- предлагает ввести имя библиотеки через `std::cin`;
- поддерживает несколько вводов подряд, пока не введено `exit`;
- загружает выбранную библиотеку через `boost::dll::import_symbol<void()>`;
- вызывает `test()`;
- перехватывает ошибки загрузки библиотеки и отсутствия символа.

Если введено имя без пути, программа сначала ищет библиотеку рядом с
исполняемым файлом, а затем в текущем каталоге.

## Сборка

```bash
cmake -S . -B build
cmake --build build
```

В каталоге `build` появятся:

```text
build/libversion_v1.so
build/libversion_v2.so
build/06.05
```

`06.05` не линкуется с `library_v1` и `library_v2`: обе библиотеки
загружаются только во время выполнения.

## Запуск

Из каталога `06.05`:

```bash
./build/06.05
```

Или из каталога `build`:

```bash
./06.05
```

Пример работы:

```text
Available libraries: libversion_v1.so, libversion_v2.so
Enter shared library file name or 'exit':
libversion_v1.so
library version 1: test
Enter shared library file name or 'exit':
libversion_v2.so
library version 2: test
Enter shared library file name or 'exit':
exit
```

Обе версии можно выбрать за один запуск программы — пересборка не требуется.

## CMake

- `version_v1` и `version_v2` собираются как отдельные `SHARED`-библиотеки.
- `06.05` — исполняемый файл с Boost.DLL.
- Boost.DLL в этой среде использует `boost::filesystem`, поэтому подключены
  компонент `filesystem` и `${CMAKE_DL_LIBS}`.
- Библиотеки и исполняемый файл выводятся в корень `build`.
