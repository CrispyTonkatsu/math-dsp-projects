add_library(parser ./parser.cpp)
target_include_directories(parser PUBLIC .)
target_link_libraries(parser
 PUBLIC
 project-warnings
)
