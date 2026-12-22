# RenkuBASIC interpreter and library
#
# Targets:
#   renkubasic          - the interpreter executable (formerly yab)
#   librenkubasic.so    - the interpreter as a shared library (formerly libyab.so)

find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

# The interpreter core. NkbMain.cpp is the executable's entry point and is
# deliberately not part of the shared library.
set(RENKUBASIC_SOURCES
  main.c
  io.c
  function.c
  symbol.c
  graphic.c
  NkbInterface.cpp
  NkbWindow.cpp
  NkbView.cpp
  NkbBitmapView.cpp
  NkbFilePanel.cpp
  NkbFilePanelLooper.cpp
  NkbList.cpp
  NkbText.cpp
  NkbStackView.cpp
  NkbTabView.cpp
  SplitPane.cpp
  URLView.cpp
  Spinner.cpp
  CalendarControl.cpp
  column/ColumnListView.cpp
  column/NkbColumnType.cpp
  column/ColorTools.cpp
)

bison_target(NkbParser
  nkbasic.bison
  ${CMAKE_CURRENT_BINARY_DIR}/bison.c
  DEFINES_FILE ${CMAKE_CURRENT_BINARY_DIR}/bison.h
  COMPILE_FLAGS "-l -t -v"
)

flex_target(NkbLexer
  nkbasic.flex
  ${CMAKE_CURRENT_BINARY_DIR}/flex.c
  COMPILE_FLAGS "-i -I -L -s"
)

add_flex_bison_dependency(NkbLexer NkbParser)

add_library(renkubasic_objects OBJECT
  ${RENKUBASIC_SOURCES}
  ${BISON_NkbParser_OUTPUTS}
  ${FLEX_NkbLexer_OUTPUTS}
)

set_target_properties(renkubasic_objects PROPERTIES
  POSITION_INDEPENDENT_CODE ON
)

target_include_directories(renkubasic_objects PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}/column
  ${CMAKE_CURRENT_BINARY_DIR}
)

target_compile_definitions(renkubasic_objects PRIVATE UNIX)

find_library(BE_LIBRARY be REQUIRED)
find_library(ROOT_LIBRARY root REQUIRED)
find_library(TRANSLATION_LIBRARY translation REQUIRED)
find_library(MEDIA_LIBRARY media REQUIRED)
find_library(GAME_LIBRARY game REQUIRED)
find_library(TRACKER_LIBRARY tracker REQUIRED)
find_library(NCURSES_LIBRARY ncurses REQUIRED)

# Haiku installs the ncurses headers in a private subdirectory.
find_path(NCURSES_INCLUDE_DIR ncurses.h
  PATHS
    /boot/system/develop/headers/ncurses
    /boot/home/config/include/ncurses
)
if(NCURSES_INCLUDE_DIR)
  target_include_directories(renkubasic_objects PRIVATE ${NCURSES_INCLUDE_DIR})
endif()

set(RENKUBASIC_LIBS
  ${BE_LIBRARY}
  ${ROOT_LIBRARY}
  ${TRANSLATION_LIBRARY}
  ${MEDIA_LIBRARY}
  ${GAME_LIBRARY}
  ${TRACKER_LIBRARY}
  ${NCURSES_LIBRARY}
)

# librenkubasic.so
add_library(renkubasic SHARED $<TARGET_OBJECTS:renkubasic_objects>)
set_target_properties(renkubasic PROPERTIES LINKER_LANGUAGE CXX)
target_link_libraries(renkubasic PRIVATE ${RENKUBASIC_LIBS})

# renkubasic executable
add_executable(renkubasic_app
  NkbMain.cpp
  $<TARGET_OBJECTS:renkubasic_objects>
)
set_target_properties(renkubasic_app PROPERTIES
  OUTPUT_NAME renkubasic
  LINKER_LANGUAGE CXX
)
target_include_directories(renkubasic_app PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}/column
  ${CMAKE_CURRENT_BINARY_DIR}
)
target_compile_definitions(renkubasic_app PRIVATE UNIX)
target_link_options(renkubasic_app PRIVATE -Wl,--export-dynamic)
target_link_libraries(renkubasic_app PRIVATE ${RENKUBASIC_LIBS})

# Apply NKB.rdef (icon, signature, version and app flags) to the executable
# after linking. The app flags matter at run time: B_MULTIPLE_LAUNCH lets
# several programs run at once, and B_BACKGROUND_APP keeps the interpreter
# out of the Deskbar, where rkb_launcher represents the application.
#
# rc and xres ship with the RenkuOS/Haiku development tools. This step is a
# convenience, never a requirement: switch it off with
# -DRENKUBASIC_APPLY_RDEF=OFF, and if rc or xres is missing or fails the build
# carries on with a warning instead of stopping.
option(RENKUBASIC_APPLY_RDEF
  "Apply NKB.rdef (icon, signature, app flags) to renkubasic" ON)

if(RENKUBASIC_APPLY_RDEF)
  find_program(RC_EXECUTABLE rc)
  find_program(XRES_EXECUTABLE xres)
  if(RC_EXECUTABLE AND XRES_EXECUTABLE)
    set(NKB_RESOURCE_FILE ${CMAKE_CURRENT_BINARY_DIR}/NKB.rsrc)
    add_custom_command(TARGET renkubasic_app POST_BUILD
      COMMAND ${CMAKE_COMMAND}
        -DRC=${RC_EXECUTABLE}
        -DXRES=${XRES_EXECUTABLE}
        -DRDEF=${CMAKE_CURRENT_SOURCE_DIR}/NKB.rdef
        -DRSRC=${NKB_RESOURCE_FILE}
        -DEXECUTABLE=$<TARGET_FILE:renkubasic_app>
        -P ${CMAKE_CURRENT_SOURCE_DIR}/ApplyResources.cmake
      BYPRODUCTS ${NKB_RESOURCE_FILE}
      COMMENT "Applying NKB.rdef to renkubasic (non-fatal)"
      VERBATIM
    )
  else()
    message(STATUS "rc or xres not found: NKB.rdef will not be applied to renkubasic")
  endif()
endif()

install(TARGETS renkubasic_app renkubasic
  RUNTIME DESTINATION bin
  LIBRARY DESTINATION lib
)
