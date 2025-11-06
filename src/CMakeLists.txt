# Here we find a typical ROS description package, this set the MC_UR5E_DESCRIPTION_PATH CMake variable
find_description_package(staubli_tx2_60_description)
find_description_package(staubli_tx60_description)
if(EXISTS "${STAUBLI_TX2_60_DESCRIPTION_PATH}")
  set(STAUBLI_TX2_60_DESCRIPTION_PATH "${STAUBLI_TX2_60_DESCRIPTION_PATH}")
endif()

# Generate the robot module C++ code using this value
configure_file(staubli.in.cpp "${CMAKE_CURRENT_BINARY_DIR}/staubli.cpp")

set(staubli_SRC
  "${CMAKE_CURRENT_BINARY_DIR}/staubli.cpp"
)
set(staubli_HDR
  staubli.h
)

add_robot(staubli ${staubli_SRC} ${staubli_HDR})
target_include_directories(staubli PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
