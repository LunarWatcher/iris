add_library(iris
    iris/data/DataObject.cpp
    iris/data/DataPointer.cpp

    iris/data/DataObject.hpp
    iris/data/DataPointer.hpp


    iris/config.cpp
    iris/environment.cpp
    iris/function_storage.cpp
    iris/lexer.cpp
    iris/renderer.cpp
    iris/parser.cpp

    iris/config.hpp
    iris/environment.hpp
    iris/exceptions.hpp
    iris/function_storage.hpp
    iris/iris.hpp
    iris/lexer.hpp
    iris/node.hpp
    iris/parser.hpp
    iris/renderer.hpp
    iris/statistics.hpp
    iris/template.hpp
    iris/throw.hpp
    iris/token.hpp
    iris/utils.hpp
)

add_library(iris::iris ALIAS iris)

target_include_directories(iris
PUBLIC
    ./
)
