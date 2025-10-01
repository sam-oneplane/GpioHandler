find_package(GTest REQUIRED)


add_executable(runTests
    SignalATest.cpp
)

target_link_libraries(runTests PRIVATE 
    gpio-lib 
    GTest::gtest 
    GTest::gmock 
    GTest::gtest_main
    pthread
)

target_include_directories(runTests PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

include(GoogleTest)
gtest_discover_tests(runTests)
