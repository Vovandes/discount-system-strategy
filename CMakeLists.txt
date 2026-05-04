cmake_minimum_required(VERSION 3.20)
project(DiscountSystem VERSION 1.0.0 LANGUAGES CXX)

# Устанавливаем стандарт C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Генерировать compile_commands.json (удобно для clang-tidy, IDE)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Опция включения санитайзеров (Address, Leak, Undefined Behavior)
option(ENABLE_ASAN "Enable sanitizers (ASan, LSan, UBSan)" ON)

# Исполняемый файл
add_executable(discount_app
    src/main.cpp
    src/order.cpp
    # Добавь другие .cpp, если будут
)

# Где искать заголовки
target_include_directories(discount_app PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Убираем возможные старые флаги /W, чтобы наши /W4 точно применились
string(REGEX REPLACE "/W[0-4]" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")

# Базовые флаги компилятора (всегда)
target_compile_options(discount_app PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX;/EHsc;/utf-8>
    $<$<CXX_COMPILER_ID:GNU>:-Wall;-Wextra;-Werror;-pedantic>
    $<$<CXX_COMPILER_ID:Clang>:-Wall;-Wextra;-Werror;-pedantic>
)

# Санитайзеры только если ENABLE_ASAN=ON и конфигурация Debug
if(ENABLE_ASAN)
    target_compile_options(discount_app PRIVATE
        $<$<AND:$<CXX_COMPILER_ID:MSVC>,$<CONFIG:Debug>>:/fsanitize=address>
        $<$<AND:$<CXX_COMPILER_ID:GNU>,$<CONFIG:Debug>>:-fsanitize=address;-fsanitize=undefined;-fsanitize=leak>
        $<$<AND:$<CXX_COMPILER_ID:Clang>,$<CONFIG:Debug>>:-fsanitize=address;-fsanitize=undefined;-fsanitize=leak>
    )
endif()

# Отключаем предупреждения о небезопасных CRT (если требуется)
if(MSVC)
    target_compile_definitions(discount_app PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()