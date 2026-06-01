cmake_minimum_required(VERSION 3.24)
project(prolog_d_preprocessor)

set(CMAKE_CXX_STANDARD 17)

add_executable(prolog_d_preprocessor
        src/main.cpp
        src/Translator.cpp
        src/StringUtils.cpp
        src/ClauseSplitter.cpp
        src/ArgumentParser.cpp
        src/BuiltinTranslator.cpp
        src/HashExpressionTranslator.cpp
        src/NameMangler.cpp
        src/QueryTranslator.cpp
        src/RuntimeLibraryGenerator.cpp)

target_include_directories(prolog_d_preprocessor PRIVATE src)