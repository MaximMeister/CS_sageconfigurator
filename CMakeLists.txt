cmake_minimum_required(VERSION 3.16)
project(SaegeGui)

find_package(CopperSpice REQUIRED)

if(CMAKE_SYSTEM_NAME MATCHES "(Linux|OpenBSD|FreeBSD)")
  include(GNUInstallDirs)
  set(CMAKE_INSTALL_RPATH "\$ORIGIN")
else()
  message(FATAL_ERROR "Unsupported Operating System.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(${PROJECT_NAME}
  src/main.cpp
  src/mainwindow.cpp
  src/sheetview.cpp
  src/cutting.cpp
)

target_link_libraries(${PROJECT_NAME}
  PRIVATE
  CopperSpice::CsCore
  CopperSpice::CsGui
)

install(TARGETS ${PROJECT_NAME} DESTINATION .)
cs_copy_library(CsCore)
cs_copy_library(CsGui)
cs_copy_plugins(CsGui)

