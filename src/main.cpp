#include "Action.h"
#include "ActionTable.h"
#include "QTable.h"
#include "RecipeLoader.h"
#include "State.h"
#include "ValueTable.h"
#include "CSVWriter.h"
#include "common.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <memory>

#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

class QLearningAgent {
private:
  unsigned n;
  unsigned k_max;
  QTable q_table;
  ActionTable action_table;
  ValueTable value_table;

  // Q学習パラメータ
  double epsilon; // ε-greedy探索率
  double alpha;   // 学習率
  double gamma;   // 割引率

  // 乱数生成器
  std::random_device rd;
  std::mt19937 gen;
  std::uniform_real_distribution<double> dis;
  
  // CSV出力用
  std::unique_ptr<CSVWriter> csv_writer;

public:
  QLearningAgent(unsigned _n, unsigned _k_max, double _epsilon = 0.1,
                 double _alpha = 0.1, double _gamma = 0.9, const bool mode = false,
                 const std::string &filename = "data/test_recipes_6dice.txt")
      : n(_n), k_max(_k_max), q_table(_n, _k_max), action_table(_n),
        value_table(_n), epsilon(_epsilon), alpha(_alpha), gamma(_gamma),
        gen(rd()), dis(0.0, 1.0), csv_writer(nullptr) {

    action_table.initialize();

    // mode = true: load from value table file
    if (mode) {
      if (value_table.loadTable(filename)) {
        std::cout << "ValueTableをファイルから読み込みました: " << filename
                  << std::endl;
      } else {
        std::cout << "VTableファイルの読み込みに失敗しました: " << filename 
                  << std::endl;
        exit(1);
      }
    } else { // mode = false: load from recipe file
      RecipeLoader loader;
      if (loader.loadFromFile(filename)) {
        value_table.createTable(loader.getRecipes());
        std::cout << "ValueTableをレシピファイルから作成しました" << std::endl;
      } else {
        std::cout << "レシピファイルの読み込みに失敗しました" << std::endl;
      }
    }
  }

  // ε-greedy行動選択
  Action selectAction(bool forced_greedy, const State &state, unsigned k) {
    if (forced_greedy) {
      return selectGreedyAction(state, k);
    } else {
      if (dis(gen) < epsilon) {
        return selectRandomAction(state, k);
      } else {
        return selectGreedyAction(state, k);
      }
    }
  }

  // ランダム行動選択
  Action selectRandomAction(const State &state, unsigned /* k */) {
    const auto &actions = action_table.getActions(state.getID());
    if (actions.empty()) {
      // 利用可能な行動がない場合は空の行動を返す
      return Action(n, std::vector<unsigned>(6, 0));
    }

    std::uniform_int_distribution<unsigned> action_dis(0, actions.size() - 1);
    unsigned action_id = actions[action_dis(gen)];
    return Action(n, action_id);
  }

  // 貪欲行動選択
  Action selectGreedyAction(const State &state, unsigned k) {
    auto max_q = q_table.getMaxQ(k, state.getID());
    return Action(n, max_q.first);
  }

  // 報酬計算
  double calculateReward(const State &current_state, const State &next_state) {
    return static_cast<double>(value_table.getValue(next_state.getID())) -
           value_table.getValue(current_state.getID());
  }

  // Q学習更新
  void updateQ(unsigned k, const State &current_state, const Action &action,
               double reward, const State &next_state) {
    double current_q = q_table.v(k, current_state.getID(), action.getID());

    auto max_q = q_table.getMaxQ(k + 1, next_state.getID());
    double max_next_q = max_q.second;

    double new_q =
        current_q + alpha * (reward + gamma * max_next_q - current_q);
    q_table.updateQ(k, current_state.getID(), action.getID(), new_q);
  }

  // エピソード実行
  double runEpisode(bool evaluation_mode = false) {
    // ランダムな初期状態を選択
    std::uniform_int_distribution<unsigned> state_dis(0, H(6, n) - 1);
    State current_state(n, state_dis(gen));

    for (unsigned k = 0; k < k_max; k++) {
      // 行動選択
      Action action = selectAction(evaluation_mode, current_state, k);
      State next_state = current_state.getNextState(action);

      // 報酬計算
      double reward = calculateReward(current_state, next_state);

      // Q値更新
      if(!evaluation_mode) {
        updateQ(k, current_state, action, reward, next_state);
      }

      // 状態更新
      current_state = next_state;
    }

    return value_table.getValue(current_state.getID());
  }

  // CSV出力を有効化
  void enableCSVOutput(const std::string& filename) {
    csv_writer = std::make_unique<CSVWriter>(filename);
    if (csv_writer->isOpen()) {
      std::cout << "CSV出力を有効化しました: " << filename << std::endl;
    } else {
      std::cout << "CSVファイルの作成に失敗しました: " << filename << std::endl;
      csv_writer.reset();
    }
  }

  // 学習実行
  void train(unsigned num_episodes, bool save_progress = true) {
    std::cout << "Q学習を開始します..." << std::endl;
    std::cout << "パラメータ: n=" << n << ", k_max=" << k_max
              << ", ε=" << epsilon << ", α=" << alpha << ", γ=" << gamma
              << std::endl;
    std::cout << "エピソード数: " << num_episodes << std::endl;
    std::cout << "評価間隔: 500エピソードごと" << std::endl;
    std::cout << "評価エピソード数: 100回" << std::endl;

    auto start_time = std::chrono::high_resolution_clock::now();

    // std::vector<double> episode_rewards;
    double total_reward = 0.0;

    for (unsigned episode = 0; episode < num_episodes; ++episode) {
      double reward = runEpisode();
      total_reward += reward;
      // episode_rewards.push_back(reward);

      // 500エピソードごとに評価を実行
      if ((episode + 1) % 500 == 0) {
        auto eval_start = std::chrono::high_resolution_clock::now();

        std::cout << "\n=== エピソード " << (episode + 1)
                  << " での評価 ===" << std::endl;

        // 詳細な評価メトリクスを計算
        EvaluationMetrics metrics = evaluatePolicyDetailed(100);

        auto eval_end = std::chrono::high_resolution_clock::now();
        auto eval_duration =
            std::chrono::duration_cast<std::chrono::milliseconds>(eval_end -
                                                                  eval_start);

        // メトリクス出力
        std::cout << "学習進捗:" << std::endl;
        std::cout << "  学習エピソード数: " << (episode + 1) << std::endl;
        std::cout << "  学習平均報酬: " << std::fixed << std::setprecision(4)
                  << (total_reward / (episode + 1)) << std::endl;

        std::cout << "評価結果 (100エピソード):" << std::endl;
        std::cout << "  平均報酬: " << std::fixed << std::setprecision(4)
                  << metrics.avg_reward << std::endl;
        std::cout << "  最大報酬: " << std::fixed << std::setprecision(4)
                  << metrics.max_reward << std::endl;
        std::cout << "  最小報酬: " << std::fixed << std::setprecision(4)
                  << metrics.min_reward << std::endl;
        std::cout << "  標準偏差: " << std::fixed << std::setprecision(4)
                  << metrics.std_deviation << std::endl;
        std::cout << "  学習済みQ値数: " << metrics.learned_q_values
                  << std::endl;
        std::cout << "  探索率: " << std::fixed << std::setprecision(3)
                  << epsilon << std::endl;
        std::cout << "  評価時間: " << eval_duration.count() << "ms"
                  << std::endl;

        // CSVにメトリクスを書き込み
        if (csv_writer) {
          csv_writer->writeEvaluationMetrics(
              episode + 1,                    // エピソード数
              metrics.avg_reward,             // 評価平均報酬
              metrics.max_reward,             // 評価最大報酬
              metrics.min_reward,             // 評価最小報酬
              metrics.std_deviation,          // 評価標準偏差
              metrics.learned_q_values,       // 学習済みQ値数
              epsilon,                        // 探索率
              total_reward / (episode + 1),   // 学習平均報酬
              eval_duration.count()           // 評価時間(ms)
          );
        }

        // 進捗保存
        if (save_progress) {
          std::string filename =
              "output/qtable_progress_" + std::to_string(episode + 1) + ".txt";
          q_table.saveTable(filename);
          std::cout << "進捗を保存しました: " << filename << std::endl;
        }

        std::cout << "===========================================" << std::endl;
      }
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration =
        std::chrono::duration_cast<std::chrono::seconds>(end_time - start_time);

    std::cout << "\n学習完了!" << std::endl;
    std::cout << "総学習時間: " << duration.count() << "秒" << std::endl;
    std::cout << "最終平均報酬: " << std::fixed << std::setprecision(4)
              << (total_reward / num_episodes) << std::endl;
  }

  // 学習済みポリシーでエピソード実行（ε=0）
  double evaluatePolicy(unsigned num_episodes = 100) {
    double original_epsilon = epsilon;
    epsilon = 0.0; // 貪欲行動のみ

    double total_reward = 0.0;
    for (unsigned i = 0; i < num_episodes; ++i) {
      total_reward += runEpisode(true);
    }

    epsilon = original_epsilon; // 元の値に戻す

    return total_reward / num_episodes;
  }

  // 詳細な評価メトリクスを計算
  struct EvaluationMetrics {
    double avg_reward;
    double max_reward;
    double min_reward;
    double std_deviation;
    unsigned learned_q_values;
    double exploration_rate;
  };

  EvaluationMetrics evaluatePolicyDetailed(unsigned num_episodes = 100) {
    double original_epsilon = epsilon;
    epsilon = 0.0; // 貪欲行動のみ

    std::vector<double> rewards;
    rewards.reserve(num_episodes);

    for (unsigned i = 0; i < num_episodes; ++i) {
      rewards.push_back(runEpisode());
    }

    epsilon = original_epsilon; // 元の値に戻す

    // 統計計算
    double total_reward = std::accumulate(rewards.begin(), rewards.end(), 0.0);
    double avg_reward = total_reward / num_episodes;

    auto minmax = std::minmax_element(rewards.begin(), rewards.end());
    double min_reward = *minmax.first;
    double max_reward = *minmax.second;

    // 標準偏差計算
    double variance = 0.0;
    for (double reward : rewards) {
      variance += (reward - avg_reward) * (reward - avg_reward);
    }
    double std_deviation = std::sqrt(variance / num_episodes);

    // 学習されたQ値の数を計算
    unsigned learned_q_values = 0;
    for (unsigned k = 0; k < k_max; ++k) {
      for (unsigned s = 0; s < H(6, n); ++s) {
        auto actions = action_table.getActions(s);
        for (unsigned a : actions) {
          if (q_table.getLearningTime(k, s, a) > 0) {
            learned_q_values++;
          }
        }
      }
    }

    return {avg_reward,    max_reward,       min_reward,
            std_deviation, learned_q_values, epsilon};
  }

  // QTableを保存
  void saveQTable(const std::string &filename) {
    if (q_table.saveTable(filename)) {
      std::cout << "QTableを保存しました: " << filename << std::endl;
    } else {
      std::cout << "QTableの保存に失敗しました" << std::endl;
    }
  }

  // QTableを読み込み
  void loadQTable(const std::string &filename) {
    if (q_table.loadTable(filename)) {
      std::cout << "QTableを読み込みました: " << filename << std::endl;
    } else {
      std::cout << "QTableの読み込みに失敗しました" << std::endl;
    }
  }

  // 統計情報表示
  void printStatistics() {
    std::cout << "\n=== Q学習統計情報 ===" << std::endl;
    std::cout << "状態数: " << H(6, n) << std::endl;

    unsigned total_q_values = 0;
    for (unsigned k = 0; k < k_max; ++k) {
      unsigned total_q_values_in_k = 0;
      for (unsigned s = 0; s < H(6, n); ++s) {
        auto actions = action_table.getActions(s);
        total_q_values_in_k += actions.size();
      }
      total_q_values += total_q_values_in_k;
    }

    std::cout << "Q値の総数: " << total_q_values << std::endl;

    // 学習されたQ値の統計
    double total_q = 0.0;
    unsigned count = 0;
    double max_q = -std::numeric_limits<double>::infinity();
    double min_q = std::numeric_limits<double>::infinity();

    for (unsigned k = 0; k <= k_max; ++k) {
      for (unsigned s = 0; s < H(6, n); ++s) {
        auto actions = action_table.getActions(s);
        for (unsigned a : actions) {
          double q_val = q_table.v(k, s, a);
          if (q_val != 0.0) {
            total_q += q_val;
            count++;
            max_q = std::max(max_q, q_val);
            min_q = std::min(min_q, q_val);
          }
        }
      }
    }

    if (count > 0) {
      std::cout << "学習されたQ値数: " << count << std::endl;
      std::cout << "平均Q値: " << std::fixed << std::setprecision(4)
                << (total_q / count) << std::endl;
      std::cout << "最大Q値: " << std::fixed << std::setprecision(4) << max_q
                << std::endl;
      std::cout << "最小Q値: " << std::fixed << std::setprecision(4) << min_q
                << std::endl;
    }
  }
};

void printUsage(const char *program_name) {
  std::cout << "使用方法: " << program_name << " [オプション]" << std::endl;
  std::cout << "オプション:" << std::endl;
  std::cout << "  -n <数値>           ダイス数 (デフォルト: 6)" << std::endl;
  std::cout << "  -k <数値>           最大振り直し回数 (デフォルト: 2)"
            << std::endl;
  std::cout << "  -e <数値>           探索率ε (デフォルト: 0.1)" << std::endl;
  std::cout << "  -a <数値>           学習率α (デフォルト: 0.1)" << std::endl;
  std::cout << "  -g <数値>           割引率γ (デフォルト: 0.0)" << std::endl;
  std::cout << "  -ep <数値>          学習エピソード数 (デフォルト: 10000)"
            << std::endl;
  std::cout << "  -r <ファイル>       レシピファイル (デフォルト: "
               "data/test_recipes_6dice.txt)"
            << std::endl;
  std::cout << "  -v <ファイル>       VTableファイル (デフォルト: "
               "data/value_table_6dice.txt)"
            << std::endl;
  std::cout << "  -m <1-4>            初期化方法 (1:レシピ, 2:VTable, "
               "3:レシピ指定, 4:VTable指定)"
            << std::endl;
  std::cout << "  -csv <ファイル>     評価メトリクスCSV出力ファイル (デフォルト: "
               "evaluation_metrics.csv)"
            << std::endl;
  std::cout << "  -h                  このヘルプを表示" << std::endl;
  std::cout << std::endl;
  std::cout << "例:" << std::endl;
  std::cout << "  " << program_name << " -e 0.2 -a 0.05 -g 0.9 -ep 5000"
            << std::endl;
  std::cout << "  " << program_name << " -m 2 -v my_vtable.txt" << std::endl;
}

int main(int argc, char *argv[]) {
  std::cout << "=== Wok And Roll Q学習システム ===" << std::endl;

  // デフォルトパラメータ設定
  unsigned n = 6;                // ダイス数
  unsigned k_max = 2;            // 最大振り直し回数
  double epsilon = 0.8;          // 探索率
  double alpha = 0.1;            // 学習率
  double gamma = 0.3;            // 割引率
  unsigned num_episodes = 10000; // 学習エピソード数
  std::string recipe_file = "data/test_recipes_6dice.txt";
  std::string vtable_file = "data/value_table_6dice.txt";
  std::string csv_file = "evaluation_metrics.csv";
  int init_method =
      1; // 初期化方法 (1:レシピ, 2:VTable, 3:レシピ指定, 4:VTable指定)

  // コマンドライン引数の解析
  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];

    if (arg == "-h" || arg == "--help") {
      printUsage(argv[0]);
      return 0;
    } else if (arg == "-n" && i + 1 < argc) {
      n = std::stoul(argv[++i]);
    } else if (arg == "-k" && i + 1 < argc) {
      k_max = std::stoul(argv[++i]);
    } else if (arg == "-e" && i + 1 < argc) {
      epsilon = std::stod(argv[++i]);
    } else if (arg == "-a" && i + 1 < argc) {
      alpha = std::stod(argv[++i]);
    } else if (arg == "-g" && i + 1 < argc) {
      gamma = std::stod(argv[++i]);
    } else if (arg == "-ep" && i + 1 < argc) {
      num_episodes = std::stoul(argv[++i]);
    } else if (arg == "-r" && i + 1 < argc) {
      recipe_file = argv[++i];
      init_method = 3; // レシピファイル指定
    } else if (arg == "-v" && i + 1 < argc) {
      vtable_file = argv[++i];
      init_method = 2; // VTableファイル指定
    } else if (arg == "-m" && i + 1 < argc) {
      init_method = std::stoi(argv[++i]);
    } else if (arg == "-csv" && i + 1 < argc) {
      csv_file = argv[++i];
    } else {
      std::cerr << "不明なオプション: " << arg << std::endl;
      printUsage(argv[0]);
      return 1;
    }
  }

  // パラメータの表示
  std::cout << "\n=== 学習パラメータ ===" << std::endl;
  std::cout << "ダイス数 (n): " << n << std::endl;
  std::cout << "最大振り直し回数 (k_max): " << k_max << std::endl;
  std::cout << "探索率 (ε): " << epsilon << std::endl;
  std::cout << "学習率 (α): " << alpha << std::endl;
  std::cout << "割引率 (γ): " << gamma << std::endl;
  std::cout << "学習エピソード数: " << num_episodes << std::endl;
  std::cout << "初期化方法: " << init_method << std::endl;
  std::cout << "CSV出力ファイル: " << csv_file << std::endl;

  // 初期化方法の選択
  int choice = init_method; // コマンドライン引数で指定された方法を使用

  if (argc == 1) {
    // コマンドライン引数がない場合は対話的に選択
    std::cout << "\n初期化方法を選択してください:" << std::endl;
    std::cout << "1. レシピファイルから初期化 (デフォルト)" << std::endl;
    std::cout << "2. VTableファイルから初期化" << std::endl;
    std::cout << "3. レシピファイルを指定して初期化" << std::endl;
    std::cout << "4. VTableファイルを指定して初期化" << std::endl;
    std::cout << "選択 (1-4, デフォルト: 1): ";
    std::cin >> choice;
  } else {
    std::cout << "\n初期化方法: " << choice << " (コマンドライン引数で指定)"
              << std::endl;
  }

  QLearningAgent *agent = nullptr;

  switch (choice) {
  case 1: {  // Load from default recipe file.
    agent = new QLearningAgent(n, k_max, epsilon, alpha, gamma, false, recipe_file);
    break;
  }
  case 2: {  // Load from default vtable file.
    agent = new QLearningAgent(n, k_max, epsilon, alpha, gamma, true, vtable_file);
    break;
  }
  case 3: {  // Load from specified recipe file.
    if (argc == 1) {
      // 対話モードの場合はファイル名を入力
      std::cout << "レシピファイル名を入力してください: ";
      std::cin >> recipe_file;
    }
    agent = new QLearningAgent(n, k_max, epsilon, alpha, gamma, false, recipe_file);
    break;
  }
  case 4: { // Load from specified vtable file.
    // VTableファイルを指定して初期化
    if (argc == 1) {
      // 対話モードの場合はファイル名を入力
      std::cout << "VTableファイル名を入力してください: ";
      std::cin >> vtable_file;
    }
    agent = new QLearningAgent(n, k_max, epsilon, alpha, gamma, false, vtable_file);
    break;
  }
  default: {
    std::cout << "無効な選択です。デフォルトを使用します。" << std::endl;
    agent = new QLearningAgent(n, k_max, epsilon, alpha, gamma);
    break;
  }
  }

  if (!agent) {
    std::cerr << "エージェントの初期化に失敗しました。" << std::endl;
    return 1;
  }

  // CSV出力を有効化
  agent->enableCSVOutput(csv_file);

  // 学習実行
  std::cout << "\n=== 学習開始 ===" << std::endl;
  agent->train(num_episodes);

  // 学習済みポリシー評価
  std::cout << "\n学習済みポリシーを評価中..." << std::endl;
  double avg_reward = agent->evaluatePolicy(1000);
  std::cout << "評価結果 (1000エピソード平均): " << std::fixed
            << std::setprecision(4) << avg_reward << std::endl;

  // 統計情報表示
  agent->printStatistics();

  // QTable保存
  agent->saveQTable("learned_qtable.txt");

  // メモリ解放
  delete agent;

  std::cout << "\n=== プログラム終了 ===" << std::endl;

  return 0;
}