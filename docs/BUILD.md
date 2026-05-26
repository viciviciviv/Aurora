# Сборка и запуск (Windows, macOS, Linux)

Документ описывает требования, порядок сборки и запуск графического приложения **hotel_booking** — системы бронирования номеров отеля Aurora.

---

## 1. Общие требования

| Компонент | Версия / примечание |
|-----------|---------------------|
| CMake | ≥ 3.20 |
| Компилятор C++ | C++17: MSVC (Windows), Clang (macOS), GCC или Clang (Linux) |
| Git | Нужен для загрузки зависимостей через CMake `FetchContent` |
| Сеть | Требуется при первой конфигурации CMake (зависимости и шрифты) |

Зависимости проекта подтягиваются автоматически при конфигурации:

- [nlohmann/json](https://github.com/nlohmann/json) 3.11.x  
- [GLFW](https://github.com/glfw/glfw) 3.4  
- [Dear ImGui](https://github.com/ocornut/imgui) 1.90.x  

Шрифты для интерфейса (кириллица и иконки) загружаются в `assets/fonts/` при отсутствии локальных копий:

- `NotoSans-Regular.ttf`  
- `fa-solid-900.ttf` (Font Awesome 6 Solid)

---

## 2. Структура артефактов сборки

После успешной сборки исполняемый файл располагается в каталоге `build/`:

| ОС | Путь к исполняемому файлу |
|----|---------------------------|
| Windows | `build\Debug\hotel_booking.exe` или `build\Release\hotel_booking.exe` |
| macOS / Linux | `build/hotel_booking` |

Имя цели CMake: **hotel_booking**.

---

## 3. Общая последовательность сборки

Выполняется из **корневого каталога репозитория** (где расположен `CMakeLists.txt`).

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Для отладочной сборки вместо `Release` указывается `Debug`.

**Запуск** (также из корня репозитория — требуется доступ к `data/` и `assets/fonts/`):

```bash
# macOS / Linux
./build/hotel_booking

# Windows (cmd)
build\Release\hotel_booking.exe
```

---

## 4. macOS

### 4.1. Необходимое ПО

- **Xcode Command Line Tools** (компилятор Clang и SDK):

  ```bash
  xcode-select --install
  ```

- **CMake** (при отсутствии в системе):

  ```bash
  brew install cmake
  ```

### 4.2. Сборка

```bash
cd <путь-к-проекту>/hotel-booking-cpp
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j "$(sysctl -n hw.ncpu)"
```

### 4.3. Запуск

```bash
./build/hotel_booking
```

### 4.4. Примечания

- Линковка выполняется с фреймворками Cocoa, IOKit, CoreVideo и OpenGL (настраивается в `CMakeLists.txt`).  
- При первом `cmake` загрузка зависимостей может занять несколько минут.

---

## 5. Linux

### 5.1. Необходимое ПО

Компилятор и инструменты сборки:

```bash
# Debian / Ubuntu
sudo apt update
sudo apt install -y build-essential cmake git \
    libgl1-mesa-dev libx11-dev libxrandr-dev libxi-dev \
    libxcursor-dev libxinerama-dev libxkbcommon-dev pkg-config

# Fedora
sudo dnf install -y gcc-c++ cmake git mesa-libGL-devel libX11-devel \
    libXrandr-devel libXi-devel libXcursor-devel libXinerama-devel libxkbcommon-devel
```

### 5.2. Сборка

```bash
cd <путь-к-проекту>/hotel-booking-cpp
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j "$(nproc)"
```

### 5.3. Запуск

```bash
./build/hotel_booking
```

Для графического режима требуется рабочее окружение X11 или Wayland с поддержкой OpenGL.

### 5.4. Примечания

- На дистрибутивах с GCC 8 и ниже для `std::filesystem` может потребоваться отдельная линковка `stdc++fs`; для GCC 9+ и Clang данная настройка обычно не требуется.  
- При отсутствии шрифтов в `assets/fonts/` используются системные пути (`DejaVu Sans`, `Liberation Sans`, `Noto Sans`).

---

## 6. Windows

### 6.1. Необходимое ПО

- **Visual Studio 2019 или новее** с компонентом «Разработка классических приложений на C++» (MSVC, Windows SDK), **или**  
- **Build Tools for Visual Studio** + CMake.  
- **Git for Windows** — для `FetchContent`.  
- **CMake** ≥ 3.20 (установщик с [cmake.org](https://cmake.org/download/) или `winget install Kitware.CMake`).

### 6.2. Сборка (Developer Command Prompt / PowerShell)

```powershell
cd <путь-к-проекту>\hotel-booking-cpp
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

При использовании генератора Visual Studio без явного `--config` конфигурация может по умолчанию быть `Debug`.

### 6.3. Запуск

```powershell
.\build\Release\hotel_booking.exe
```

Либо:

```powershell
.\build\Debug\hotel_booking.exe
```

в зависимости от выбранной конфигурации.

### 6.4. Примечания

- Линковка с `opengl32` выполняется автоматически.  
- Рекомендуется запуск `.exe` из корня репозитория, чтобы корректно разрешались относительные пути `data\` и `assets\fonts\`.

---

## 7. Данные приложения

| Каталог / файл | Назначение |
|----------------|------------|
| `data/rooms.json` | Каталог номеров |
| `data/bookings.json` | Бронирования |
| `data/invoice_*.txt` | Сгенерированные счета (создаются при работе) |

При первом запуске при отсутствии JSON-файлов создаётся набор демонстрационных номеров.

---

## 8. Типичные проблемы

| Симптом | Возможная причина | Рекомендуемое действие |
|---------|-------------------|------------------------|
| Ошибка `FetchContent` / `git clone` | Нет сети или Git | Проверить подключение и наличие `git` в `PATH` |
| Пустое окно или сбой GLFW (Linux) | Не установлены dev-пакеты X11/OpenGL | Установить пакеты из п. 5.1 |
| Вместо русских букв — `?` | Не найден шрифт с кириллицей | Убедиться, что `assets/fonts/NotoSans-Regular.ttf` существует; повторить `cmake -B build` |
| Вместо иконок — `?` | Не найден Font Awesome | Убедиться, что `assets/fonts/fa-solid-900.ttf` существует |
| Не сохраняются брони | Запуск не из корня проекта | Запускать исполняемый файл из каталога с папкой `data/` |
| `cmake: command not found` | CMake не установлен | Установить CMake ≥ 3.20 для данной ОС |

---

## 9. Очистка сборки

Для полной пересборки каталог `build/` удаляется, после чего конфигурация выполняется заново:

```bash
rm -rf build          # macOS / Linux
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

```powershell
Remove-Item -Recurse -Force build
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

---

## 10. Краткая справка по целям CMake

| Цель | Описание |
|------|----------|
| `hotel_core` | Библиотека бизнес-логики и хранения данных |
| `hotel_booking` | GUI-приложение (GLFW + OpenGL 3 + ImGui) |

Документация актуальна для проекта с единственным пользовательским интерфейсом — `hotel_booking` (консольная версия в сборку не входит).
