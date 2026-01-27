#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "MikuLogger::MikuLogger" for configuration ""
set_property(TARGET MikuLogger::MikuLogger APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(MikuLogger::MikuLogger PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_NOCONFIG "CXX"
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/libMikuLogger.a"
  )

list(APPEND _cmake_import_check_targets MikuLogger::MikuLogger )
list(APPEND _cmake_import_check_files_for_MikuLogger::MikuLogger "${_IMPORT_PREFIX}/lib/libMikuLogger.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
