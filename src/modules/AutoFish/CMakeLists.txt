# AutoFish: port of AzerothCore's mod-autofish to the Forever module framework (see src/modules/README.md).
# Switch on with -DBUILD_AUTO_FISH=1 at configure time.

option(BUILD_AUTO_FISH "Build the AutoFish module (clicks the fishing bobber, loots the catch and recasts)" 0)
if(NOT BUILD_AUTO_FISH)
  return()
endif()

add_library(auto-fish STATIC
  ${CMAKE_CURRENT_SOURCE_DIR}/AutoFish.cpp)

target_link_libraries(auto-fish
  PRIVATE
    trinity-core-interface
  PUBLIC
    game-interface)

set_target_properties(auto-fish
  PROPERTIES
    FOLDER "src/modules/AutoFish")

trinity_add_module(auto-fish AddSC_auto_fish
  CONFIGS
    ${CMAKE_CURRENT_SOURCE_DIR}/conf/auto_fish.conf.dist)

message(STATUS "AutoFish module enabled")
