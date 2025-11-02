if ((NOT CONFIG_ZMK_SPLIT) OR CONFIG_ZMK_SPLIT_ROLE_CENTRAL)

  cmake_minimum_required(VERSION 3.13.1)
  # Simple helper CMake for adding this as a Zephyr library
  # If you place this folder into a Zephyr/ZMK workspace, you can include sources from here
  # by using zephyr_include_directories() and zephyr_library_sources() in your top-level CMakeLists.txt.

  zephyr_include_directories(include)
  zephyr_library()


  # zephyr_syscall_header(include/zmk/behavior.h)
  zephyr_syscall_header(include/zmk/character_map.h)
  # zephyr_syscall_header(${APPLICATION_SOURCE_DIR}/include/drivers/ext_power.h)




  zephyr_library_sources(
      src/behavior_send_string.c
      src/character_map.c
      src/send_string.c
  )

  zephyr_include_directories(include)
  zephyr_library_include_directories(include)
  #zephyr_library_sources(include/character_map.h)

  zephyr_include_directories(${APPLICATION_SOURCE_DIR}/include)


  # Универсально: использовать переменные из окружения сборки
  if(DEFINED ZMK_APP_DIR)
    zephyr_include_directories(${ZMK_APP_DIR}/include)
  elseif(EXISTS ${ZEPHYR_BASE}/../app/include)
    zephyr_include_directories(${ZEPHYR_BASE}/../app/include)
  endif()

  zephyr_include_directories(${ZEPHYR_BASE}/include)

  zephyr_include_directories(${ZEPHYR_BASE}/zmk/include)

  # expose headers that are in include/
  # zephyr_library_include_directories(include)
  # zephyr_library_sources(${APPLICATION_SOURCE_DIR}/include)
endif()
