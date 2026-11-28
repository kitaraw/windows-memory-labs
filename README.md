# Windows Memory Management Labs

Небольшой набор консольных программ на C++17 для практического изучения управления памятью в Windows через Win32 API.

Проект показывает два уровня работы с памятью:

- heap-аллокатор Windows — process heap и отдельный private heap;
- виртуальную память процесса — резервирование, commit и защиту страниц.

Код собирается через CMake, использует стандарт C++17 и не требует сторонних библиотек.

## Содержание

| Программа | Назначение | Основные API |
| --- | --- | --- |
| `heap-basics` | Выделяет блоки в process heap и private heap и выводит сведения о них | `GetProcessHeap`, `HeapCreate`, `HeapAlloc`, `HeapSize`, `HeapFree`, `HeapDestroy` |
| `heap-comparison` | Заполняет блоки целыми числами и показывает работу с разными heap | `HeapAlloc`, `HeapSize`, `HeapFree`, `HeapDestroy` |
| `virtual-memory` | Интерактивно управляет виртуальным регионом памяти и защитой страниц | `VirtualAlloc`, `VirtualProtect`, `VirtualFree` |

Общие вспомогательные классы находятся в [`include/win_memory_lab/heap.hpp`](include/win_memory_lab/heap.hpp):

- `process_heap` — доступ к heap текущего процесса;
- `private_heap` — RAII-обёртка над отдельным heap;
- `heap_block` — RAII-владение блоком, выделенным через `HeapAlloc`;
- `windows_error` — исключение с текстом и кодом Win32-ошибки.

## Структура проекта

```text
include/win_memory_lab/heap.hpp  Общие RAII-обёртки и обработка ошибок
src/heap_basics.cpp              Базовый пример выделения памяти в heap
src/heap_comparison.cpp          Работа с блоками данных в двух heap
src/virtual_memory.cpp           VirtualAlloc и изменение защиты страниц
CMakeLists.txt                   Конфигурация сборки
.github/workflows/build.yml      Сборка в GitHub Actions на Windows
```

## Требования

- Windows 10 или новее;
- Visual Studio 2019/2022 с workload **Desktop development with C++**;
- CMake 3.20 или новее;
- поддержка стандарта C++17.

Для запуска на Windows нужны только системный Win32 API и стандартная библиотека C++.

## Сборка

Откройте **Developer PowerShell for VS** и выполните:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --parallel
```

Для Visual Studio 2019 используйте генератор:

```powershell
cmake -S . -B build -G "Visual Studio 16 2019" -A x64
cmake --build build --config Release --parallel
```

Для компилятора MSVC включены предупреждения `/W4` и строгий режим `/permissive-`.

## Запуск

```powershell
.\build\Release\heap-basics.exe
.\build\Release\heap-comparison.exe
.\build\Release\virtual-memory.exe
```

`virtual-memory` предоставляет меню:

1. выделить и заполнить регион размером 8 KiB;
2. установить защиту `PAGE_NOACCESS`;
3. восстановить `PAGE_READWRITE`;
4. вывести несколько значений из региона;
5. освободить память через `VirtualFree(..., 0, MEM_RELEASE)`.

Программа не обращается к региону с `PAGE_NOACCESS`, поэтому демонстрация смены защиты не приводит к намеренному падению процесса.

## Ключевые технические моменты

- размер блока и количество элементов рассчитываются в байтах и через `sizeof(int)`;
- все критичные вызовы Win32 проверяются, ошибки преобразуются в исключения с кодом системы;
- владение heap-блоками и private heap оформлено через RAII;
- для `MEM_RELEASE` используется нулевой размер, как требует Win32 API;
- код не зависит от локальной кодировки консоли и не содержит артефактов IDE или сборки.

## Автоматическая проверка

GitHub Actions собирает проект на Windows с помощью Visual Studio и проверяет, что все три исполняемых файла компилируются из чистого checkout.

---

## English

A small set of C++17 console programs for studying Windows memory management through the Win32 API.

The project demonstrates two layers of memory management:

- the Windows heap allocator — the process heap and a separate private heap;
- process virtual memory — reservation, commit, and page protection.

The project is built with CMake, uses C++17, and has no third-party dependencies.

## Contents

| Program | Purpose | Main APIs |
| --- | --- | --- |
| `heap-basics` | Allocates blocks from the process heap and a private heap and prints their details | `GetProcessHeap`, `HeapCreate`, `HeapAlloc`, `HeapSize`, `HeapFree`, `HeapDestroy` |
| `heap-comparison` | Fills integer buffers and demonstrates two different heaps | `HeapAlloc`, `HeapSize`, `HeapFree`, `HeapDestroy` |
| `virtual-memory` | Interactively controls a virtual-memory region and its page protection | `VirtualAlloc`, `VirtualProtect`, `VirtualFree` |

Shared helpers are defined in [`include/win_memory_lab/heap.hpp`](include/win_memory_lab/heap.hpp):

- `process_heap` — access to the current process heap;
- `private_heap` — an RAII wrapper for a separate heap;
- `heap_block` — RAII ownership of a `HeapAlloc` block;
- `windows_error` — an exception containing the Win32 error message and code.

## Project layout

```text
include/win_memory_lab/heap.hpp  Shared RAII wrappers and error handling
src/heap_basics.cpp              Basic heap allocation example
src/heap_comparison.cpp          Data blocks allocated from two heaps
src/virtual_memory.cpp           VirtualAlloc and page protection demo
CMakeLists.txt                   Build configuration
.github/workflows/build.yml      Windows GitHub Actions build
```

## Requirements

- Windows 10 or newer;
- Visual Studio 2019/2022 with **Desktop development with C++**;
- CMake 3.20 or newer;
- C++17 support.

Only the standard C++ library and the system Win32 API are required at runtime.

## Build

Open **Developer PowerShell for VS** and run:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --parallel
```

For Visual Studio 2019, use `"Visual Studio 16 2019"` instead.

MSVC builds enable `/W4` warnings and `/permissive-`.

## Run

```powershell
.\build\Release\heap-basics.exe
.\build\Release\heap-comparison.exe
.\build\Release\virtual-memory.exe
```

The `virtual-memory` program provides a menu to allocate and initialize an 8 KiB region, switch it to `PAGE_NOACCESS`, restore `PAGE_READWRITE`, inspect sample values, and release it with `VirtualFree(..., 0, MEM_RELEASE)`.

The program never reads from a `PAGE_NOACCESS` region, so the protection demo does not intentionally crash the process.

## Technical notes

- block sizes and element counts are calculated in bytes and with `sizeof(int)`;
- critical Win32 calls are checked and converted into exceptions containing the system error code;
- heap blocks and private heaps use RAII ownership;
- `MEM_RELEASE` is called with a zero size, as required by the Win32 API;
- the source does not depend on a local console encoding and contains no IDE or build artifacts.

## Continuous integration

GitHub Actions builds the project on Windows with Visual Studio and verifies that all three executables compile from a clean checkout.
