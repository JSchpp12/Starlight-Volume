find_package(GTest CONFIG REQUIRED)

add_executable(starlight_volume_tests
    test_VDBLibraryReader.cpp
    test_distance_metrics_json.cpp
)

target_link_libraries(starlight_volume_tests PRIVATE
    starlight_volume
    GTest::gtest
    GTest::gtest_main
)

target_compile_features(starlight_volume_tests PRIVATE cxx_std_23)

include(GoogleTest)
gtest_discover_tests(starlight_volume_tests)
