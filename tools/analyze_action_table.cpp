#include "../src/Action.h"
#include "../src/ActionTable.h"
#include "../src/State.h"
#include "../src/common.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <map>
#include <set>
#include <climits>
#include <limits>
#include <numeric>
#include <random>

class ActionTableAnalyzer {
private:
    unsigned n;
    ActionTable action_table;

public:
    ActionTableAnalyzer(unsigned _n) : n(_n), action_table(_n) {}

    void analyzeActionTable() {
        std::cout << "=== ActionTable詳細分析 ===" << std::endl;
        std::cout << "ダイス数 (n): " << n << std::endl;
        std::cout << "状態数: " << H(6, n) << std::endl;
        
        // 各状態の行動数を分析
        std::map<unsigned, unsigned> action_count_distribution;
        unsigned total_actions = 0;
        unsigned states_with_actions = 0;
        
        for (unsigned s = 0; s < H(6, n); ++s) {
            auto actions = action_table.getActions(s);
            unsigned action_count = actions.size();
            
            if (action_count > 0) {
                states_with_actions++;
                total_actions += action_count;
                action_count_distribution[action_count]++;
            }
        }
        
        std::cout << "\n行動数分布:" << std::endl;
        for (const auto& pair : action_count_distribution) {
            std::cout << "  " << pair.first << " 行動: " << pair.second << " 状態" << std::endl;
        }
        
        std::cout << "\n統計情報:" << std::endl;
        std::cout << "  行動を持つ状態数: " << states_with_actions << std::endl;
        std::cout << "  総行動数: " << total_actions << std::endl;
        std::cout << "  平均行動数/状態: " << std::fixed << std::setprecision(2) 
                  << (static_cast<double>(total_actions) / states_with_actions) << std::endl;
    }

    void analyzeSpecificStates() {
        std::cout << "\n=== 特定状態の詳細分析 ===" << std::endl;
        
        // いくつかの状態を詳しく分析
        std::vector<unsigned> sample_states = {0, 1, 2, 10, 50, 100, 200, 300, 400, H(6, n)-1};
        
        for (unsigned s : sample_states) {
            if (s >= H(6, n)) continue;
            
            std::cout << "\n状態 " << s << ":" << std::endl;
            State state(n, s);
            auto state_vector = state.getVector();
            
            std::cout << "  状態ベクトル: [";
            for (size_t i = 0; i < state_vector.size(); ++i) {
                std::cout << state_vector[i];
                if (i < state_vector.size() - 1) std::cout << ", ";
            }
            std::cout << "]" << std::endl;
            
            auto actions = action_table.getActions(s);
            std::cout << "  利用可能行動数: " << actions.size() << std::endl;
            
            // 最初の10個の行動を表示
            for (size_t i = 0; i < std::min(actions.size(), size_t(10)); ++i) {
                Action action(n, actions[i]);
                auto action_vector = action.getVector();
                std::cout << "    行動 " << actions[i] << ": [";
                for (size_t j = 0; j < action_vector.size(); ++j) {
                    std::cout << action_vector[j];
                    if (j < action_vector.size() - 1) std::cout << ", ";
                }
                std::cout << "]" << std::endl;
            }
            
            if (actions.size() > 10) {
                std::cout << "    ... 他 " << (actions.size() - 10) << " 行動" << std::endl;
            }
        }
    }

    void analyzeActionGeneration() {
        std::cout << "\n=== 行動生成ロジック分析 ===" << std::endl;
        
        // 状態0を例に、どのような行動が生成されるかを分析
        unsigned test_state = 0;
        State state(n, test_state);
        auto state_vector = state.getVector();
        
        std::cout << "テスト状態 " << test_state << ": [";
        for (size_t i = 0; i < state_vector.size(); ++i) {
            std::cout << state_vector[i];
            if (i < state_vector.size() - 1) std::cout << ", ";
        }
        std::cout << "]" << std::endl;
        
        std::cout << "\n有効な行動候補:" << std::endl;
        unsigned valid_count = 0;
        
        // 全ての可能な行動IDをチェック
        for (unsigned action_id = 0; action_id < H(6, n); ++action_id) {
            try {
                Action action(n, action_id);
                auto action_vector = action.getVector();
                
                // 手動で有効性をチェック
                bool is_valid = true;
                
                // 行動ベクトルの合計がn以下かチェック
                unsigned action_sum = std::accumulate(action_vector.begin(), action_vector.end(), 0);
                if (action_sum > n) {
                    is_valid = false;
                }
                
                // 各次元で状態の値が行動の値以上かチェック
                if (is_valid) {
                    for (size_t i = 0; i < 6; ++i) {
                        if (state_vector[i] < action_vector[i]) {
                            is_valid = false;
                            break;
                        }
                    }
                }
                
                if (is_valid) {
                    valid_count++;
                    std::cout << "  行動 " << action_id << ": [";
                    for (size_t i = 0; i < action_vector.size(); ++i) {
                        std::cout << action_vector[i];
                        if (i < action_vector.size() - 1) std::cout << ", ";
                    }
                    std::cout << "] (合計: " << action_sum << ")" << std::endl;
                }
            } catch (const std::exception&) {
                // 無効な行動IDはスキップ
                continue;
            }
        }
        
        std::cout << "\n有効な行動数: " << valid_count << std::endl;
        
        // ActionTableの結果と比較
        auto table_actions = action_table.getActions(test_state);
        std::cout << "ActionTableの結果: " << table_actions.size() << " 行動" << std::endl;
        
        if (valid_count != table_actions.size()) {
            std::cout << "警告: 手動チェックとActionTableの結果が一致しません！" << std::endl;
        }
    }

    void runFullAnalysis() {
        std::cout << "ActionTable分析を開始します..." << std::endl;
        std::cout << "===========================================" << std::endl;
        
        analyzeActionTable();
        analyzeSpecificStates();
        analyzeActionGeneration();
        
        std::cout << "\n===========================================" << std::endl;
        std::cout << "ActionTable分析完了" << std::endl;
    }
};

void printUsage(const char* program_name) {
    std::cout << "使用方法: " << program_name << " [オプション]" << std::endl;
    std::cout << "オプション:" << std::endl;
    std::cout << "  -n <数値>           ダイス数 (デフォルト: 6)" << std::endl;
    std::cout << "  -h                  このヘルプを表示" << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "=== ActionTable分析プログラム ===" << std::endl;
    
    // デフォルトパラメータ
    unsigned n = 6;
    
    // コマンドライン引数の解析
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "-n" && i + 1 < argc) {
            n = std::stoul(argv[++i]);
        } else {
            std::cerr << "不明なオプション: " << arg << std::endl;
            printUsage(argv[0]);
            return 1;
        }
    }
    
    try {
        ActionTableAnalyzer analyzer(n);
        analyzer.runFullAnalysis();
    } catch (const std::exception& e) {
        std::cerr << "エラー: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
