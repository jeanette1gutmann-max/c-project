cmake_minimum_required(VERSION 3.10)
project(MyCProject C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_BUILD_TYPE Debug)

# Hausaufgabe: gibt die Argumente aus
add_executable(MyCProject-ex src/main.c)

# ---------------------------------------------------------------- Bibliothek tui
add_library(tui STATIC src/tui/tui.c src/tui/tui.h)
target_include_directories(tui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/tui)
target_compile_options(tui PRIVATE -Wall -Wextra)

# ---------------------------------------------------------------- Aufgaben 1 bis 5
add_executable(a1_hallo src/uebungen/a1_hallo.c)
target_link_libraries(a1_hallo PRIVATE tui)

add_executable(a2_uboot src/uebungen/a2_uboot.c)
target_link_libraries(a2_uboot PRIVATE tui)

add_executable(a3_welt src/uebungen/a3_welt.c)
target_link_libraries(a3_welt PRIVATE tui)

add_executable(a4_level src/uebungen/a4_level.c)
target_link_libraries(a4_level PRIVATE tui)

add_executable(a5a_fahrt src/uebungen/a5a_fahrt.c)
target_link_libraries(a5a_fahrt PRIVATE tui m)    # m wegen floorf

add_executable(a5b_spiel src/uebungen/a5b_spiel.c)
target_link_libraries(a5b_spiel PRIVATE tui m)    # m wegen floorf

foreach(ziel a1_hallo a2_uboot a3_welt a4_level a5a_fahrt a5b_spiel)
    target_compile_options(${ziel} PRIVATE -Wall -Wextra)
endforeach()

# ---------------------------------------------------------------- Aufgabe 6: Module
add_library(uboot_logik STATIC src/spiel/welt.c src/spiel/uboot.c src/spiel/spiel.c)
target_include_directories(uboot_logik PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/spiel)
target_compile_options(uboot_logik PRIVATE -Wall -Wextra)
target_link_libraries(uboot_logik PUBLIC m)            # uboot.c braucht floorf

add_executable(a6_uboot src/spiel/main.c)
target_link_libraries(a6_uboot PRIVATE uboot_logik tui)
target_compile_options(a6_uboot PRIVATE -Wall -Wextra)

add_executable(a6_test src/spiel/test_spiel.c)
target_link_libraries(a6_test PRIVATE uboot_logik)      # kein tui!
target_compile_options(a6_test PRIVATE -Wall -Wextra)
