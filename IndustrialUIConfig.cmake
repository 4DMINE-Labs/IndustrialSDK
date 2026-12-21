if(NOT WIN32 OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8 OR
   CMAKE_SYSTEM_PROCESSOR MATCHES "([Aa][Rr][Mm]|aarch)" OR
   (CMAKE_GENERATOR_PLATFORM AND NOT CMAKE_GENERATOR_PLATFORM STREQUAL "x64"))
  message(FATAL_ERROR "Industrial UI Community requires Windows x64")
endif()
if(NOT TARGET IndustrialUI::Native)
  add_library(IndustrialUI::Native SHARED IMPORTED)
  set_target_properties(IndustrialUI::Native PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/include"
    IMPORTED_IMPLIB "${CMAKE_CURRENT_LIST_DIR}/lib/MineUI.lib"
    IMPORTED_LOCATION "${CMAKE_CURRENT_LIST_DIR}/bin/MineUI.dll")
endif()
function(industrial_ui_attach target)
  target_link_libraries(${target} PRIVATE IndustrialUI::Native)
  add_custom_command(TARGET ${target} POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "$<TARGET_FILE:IndustrialUI::Native>" "$<TARGET_FILE_DIR:${target}>" VERBATIM)
endfunction()
if(NOT TARGET IndustrialUI::Mfc)
  add_library(IndustrialUI::Mfc STATIC IMPORTED)
  set_target_properties(IndustrialUI::Mfc PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/include"
    INTERFACE_COMPILE_DEFINITIONS "NOMINMAX;UNICODE;_UNICODE"
    IMPORTED_LOCATION "${CMAKE_CURRENT_LIST_DIR}/lib/IndustrialMfc.lib")
endif()
