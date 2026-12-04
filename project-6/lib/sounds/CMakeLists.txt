add_library(sounds sounds.cpp)
target_include_directories(sounds PUBLIC .)
target_link_libraries(sounds
 PRIVATE
 project-warnings
 complex-number
 complex-number-parser
 filters
)
