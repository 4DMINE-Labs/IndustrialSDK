if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "Use Windows x64 MSVC")
endif()
if(NOT TARGET Industrial::Binary)
  add_library(Industrial::Binary INTERFACE IMPORTED)
  set_property(TARGET Industrial::Binary PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/include")
  foreach(module IndustrialRuntime IndustrialUI_C IndustrialQuality IndustrialVision2D IndustrialControls IndustrialPlots IndustrialFiles)
    add_library(Industrial::Binary${module} SHARED IMPORTED)
    set_target_properties(Industrial::Binary${module} PROPERTIES
      IMPORTED_IMPLIB "${CMAKE_CURRENT_LIST_DIR}/lib/${module}.lib"
      IMPORTED_LOCATION "${CMAKE_CURRENT_LIST_DIR}/bin/${module}.dll")
    target_link_libraries(Industrial::Binary INTERFACE Industrial::Binary${module})
  endforeach()
endif()
function(industrial_binary_deploy target)
  foreach(module IndustrialRuntime IndustrialUI_C IndustrialQuality IndustrialVision2D IndustrialControls IndustrialPlots IndustrialFiles)
    add_custom_command(TARGET ${target} POST_BUILD COMMAND "${CMAKE_COMMAND}" -E copy_if_different
      "$<TARGET_FILE:Industrial::Binary${module}>" "$<TARGET_FILE_DIR:${target}>" VERBATIM)
  endforeach()
endfunction()

if(NOT TARGET Industrial::NativeMfc)
  add_library(Industrial::NativeMfc STATIC IMPORTED)
  set_target_properties(Industrial::NativeMfc PROPERTIES
    IMPORTED_LOCATION "${CMAKE_CURRENT_LIST_DIR}/lib/IndustrialMfc.lib"
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/include"
    INTERFACE_COMPILE_DEFINITIONS "UNICODE;_UNICODE;NOMINMAX")
endif()
