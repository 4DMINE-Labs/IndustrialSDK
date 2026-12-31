cmake_minimum_required(VERSION 3.22)
project(Inspection LANGUAGES C CXX)
find_package(IndustrialBinary CONFIG REQUIRED PATHS "${CMAKE_CURRENT_LIST_DIR}/.." NO_DEFAULT_PATH)
add_executable(inspection main.c)
add_executable(controls controls.cpp)
foreach(app inspection controls)
  target_link_libraries(${app} PRIVATE Industrial::Binary)
endforeach()
# Both clients share the same output directory.
industrial_binary_deploy(inspection)
add_dependencies(controls inspection)
target_link_libraries(controls PRIVATE d2d1 windowscodecs ole32)

add_executable(IndustrialGallery WIN32 gallery.cpp)
target_compile_features(IndustrialGallery PRIVATE cxx_std_17)
target_compile_definitions(IndustrialGallery PRIVATE UNICODE _UNICODE)
target_compile_options(IndustrialGallery PRIVATE /utf-8)
target_link_libraries(IndustrialGallery PRIVATE Industrial::Binary)
add_dependencies(IndustrialGallery inspection)

add_executable(imaging imaging.c)
target_link_libraries(imaging PRIVATE Industrial::Binary)
add_dependencies(imaging inspection)

add_executable(processing processing.c)
target_link_libraries(processing PRIVATE Industrial::Binary)
add_dependencies(processing inspection)

add_executable(gpu gpu.c)
target_link_libraries(gpu PRIVATE Industrial::Binary)
add_dependencies(gpu inspection)

add_executable(inference inference.c)
target_link_libraries(inference PRIVATE Industrial::Binary)
add_dependencies(inference inspection)

add_executable(spatial spatial.c)
target_link_libraries(spatial PRIVATE Industrial::Binary)
add_dependencies(spatial inspection)

add_executable(onnx_client onnx_client.c)
target_link_libraries(onnx_client PRIVATE Industrial::Binary)
add_dependencies(onnx_client inspection)
foreach(name yolo8 yolo5 unet binary)
  add_custom_command(TARGET inspection POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_LIST_DIR}/../bin/${name}.onnx" "$<TARGET_FILE_DIR:inspection>" VERBATIM)
endforeach()

add_executable(files_client files_client.c)
target_link_libraries(files_client PRIVATE Industrial::Binary)
add_dependencies(files_client inspection)
