# CHZDR-BRIDGE

**CHZDR-BRIDGE** — программный сетевой шлюз для Banana Pi BPI-R3 под управлением OpenWrt 24.10.2.

## Название и расшифровка

**CHZDR** — сокращение от **Connected Hub for Zero-trust Device Routing**.

По-русски: **связующий узел для защищённой маршрутизации устройств**.

| Буква | Слово | Смысл |
|---|---|---|
| C | Connected | Подключённый |
| H | Hub | Узел, шлюз |
| Z | Zero-trust | Архитектура нулевого доверия |
| D | Device | Устройство |
| R | Routing | Маршрутизация |

**CHZDR-BRIDGE** — программный сетевой шлюз, реализующий эту концепцию. Zero-trust обозначает архитектурный принцип проекта: устройства и соединения должны проходить проверку подлинности и получать только необходимый доступ. Наличие этой расшифровки не означает, что все механизмы Zero Trust уже реализованы в текущей версии.

## Назначение и серверная интеграция

CHZDR-BRIDGE предназначен для работы с серверной платформой **COR-Link**. В качестве основы совместимого поведения используется существующий ESP32-мост [COR-Bridge / ETHERNET-RS485_Bridge](https://github.com/COR-int-CTO/COR-Bridge/tree/main/ETHERNET-RS485_Bridge): его принципы регистрации и авторизации, настройки, heartbeat и диагностики.

На первом этапе сервер COR-Link и прошивка ESP32 остаются без изменений. CHZDR-BRIDGE использует существующий legacy-сценарий авторизации COR-Link по email и password. Device ID формируется на основе подтверждённого уникального идентификатора SoC BPI-R3; node_name остаётся отдельным изменяемым именем шлюза.

> **Текущее состояние:** версия 0.2.0 — проверенный каркас службы OpenWrt. Установка, запуск, остановка и повторный запуск проверены на Banana Pi BPI-R3. WSS, регистрация COR-Link, получение настроек, WireGuard и маршрутизация пока не реализованы.

## Целевая платформа

- Плата: Banana Pi BPI-R3.
- ОС: OpenWrt 24.10.2.
- Target: `mediatek/filogic`.
- Архитектура: `aarch64_cortex-a53`.
- ABI: musl.
- Язык: C++17.
- Сборка пакета: OpenWrt SDK.
- Служба: procd, процесс работает в foreground.

## Структура репозитория

```text
.
├── CMakeLists.txt
├── README.md
├── cmake/
│   └── openwrt-bpi-r3.cmake
├── docs/
│   ├── architecture.md
│   ├── cor-link-integration.md
│   └── development.md
├── openwrt/
│   └── package/
│       └── chzdr-bridge/
│           ├── Makefile
│           └── files/
│               └── chzdr-bridge.init
└── src/
    └── main.cpp
```

## Сборка приложения для локальной проверки

Из корня репозитория:

```bash
cmake -S . -B build
cmake --build build --parallel
```

## Кросс-компиляция для BPI-R3

Путь к SDK в toolchain-файле рассчитан на установленный SDK OpenWrt 24.10.2:

```bash
cmake -S . -B build-openwrt \
  -DCMAKE_TOOLCHAIN_FILE=cmake/openwrt-bpi-r3.cmake \
  -DCMAKE_BUILD_TYPE=Release

cmake --build build-openwrt --parallel
```

Исполняемый файл будет находиться в `build-openwrt/chzdr-bridge`.

## Сборка пакета .ipk через OpenWrt SDK

Добавьте локальный каталог пакетов проекта в `feeds.conf` SDK:

```text
src-link chzdr /путь/к/Bridge-Gateway/openwrt/package
```

Затем из корня SDK:

```bash
./scripts/feeds update chzdr
./scripts/feeds install -p chzdr chzdr-bridge

unset STAGING_DIR
make package/chzdr-bridge/compile V=s \
  BRIDGE_GATEWAY_SOURCE_DIR=/путь/к/Bridge-Gateway
```

Готовый пакет ищите в:

```text
bin/packages/aarch64_cortex-a53/chzdr/
```

Для выполнения пакета на устройстве требуется установленная runtime-библиотека `libstdcpp6`. Пакет объявляет зависимость `libstdcpp`, которая преобразуется OpenWrt в соответствующую runtime-зависимость.

## Установка и управление службой

После проверки пакета и его зависимостей установите его на устройстве:

```sh
opkg install /tmp/chzdr-bridge_0.2.0-r1_aarch64_cortex-a53.ipk
```

Управление:

```sh
/etc/init.d/chzdr-bridge start
/etc/init.d/chzdr-bridge status
/etc/init.d/chzdr-bridge stop
```

Автозапуск включается отдельно и только после проверки поведения службы:

```sh
/etc/init.d/chzdr-bridge enable
```

## Документация

- [Архитектура и границы компонентов](docs/architecture.md)
- [Аудит ESP32 и план интеграции с COR-Link](docs/cor-link-integration.md)
- [Сборка, стиль кода и рабочий процесс](docs/development.md)

## Совместимость и безопасность

- Не храните ключи, пароли и токены в репозитории.
- Не изменяйте системную маршрутизацию без проверки сценария отката.
- Не запускайте второй экземпляр демона вручную, если служба уже управляется procd.
- Системное обновление OpenWrt и OTA-обновление приложения — разные процессы.
- Не переносите в Linux-клиент отключение проверки имени TLS-сервера, даже если оно присутствует в текущей ESP32-реализации.
