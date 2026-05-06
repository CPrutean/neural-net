cmake_minimum_required(VERSION 3.23)

project(neural-network)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(neural-network-lib STATIC
  src/Activations.cpp
  src/Dense.cpp
  src/Layer.cpp
  src/Matrix.cpp
  src/Network.cpp
)
target_compile_features(neural-network-lib PUBLIC cxx_std_23)
target_include_directories(neural-network-lib PUBLIC include)

add_executable(neural-network src/main.cpp)
target_compile_features(neural-network PRIVATE cxx_std_17)
target_link_libraries(neural-network PRIVATE neural-network-lib)
