add_executable(compiler ./song_compiler.cpp)
target_link_libraries(compiler
 PUBLIC
 project-warnings
 complex-number
 utils
 parser
 sounds
)
