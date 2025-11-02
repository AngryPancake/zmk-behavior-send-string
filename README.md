# zmk-send-string-module

Набор файлов для модуля ZMK: **Send String** (черновой порт PR).

## Что внутри
- `src/behavior_send_string.c` — поведение, которое отправляет строку.
- `src/character_map.c` — charmap driver для сопоставления Unicode → binding.
- `src/send_string.c`, `include/send_string.h`, `dts/send_string.dtsi` — часть логики (взяты из предоставленных файлов).
- `dts/character_map.dtsi` — пример charmap для раскладки US.
- `bindings/*` — Device Tree bindings (YAML) для интеграции в Zephyr/ZMK DT binding DB.

## Как использовать (быстрый старт)
Есть несколько способов интегрировать этот модуль в локальную сборку ZMK. Ниже — аккуратный и безопасный подход вручную:

1. Скопируйте папку `zmk-send-string-module` в удобное место на машине (например, рядом с репозиторием `zmk`).
2. Внутри репозитория `zmk`:
   - Скопируйте `src/*.c` в `app/` (или любой подпапке и затем добавьте пути в CMake). Например:
     ```cmake
     # В app/CMakeLists.txt добавьте строки:
     zephyr_include_directories(path/to/zmk-send-string-module/include)
     zephyr_library_sources(
         path/to/zmk-send-string-module/src/behavior_send_string.c
         path/to/zmk-send-string-module/src/character_map.c
         path/to/zmk-send-string-module/src/send_string.c
     )
     ```
   - Скопируйте `include/*.h` в подходящую директорию (`include/` в проекте ZMK) или используйте `zephyr_include_directories()` как выше.
   - Скопируйте файлы `bindings/*.yaml` в `dts/bindings/` репозитория ZMK (создайте директорию, если её нет). Скрипты сборки Zephyr/ZMK найдут YAML при сборке.
   - Скопируйте `dts/*.dtsi` в `dts/` вашего ZMK репозитория либо включите их в ваш `overlay` файл для devicetree, как вам удобнее.

3. Пример использования в `keymap` (devicetree):
   ```dts
   &behaviors {
       send_hello: send_hello {
           compatible = "zmk,behavior-send-string";
           text = "Hello, ZMK!";
           wait-ms = <20>;
           tap-ms = <10>;
           charmap = <&character_map_us>;
       };
   };
   ```

4. Соберите ZMK как обычно. Если потребуется, добавьте `CONFIG_*` опции в `prj.conf`.

## Замечания
- Это порт чернового PR — возможны конфликты с текущей версией ZMK/Zephyr. Если при сборке появятся ошибки типов `DT_*` / `DEVICE_DT_*` / `ZMK_*`, пришлите лог — поправлю под вашу версию ZMK.
- Я оставил минимум внешних изменений — вы сможете быстро протестировать интеграцию вручную.
