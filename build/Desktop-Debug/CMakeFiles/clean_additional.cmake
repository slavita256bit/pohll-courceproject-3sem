# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/marketplace_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/marketplace_autogen.dir/ParseCache.txt"
  "CMakeFiles/sample-catalog_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/sample-catalog_autogen.dir/ParseCache.txt"
  "marketplace_autogen"
  "sample-catalog_autogen"
  )
endif()
