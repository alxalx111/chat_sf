cmake_minimum_required(VERSION 3.15)
project(chat VERSION 1.0.0 LANGUAGES CXX)

# Отключаем C++ Build Insights если есть проблемы (только для Windows)
if(MSVC)
    set(CMAKE_VS_GLOBALS "EnableCppBuildInsights=false")
endif()

# Настройка стандартов C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Настройки компилятора
if(MSVC)
    add_compile_options(/W3)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Автоматический поиск исходных файлов
file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE HEADERS "include/*.h")

# Проверка файлов
if(NOT SOURCES)
    message(FATAL_ERROR "No source files found in src/ directory")
endif()

# Создание исполняемого файла
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Пути включения
target_include_directories(${PROJECT_NAME} PRIVATE include src)

#================================================================================
# УНИВЕРСАЛЬНЫЕ НАСТРОЙКИ ПУТЕЙ - для всех платформ
#================================================================================

if(MSVC)
    # Для Multi-Config генераторов (Visual Studio)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
        ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    )

    # Явно указываем пути для каждой конфигурации
    set_target_properties(${PROJECT_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/bin/Debug
        RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/bin/Release
        RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL ${CMAKE_BINARY_DIR}/bin/MinSizeRel
        RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO ${CMAKE_BINARY_DIR}/bin/RelWithDebInfo
    )
else()
    # Для Linux и других Unix-систем (Single-Config)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
endif()

#================================================================================
# НАСТРОЙКА ДАННЫХ - НЕ КОПИРУЕМ, ИСПОЛЬЗУЕМ ИСХОДНУЮ ПАПКУ
#================================================================================

# Создаем папку data в исходном коде если её нет
if(NOT EXISTS ${CMAKE_SOURCE_DIR}/data)
    file(MAKE_DIRECTORY ${CMAKE_SOURCE_DIR}/data)
    file(MAKE_DIRECTORY ${CMAKE_SOURCE_DIR}/data/databases)
    file(MAKE_DIRECTORY ${CMAKE_SOURCE_DIR}/data/messages)
endif()

#================================================================================
# ПЕРЕДАЧА ПУТЕЙ В КОД ПРОГРАММЫ
#================================================================================

# Для всех платформ используем абсолютный путь к исходным данным
target_compile_definitions(${PROJECT_NAME} 
    PRIVATE 
        DATA_PATH="${CMAKE_SOURCE_DIR}/data"
)

#================================================================================
# ИНФОРМАЦИЯ О КОНФИГУРАЦИИ
#================================================================================

message(STATUS "==========================================")
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Generator: ${CMAKE_GENERATOR}")
message(STATUS "Platform: ${CMAKE_SYSTEM_NAME}")
message(STATUS "Data directory: ${CMAKE_SOURCE_DIR}/data")

if(MSVC)
    message(STATUS "Output structure:")
    message(STATUS "  - Debug: bin/Debug/${PROJECT_NAME}.exe")
    message(STATUS "  - Release: bin/Release/${PROJECT_NAME}.exe")
    message(STATUS "  - Data: ${CMAKE_SOURCE_DIR}/data/")
else()
    message(STATUS "Output: ${CMAKE_BINARY_DIR}/${PROJECT_NAME}")
    message(STATUS "Data: ${CMAKE_SOURCE_DIR}/data/")
endif()

message(STATUS "==========================================")