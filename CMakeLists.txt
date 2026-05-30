cmake_minimum_required(VERSION 3.14)
project(DungeonCrawler CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
  ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
  GIT_TAG        v5.0.0
)

FetchContent_MakeAvailable(ftxui)

add_executable(dungeon
  src/main.cpp
  src/entity.cpp
  src/dungeon.cpp
  src/game.cpp
  src/ui.cpp
  src/sound.cpp
)

target_link_libraries(dungeon
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
)

target_include_directories(dungeon PRIVATE src)

if(WIN32)
  target_compile_definitions(dungeon PRIVATE UNICODE _UNICODE)
  target_link_options(dungeon PRIVATE -static-libgcc -static-libstdc++)
endif()
