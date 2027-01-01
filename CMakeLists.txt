cmake_minimum_required(VERSION 3.20)
project(kivo_c VERSION 0.1.0 LANGUAGES C)
add_library(kivo_c src/kivo.c src/core.c src/lex.c src/parse.c src/resolve.c
  src/write.c src/format.c src/validate.c src/schema.c src/pattern.c src/associations.c
  src/jsonschema.c vendor/yyjson/yyjson.c)
target_compile_features(kivo_c PUBLIC c_std_99)
target_include_directories(kivo_c PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>" "$<INSTALL_INTERFACE:include>"
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/vendor/yyjson")
if(BUILD_SHARED_LIBS)
  target_compile_definitions(kivo_c PUBLIC KIVO_SHARED PRIVATE KIVO_BUILDING)
  set_target_properties(kivo_c PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS OFF)
endif()
include(CTest)
if(BUILD_TESTING)
  add_executable(kivo_c_test tests/basic.c)
  target_link_libraries(kivo_c_test PRIVATE kivo_c)
  add_test(NAME kivo_c_basic COMMAND kivo_c_test)
  add_executable(kivo_c_native_test tests/native.c)
  target_link_libraries(kivo_c_native_test PRIVATE kivo_c)
  add_test(NAME kivo_c_native COMMAND kivo_c_native_test)
endif()

include(GNUInstallDirs)
install(TARGETS kivo_c EXPORT KivoTargets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT KivoTargets NAMESPACE kivo:: FILE KivoTargets.cmake
  DESTINATION share/kivo-c)
install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/cmake/kivo-c-config.cmake"
  DESTINATION share/kivo-c)

include(CMakePackageConfigHelpers)
write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/kivo-c-config-version.cmake"
  VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/kivo-c-config-version.cmake"
  DESTINATION share/kivo-c)
