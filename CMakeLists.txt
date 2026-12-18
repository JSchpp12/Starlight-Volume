cmake_minimum_required(VERSION 3.26)

project(starlight_volume
    DESCRIPTION "Volume library for Starlight"
    LANGUAGES CXX
    VERSION 1.0.0
)

option(STARLIGHT_VOLUME_BUILD_TESTS "Build Starlight-Volume unit tests" OFF)

# UndefinedBehaviorSanitizer (mirrors the superproject's STAR_ENABLE_UBSAN).
option(STAR_ENABLE_UBSAN "Enable UBSan" OFF)
if(STAR_ENABLE_UBSAN)
	if(NOT _star_ubsan_applied
			AND CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU"
			AND NOT CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
		message("${PROJECT_NAME} - Enable UBSAN")
		add_compile_options(-fsanitize=undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
		add_link_options(-fsanitize=undefined)
		set(_star_ubsan_applied TRUE)
	elseif(NOT _star_ubsan_applied)
		message(STATUS "${PROJECT_NAME} - UBSan unavailable for ${CMAKE_CXX_COMPILER_ID} on this toolchain; skipping")
	endif()
endif()

find_package(starlight_common CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(OpenVDB CONFIG REQUIRED)
find_package(TBB CONFIG REQUIRED)
find_package(zstd CONFIG REQUIRED)

if(NOT TARGET Starlight::starlight)
    # Fallback: when building volume standalone, use the installed/config package
    find_package(starlight CONFIG REQUIRED)
endif()

set(${PROJECT_NAME}_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/command/VDBTypes.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/command/VDBQueryResult.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/command/GetVDBRegistration.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/data/VolumeDataBase.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/data/FogData.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/struct/ExpFogInfo.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/struct/ExpFogInfo_json.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/struct/FogInfo.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/struct/FogInfo_json.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/struct/LinearFogInfo.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/struct/LinearFogInfo_json.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/struct/MarchedFogInfo.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/struct/MarchedFogInfo_json.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/data/LevelSetData.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/io/VolumeFile.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/io/VolumeDirectoryProcessor.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/io/VDBLibrary.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/io/VDBLibraryReader.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/io/VDBLibraryEntryReader.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/material/VolumeDataMaterial.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/service/PendingVDBLibrary.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/service/VDBFileService.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/transfer/VDBTransfer.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/to_shader/ExpFogCalculator.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/to_shader/FinalizedInfo.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/to_shader/LinearFogCalculator.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/to_shader/MarchedFogCalculator.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/render_system/CopyDstResources.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/from_shader/DistanceCalculationResult.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/from_shader/DistanceCalculatorException.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/from_shader/ExponentialDistanceCalculator.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/from_shader/LinearDistanceCalculator.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/from_shader/RayDistanceStats.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/from_shader/RayDistanceCalculator.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/from_shader/RayDistanceStats_json.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/from_shader/RayVisibilityMetrics.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/from_shader/RayVisibilityMetrics_json.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/from_shader/VisibilityDistanceInfo.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_volume/util/from_shader/VisibilityDistanceInfo_json.hpp
)

set(${PROJECT_NAME}_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/command/VDBQueryResult.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/data/VolumeDataBase.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/data/FogData.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/struct/ExpFogInfo_json.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/struct/FogInfo_json.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/struct/LinearFogInfo_json.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/struct/MarchedFogInfo_json.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/data/LevelSetData.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/io/VolumeFile.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/io/VolumeDirectoryProcessor.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/io/VDBLibraryReader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/io/VDBLibraryEntryReader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/material/VolumeDataMaterial.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/service/VDBFileService.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/transfer/VDBTransfer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/util/to_shader/ExpFogCalculator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/util/to_shader/LinearFogCalculator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/util/to_shader/MarchedFogCalculator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/util/from_shader/DistanceCalculatorException.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/util/from_shader/ExponentialDistanceCalculator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/util/from_shader/LinearDistanceCalculator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/util/from_shader/RayDistanceStats_json.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/util/from_shader/RayDistanceCalculator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/util/from_shader/RayVisibilityMetrics_json.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_volume/util/from_shader/VisibilityDistanceInfo_json.cpp
)

add_library(${PROJECT_NAME} STATIC
    ${${PROJECT_NAME}_HEADERS}
    ${${PROJECT_NAME}_SOURCES}
)

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_23)

if (MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
        /bigobj
        /Zc:__cplusplus
    )
endif()

target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_definitions(${PROJECT_NAME}
    PUBLIC
        NANOVDB_USE_OPENVDB
)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        Starlight::starlight
        starlight_common
        nlohmann_json::nlohmann_json
        OpenVDB::openvdb
        TBB::tbb
        zstd::libzstd
)

add_library(Starlight::volume ALIAS ${PROJECT_NAME})

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(TARGETS ${PROJECT_NAME}
    EXPORT starlight_volumeTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT starlight_volumeTargets
    FILE        starlight_volumeTargets.cmake
    NAMESPACE   Starlight::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/starlight_volume
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/starlight_volumeConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/starlight_volumeConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/starlight_volume
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/starlight_volumeConfigVersion.cmake
    VERSION       ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/starlight_volumeConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/starlight_volumeConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/starlight_volume
)

if(STARLIGHT_VOLUME_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
