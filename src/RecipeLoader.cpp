#include "RecipeLoader.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>

RecipeLoader::RecipeLoader() : n(0) {
  // コンストラクタ
}

RecipeLoader::~RecipeLoader() { recipes.clear(); }

bool RecipeLoader::loadFromFile(const std::string &filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
  return false;
  }

  recipes.clear();
  std::string line;
  unsigned line_number = 0;
  bool n_loaded = false;

  while (std::getline(file, line)) {
  line_number++;

  // 空行やコメント行をスキップ
  if (line.empty() || line[0] == '#') {
    continue;
  }

  // 最初の有効な行でnの値を読み込む（数値のみ）
  if (!n_loaded) {
    // 行全体が数値かどうかをチェック
    bool is_number = true;
    for (char c : line) {
      if (!std::isdigit(c)) {
        is_number = false;
        break;
      }
    }

    if (is_number && !line.empty()) {
      try {
        n = std::stoul(line);
        n_loaded = true;
        continue;
      } catch (const std::exception &) {
        // nの値の読み込みに失敗した場合は、その行をレシピとして解析を試行
      }
    }
  }

  Recipe recipe;
  if (parseLine(line, recipe)) {
    if (validateRecipe(recipe)) {
      recipes.push_back(recipe);
    } else {
      // 無効なレシピはスキップ
      continue;
    }
  } else {
    // パースに失敗した行はスキップ
    continue;
  }
  }

  file.close();
  return !recipes.empty();
}

const std::vector<Recipe> &RecipeLoader::getRecipes() const { return recipes; }

unsigned RecipeLoader::getRecipeCount() const { return recipes.size(); }

unsigned RecipeLoader::getN() const { return n; }

void RecipeLoader::addRecipe(const Recipe &recipe) {
  if (validateRecipe(recipe)) {
  recipes.push_back(recipe);
  }
}

void RecipeLoader::clear() {
  recipes.clear();
  n = 0;
}

bool RecipeLoader::validateRecipe(const Recipe &recipe) const {
  const std::vector<unsigned> &materials = recipe.first;
  unsigned value = recipe.second;

  // 材料ベクトルのサイズが6であることを確認
  if (materials.size() != 6) {
  return false;
  }

  // 材料の合計が0より大きいことを確認（少なくとも1つの材料が必要）
  unsigned total_materials = 0;
  for (unsigned material : materials) {
  total_materials += material;
  }

  if (total_materials == 0) {
  return false;
  }

  // 価値が0より大きいことを確認
  if (value == 0) {
  return false;
  }

  return true;
}

bool RecipeLoader::validateAllRecipes() const {
  for (const auto &recipe : recipes) {
  if (!validateRecipe(recipe)) {
    return false;
  }
  }
  return true;
}

bool RecipeLoader::parseLine(const std::string &line, Recipe &recipe) {
  // ファイル形式: "materials:value" または "m1,m2,m3,m4,m5,m6:value"
  // 例: "1,0,0,0,0,0:10" または "1,0,0,0,0,0:10 # 材料1を1個使って価値10"

  // コメント部分を除去
  std::string clean_line = line;
  size_t comment_pos = line.find('#');
  if (comment_pos != std::string::npos) {
  clean_line = line.substr(0, comment_pos);
  }

  // コロンで分割
  size_t colon_pos = clean_line.find(':');
  if (colon_pos == std::string::npos) {
  return false;
  }

  std::string materials_str = clean_line.substr(0, colon_pos);
  std::string value_str = clean_line.substr(colon_pos + 1);

  // 前後の空白を除去
  materials_str.erase(0, materials_str.find_first_not_of(" \t"));
  materials_str.erase(materials_str.find_last_not_of(" \t") + 1);
  value_str.erase(0, value_str.find_first_not_of(" \t"));
  value_str.erase(value_str.find_last_not_of(" \t") + 1);

  // 材料ベクトルを解析
  std::vector<unsigned> materials;
  if (!parseMaterials(materials_str, materials)) {
  return false;
  }

  // 価値を解析
  unsigned value;
  if (!parseValue(value_str, value)) {
  return false;
  }

  recipe = {materials, value};
  return true;
}

bool RecipeLoader::parseMaterials(const std::string &materials_str,
                                std::vector<unsigned> &materials) {
  materials.clear();

  std::stringstream ss(materials_str);
  std::string item;

  while (std::getline(ss, item, ',')) {
  // 前後の空白を除去
  item.erase(0, item.find_first_not_of(" \t"));
  item.erase(item.find_last_not_of(" \t") + 1);

  try {
    unsigned material = std::stoul(item);
    materials.push_back(material);
  } catch (const std::exception &) {
    return false;
  }
  }

  // 材料の数が6であることを確認
  return materials.size() == 6;
}

bool RecipeLoader::parseValue(const std::string &value_str, unsigned &value) {
  try {
  value = std::stoul(value_str);
  return true;
  } catch (const std::exception &) {
  return false;
  }
}
