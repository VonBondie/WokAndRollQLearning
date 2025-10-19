#pragma once
#include "ValueTable.h"
#include <string>
#include <vector>

class RecipeLoader {
public:
  RecipeLoader();
  ~RecipeLoader();

  // ファイルからレシピを読み込み
  bool loadFromFile(const std::string &filename);

  // レシピ配列を取得
  const std::vector<Recipe> &getRecipes() const;

  // レシピの数を取得
  unsigned getRecipeCount() const;

  // nの値を取得
  unsigned getN() const;

  // レシピを追加
  void addRecipe(const Recipe &recipe);

  // レシピをクリア
  void clear();

  // レシピの妥当性をチェック
  bool validateRecipe(const Recipe &recipe) const;

  // 全レシピの妥当性をチェック
  bool validateAllRecipes() const;

private:
  std::vector<Recipe> recipes;
  unsigned n;

  // ファイル形式の解析
  bool parseLine(const std::string &line, Recipe &recipe);

  // 材料ベクトルの解析
  bool parseMaterials(const std::string &materials_str,
                    std::vector<unsigned> &materials);

  // 価値の解析
  bool parseValue(const std::string &value_str, unsigned &value);
};
