add_library(genheap_lib STATIC genheap.cpp)

target_include_directories(genheap_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
