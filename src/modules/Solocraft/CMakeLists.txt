# Solocraft: port of AzerothCore's mod-solocraft to the Forever module framework (see src/modules/README.md).
# Switch on with -DBUILD_SOLOCRAFT=1 at configure time.

option(BUILD_SOLOCRAFT "Build the Solocraft module (scales player stats in dungeons and raids by how many players are inside)" 0)
if(NOT BUILD_SOLOCRAFT)
  return()
endif()

add_library(solocraft STATIC
  ${CMAKE_CURRENT_SOURCE_DIR}/Solocraft.cpp)

target_link_libraries(solocraft
  PRIVATE
    trinity-core-interface
  PUBLIC
    game-interface)

set_target_properties(solocraft
  PROPERTIES
    FOLDER "src/modules/Solocraft")

trinity_add_module(solocraft AddSC_solocraft
  CONFIGS
    ${CMAKE_CURRENT_SOURCE_DIR}/conf/solocraft.conf.dist)

message(STATUS "Solocraft module enabled")
