add_executable(pluck ./pluck.cpp)
target_link_libraries(pluck
 PUBLIC
 project-warnings
 complex-number
 utils
 filters
 sounds
 parser
)
