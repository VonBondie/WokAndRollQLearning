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

set(TEST_SOURCES
    test/test_all.cpp
    test/test_Action.cpp
    test/test_ActionTable.cpp
    test/test_IDVectorConverter.cpp
    test/test_QTable.cpp
    test/test_RecipeLoader.cpp
    test/test_State.cpp
    test/test_ValueTable.cpp
)

# メインアプリケーション
add_executable(WokAndRollQLearning src/main.cpp ${MAIN_SOURCES})

# テスト用ライブラリ
add_library(test_lib ${MAIN_SOURCES})

# 一括テスト用実行ファイル
add_executable(test_all ${TEST_SOURCES})
target_link_libraries(test_all test_lib GTest::gtest GTest::gtest_main)

# ツール用実行ファイル
add_executable(create_value_table_from_recipe tools/create_value_table_from_recipe.cpp)
target_link_libraries(create_value_table_from_recipe test_lib)

add_executable(debug_qtable tools/debug_qtable.cpp)
target_link_libraries(debug_qtable test_lib)

add_executable(analyze_action_table tools/analyze_action_table.cpp)
target_link_libraries(analyze_action_table test_lib)

# ビルドディレクトリを設定
set_target_properties(WokAndRollQLearning PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set_target_properties(test_all PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

set_target_properties(create_value_table_from_recipe PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/tools)
# set_target_properties(debug_qtable PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/tools)
# set_target_properties(analyze_action_table PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/tools)

