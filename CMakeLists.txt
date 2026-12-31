cmake_minimum_required(VERSION 3.20)
project(ORRERY VERSION 1.0.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(raylib)
add_executable(orrery src/main.cpp)
target_link_libraries(orrery PRIVATE raylib)
file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})
if(APPLE)
  set_target_properties(orrery PROPERTIES
    MACOSX_BUNDLE TRUE
    OUTPUT_NAME "ORRERY"
    MACOSX_BUNDLE_GUI_IDENTIFIER "org.abusiks.orrery"
    MACOSX_BUNDLE_BUNDLE_NAME "ORRERY"
  )
  target_link_libraries(orrery PRIVATE "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
  add_custom_command(TARGET orrery POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
      ${CMAKE_SOURCE_DIR}/assets "$<TARGET_BUNDLE_DIR:orrery>/Contents/MacOS/assets"
    COMMENT "Bundling ORRERY planet models and textures"
  )
endif()
install(TARGETS orrery BUNDLE DESTINATION . RUNTIME DESTINATION .)
