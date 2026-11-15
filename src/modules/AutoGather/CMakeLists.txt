# AutoGather: port of AzerothCore's mod-auto-gather to the Forever module framework (see src/modules/README.md).
# Switch on with -DBUILD_AUTO_GATHER=1 at configure time.

option(BUILD_AUTO_GATHER "Build the AutoGather module (auto-gathers herb/ore nodes and skins corpses near the player)" 0)
if(NOT BUILD_AUTO_GATHER)
  return()
endif()

add_library(auto-gather STATIC
  ${CMAKE_CURRENT_SOURCE_DIR}/AutoGather.cpp)

target_link_libraries(auto-gather
  PRIVATE
    trinity-core-interface
  PUBLIC
    game-interface)

set_target_properties(auto-gather
  PROPERTIES
    FOLDER "src/modules/AutoGather")

trinity_add_module(auto-gather AddSC_auto_gather
  CONFIGS
    ${CMAKE_CURRENT_SOURCE_DIR}/conf/auto_gather.conf.dist)

message(STATUS "AutoGather module enabled")
