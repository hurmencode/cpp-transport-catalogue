cmake_minimum_required(VERSION 3.10)
project(TransportCatalogue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(SRC transport-catalogue)

add_executable(transport_catalogue
  ${SRC}/main.cpp
  ${SRC}/domain.cpp
  ${SRC}/geo.cpp
  ${SRC}/json.cpp
  ${SRC}/json_builder.cpp
  ${SRC}/json_reader.cpp
  ${SRC}/map_renderer.cpp
  ${SRC}/request_handler.cpp
  ${SRC}/svg.cpp
  ${SRC}/transport_catalogue.cpp
  ${SRC}/transport_router.cpp
)

if(MSVC)
  target_compile_options(transport_catalogue PRIVATE /W4)
else()
  target_compile_options(transport_catalogue PRIVATE -Wall -Wextra)
endif()

# Регрессионный тест: вывод программы на examples/input.json
# должен совпадать с эталоном examples/output.json.
enable_testing()
add_test(NAME example_output
  COMMAND ${CMAKE_COMMAND}
    -DEXE=$<TARGET_FILE:transport_catalogue>
    -DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/examples/input.json
    -DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/examples/output.json
    -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/run_example.cmake)
