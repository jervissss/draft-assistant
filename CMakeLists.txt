cmake_minimum_required(VERSION 3.16)

project(draft-assistant LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(draft-assistant main.cpp)

include(GNUInstallDirs)
install(TARGETS draft-assistant
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
