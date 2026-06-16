cmake_minimum_required(VERSION 3.14)
project(second_lab CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Импорт Google Test через FetchContent
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
# Предотвращает переопределения CRT флагов на Windows
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include_directories(src)

# Главный исполняемый файл
add_executable(second_lab
    main.cpp
    src/IEnumerable.h
    src/IEnumerator.h
    src/ICollection.h
    src/DynamicArray.h
    src/LinkedList.h
    src/Option.h
    src/Sequence.h
    src/ArraySequence.h
    src/ListSequence.h
    src/MutableArraySequence.h
    src/ImmutableArraySequence.h
    src/MutableListSequence.h
    src/ImmutableListSequence.h
    src/SequencePrint.h
    src/Sequence.h
)

# Исполняемый файл для тестов
add_executable(run_tests
    tests/test_DynamicArray.cpp
    tests/test_LinkedList.cpp
    tests/test_ArraySequence.cpp
    tests/test_ListSequence.cpp
)
target_link_libraries(run_tests gtest_main)
include(CTest)
enable_testing()
add_test(NAME AllTests COMMAND run_tests)