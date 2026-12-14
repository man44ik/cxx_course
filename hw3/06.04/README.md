# 06.04. Автоматизированная сборка примеров Education

## Условие

- выполнить автоматизированную сборку примеров из репозитория Education;
- установить Boost (в условии указана версия 1.95), CMake 3.28+ и
  дополнительные библиотеки из `find_package` в `projects/examples/CMakeLists.txt`;
- собирать только примеры, использующие стандартную библиотеку, Boost, TBB,
  Google.Test или Google.Benchmark;
- закомментировать инструкции сборки остальных примеров в
  `projects/examples/CMakeLists.txt`;
- выполнить `education.sh`;
- приложить скриншоты терминалов с содержимым `libraries` и трёх каталогов
  `output`.

## Окружение

Сборка выполнена в Docker-контейнере `linux_amd_cxx_setup:latest`
(`Dockerfile` проекта):

- `g++ 16.0.1` (Ubuntu 16-20260315-1ubuntu1~24~ppa1);
- `CMake 3.28.3`;
- Boost 1.90.0 (static, компоненты `cobalt`, `filesystem`, `locale`, `log`,
  `program_options`, `python312`, `timer`, `unit_test_framework`);
- glog, Google.Test 1.14.0, Google.Benchmark;
- Python 3.12.3;
- ICU 74.2;
- nlohmann_json 3.12.0;
- PDFHummus (PDF-Writer);
- zipper;
- libpqxx и PostgreSQL 16;
- TBB 2021.11;
- OpenSSL 3.0.13.

Все команды `find_package` из `projects/examples/CMakeLists.txt` находят
установленные библиотеки.

> Примечание про Boost 1.95. В условии задачи указана версия Boost 1.95, однако
> на 2026-12-14 такой версии нет ни на SourceForge, ни в архивах Boost
> (`archives.boost.io`), ни в тегах GitHub: последняя доступная версия — 1.93.0.
> Второй закомментированный блок `education.sh` и `Dockerfile` устанавливают
> Boost 1.90.0, и `CMakeLists.txt` требует `find_package(Boost 1.90 ...)`.
> Поэтому использован уже настроенный контейнер с Boost 1.90.0.

## Изменения в `CMakeLists.txt`

В `projects/examples/CMakeLists.txt` закомментированы инструкции сборки
примеров, которым нужны библиотеки помимо стандартной, Boost, TBB,
Google.Test и Google.Benchmark:

| Пример | Дополнительная зависимость |
| --- | --- |
| `07.20` | glog |
| `08.18` | Boost.Python / Python |
| `10.42` | Boost.Python / Python |
| `12.04` | ICU (и Boost.Locale) |
| `13.20` | nlohmann_json |
| `13.21` | PDFHummus |
| `13.22` | zipper |
| `13.23` | libpqxx |
| `15.18` | OpenSSL |
| `15.19` | OpenSSL |

Для `12.04`, `13.20` и остальных перечисленных примеров закомментированы
`add_executable` и связанные с ними `target_*` инструкции; `13.20`
дополнительно закомментирован в списке `debug`.

Команды `find_package` и `include_directories` для остальных библиотек
оставлены: они проверяют наличие глобально установленных зависимостей, как
требует условие.

## Сборка

Перед запуском удалены сгенерированные каталоги `libraries`,
`projects/library_v1/output`, `projects/library_v2/output` и
`projects/examples/output`. Затем в контейнере из каталога `/work`
выполнено:

```bash
bash education.sh
```

Скрипт завершился с кодом `0`; полный журнал сборки находится в
`education.log`.

Результаты:

- `libraries`: `libstatic.a`, `libshared.so`;
- `projects/library_v1/output`: `libstatic.a` и файлы CMake;
- `projects/library_v2/output`: `libshared.so` и файлы CMake;
- `projects/examples/output`: собраны все 417 целей из `CMakeLists.txt`
  (включая примеры на Boost, TBB, Google.Test и Google.Benchmark), плюс
  вспомогательные артефакты, создаваемые `education.sh` (`06.08`, `06.16`,
  `07.18.01`, `07.18.02`, ассемблер, модульные объектные файлы и т. п.).

## Скриншоты

- `screenshots/01_libraries.png` — содержимое `libraries`;
- `screenshots/02_library_v1_output.png` — содержимое
  `projects/library_v1/output`;
- `screenshots/03_library_v2_output.png` — содержимое
  `projects/library_v2/output`;
- `screenshots/04_examples_output.png` — содержимое
  `projects/examples/output`.

Скриншоты получены из терминала контейнера с рабочим каталогом `/work`
командой `ls -la`; для `projects/examples/output` изображение длинное, так
как содержит весь список файлов каталога.
