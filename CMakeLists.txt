cmake_minimum_required(VERSION 3.16)
project(DIP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# The naive DFT and the diffusion loops are slow without optimizations.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs highgui)

# Shared code used by several programs.
add_library(dip_utils STATIC
  utils/image_io.cpp
  utils/edges.cpp
  utils/fourier.cpp
  utils/display.cpp
)
target_include_directories(dip_utils PUBLIC utils ${OpenCV_INCLUDE_DIRS})
target_link_libraries(dip_utils PUBLIC ${OpenCV_LIBS})
# Absolute path, so the programs work from any working directory.
target_compile_definitions(dip_utils PRIVATE
  DIP_IMAGES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/images"
  DIP_RESULTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/results"
)

# One executable per file in src/.
set(DIP_PROGRAMS
  anisotropic_diffusion
  backprojection
  convolution
  distortion_removal
  double_thresholding
  edge_detection
  fourier_filtering
  fourier_transform
  histogram_equalization
  perspective_transform
)

foreach(program IN LISTS DIP_PROGRAMS)
  add_executable(${program} src/${program}.cpp)
  target_link_libraries(${program} PRIVATE dip_utils)
  # Names the results/<program>/ folder that show() saves into.
  target_compile_definitions(${program} PRIVATE DIP_PROGRAM="${program}")
endforeach()
