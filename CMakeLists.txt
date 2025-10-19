cmake_minimum_required(VERSION 3.10)
project(WokAndRollQLearning)

# C++標準を設定
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# コンパイラフラグを設定
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# デバッグ情報を有効化
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")

# コンパイルコマンドデータベースを生成
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# インクルードディレクトリを設定
include_directories(src)

# Google Test を検索
find_package(GTest REQUIRED)

# メインライブラリのソースファイル
set(MAIN_SOURCES
    src/common.h
    src/IDVectorConverter.h
    src/IDVectorConverter.cpp
    src/IDVectorConverterManager.h
    src/IDVectorConverterManager.cpp
    src/State.h
    src/State.cpp
    src/Action.h
    src/Action.cpp
    src/ActionTable.h
    src/ActionTable.cpp
    src/ValueTable.h
    src/ValueTable.cpp
    src/RecipeLoader.h
    src/RecipeLoader.cpp
    src/QTable.h
    src/QTable.cpp
)

# メインアプリケーション
add_executable(main src/main.cpp ${MAIN_SOURCES})

# テスト用ライブラリ
add_library(test_lib ${MAIN_SOURCES})

# テスト実行ファイル（Google Test使用）
add_executable(test_IDVectorConverter test/source/test_IDVectorConverter.cpp)
target_link_libraries(test_IDVectorConverter test_lib GTest::gtest GTest::gtest_main)

add_executable(test_State test/source/test_State.cpp)
target_link_libraries(test_State test_lib GTest::gtest GTest::gtest_main)

add_executable(test_Action test/source/test_Action.cpp)
target_link_libraries(test_Action test_lib GTest::gtest GTest::gtest_main)

add_executable(test_ActionTable test/source/test_ActionTable.cpp)
target_link_libraries(test_ActionTable test_lib GTest::gtest GTest::gtest_main)

add_executable(test_ValueTable test/source/test_ValueTable.cpp)
target_link_libraries(test_ValueTable test_lib GTest::gtest GTest::gtest_main)

add_executable(test_RecipeLoader test/source/test_RecipeLoader.cpp)
target_link_libraries(test_RecipeLoader test_lib GTest::gtest GTest::gtest_main)

add_executable(test_QTable test/source/test_QTable.cpp)
target_link_libraries(test_QTable test_lib GTest::gtest GTest::gtest_main)

# 一括テスト用実行ファイル
add_executable(test_all test/source/test_all.cpp)
target_link_libraries(test_all test_lib GTest::gtest GTest::gtest_main)

# デバッグ用実行ファイル
add_executable(analyze_algorithm test_debug/source/analyze_algorithm.cpp)
target_link_libraries(analyze_algorithm test_lib)

# ツール用実行ファイル
add_executable(create_value_table_from_recipe tools/create_value_table_from_recipe.cpp)
target_link_libraries(create_value_table_from_recipe test_lib)

# ビルドディレクトリを設定
set_target_properties(main PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build)
set_target_properties(test_IDVectorConverter PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/test/build)
set_target_properties(test_State PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/test/build)
set_target_properties(test_Action PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/test/build)
set_target_properties(test_ActionTable PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/test/build)
set_target_properties(test_ValueTable PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/test/build)
set_target_properties(test_RecipeLoader PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/test/build)
set_target_properties(test_QTable PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/test/build)
set_target_properties(test_all PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/test/build)
set_target_properties(analyze_algorithm PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/test_debug/build)
set_target_properties(create_value_table_from_recipe PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/tools)

# CTest の設定
enable_testing()
add_test(NAME IDVectorConverterTest COMMAND test_IDVectorConverter)
add_test(NAME StateTest COMMAND test_State)
add_test(NAME ActionTest COMMAND test_Action)
add_test(NAME ActionTableTest COMMAND test_ActionTable)
add_test(NAME ValueTableTest COMMAND test_ValueTable)
add_test(NAME RecipeLoaderTest COMMAND test_RecipeLoader)
add_test(NAME QTableTest COMMAND test_QTable)

# カスタムターゲット
add_custom_target(run_tests
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_IDVectorConverter
    DEPENDS test_IDVectorConverter
    COMMENT "Running IDVectorConverter tests"
)

add_custom_target(run_state_tests
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_State
    DEPENDS test_State
    COMMENT "Running State tests"
)

add_custom_target(run_action_tests
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_Action
    DEPENDS test_Action
    COMMENT "Running Action tests"
)

add_custom_target(run_action_table_tests
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_ActionTable
    DEPENDS test_ActionTable
    COMMENT "Running ActionTable tests"
)

add_custom_target(run_value_table_tests
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_ValueTable
    DEPENDS test_ValueTable
    COMMENT "Running ValueTable tests"
)

add_custom_target(run_recipe_loader_tests
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_RecipeLoader
    DEPENDS test_RecipeLoader
    COMMENT "Running RecipeLoader tests"
)

add_custom_target(run_qtable_tests
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_QTable
    DEPENDS test_QTable
    COMMENT "Running QTable tests"
)

add_custom_target(run_all_tests
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_IDVectorConverter
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_State
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_Action
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_ActionTable
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_ValueTable
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_RecipeLoader
    COMMAND ${CMAKE_BINARY_DIR}/test/build/test_QTable
    DEPENDS test_IDVectorConverter test_State test_Action test_ActionTable test_ValueTable test_RecipeLoader test_QTable
    COMMENT "Running all tests"
)

# ツール用ターゲット
add_custom_target(create_vtable
    COMMAND ${CMAKE_BINARY_DIR}/build/tools/create_value_table_from_recipe -h
    DEPENDS create_value_table_from_recipe
    COMMENT "Showing create_value_table_from_recipe help"
)

# クリーンターゲット
add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/build
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/test/build
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/test_debug/build
    COMMENT "Cleaning all build directories"
)
