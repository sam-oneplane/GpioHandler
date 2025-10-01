# src/CMakeLists.txt

set(CORE_SRC_FILES
    ${CMAKE_SOURCE_DIR}/src/Handler/GpioHandler.cpp
    ${CMAKE_SOURCE_DIR}/src/Handler/RandHandler.cpp
    ${CMAKE_SOURCE_DIR}/src/Gpio/GpioLine.cpp
)

# Create unified core library (all source files)
add_library(gpio-lib STATIC ${CORE_SRC_FILES})

target_include_directories(gpio-lib PUBLIC ${CMAKE_SOURCE_DIR}/include)
# target_link_libraries(gpio-lib PRIVATE Threads::Threads)
target_link_libraries(gpio-lib PRIVATE gpiod)

# Main executable
add_executable(signals-counter ${CMAKE_SOURCE_DIR}/main.cpp)

target_link_libraries(signals-counter PRIVATE gpio-lib) 
