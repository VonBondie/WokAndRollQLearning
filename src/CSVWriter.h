#ifndef CSVWRITER_H
#define CSVWRITER_H

#include <fstream>
#include <string>

class CSVWriter {
private:
    std::string filename;
    std::ofstream file;
    bool header_written;
    
public:
    CSVWriter(const std::string& filename);
    ~CSVWriter();
    
    // ヘッダーを書き込み
    void writeHeader();
    
    // 評価メトリクスを書き込み
    void writeEvaluationMetrics(unsigned episode, double avg_reward, double max_reward, 
                               double min_reward, double std_deviation, 
                               unsigned learned_q_values, double exploration_rate,
                               double learning_avg_reward, double evaluation_time_ms);
    
    // ファイルを閉じる
    void close();
    
    // ファイルが開いているかチェック
    bool isOpen() const;
};

#endif // CSVWRITER_H
