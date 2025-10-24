#include "CSVWriter.h"
#include <iostream>
#include <iomanip>

CSVWriter::CSVWriter(const std::string& filename) 
    : filename(filename), header_written(false) {
    file.open(filename);
    if (!file.is_open()) {
        std::cerr << "CSVファイルを開けませんでした: " << filename << std::endl;
    } else {
        writeHeader();
    }
}

CSVWriter::~CSVWriter() {
    close();
}

void CSVWriter::writeHeader() {
    if (!file.is_open() || header_written) {
        return;
    }
    
    file << "Episode,Avg_Reward,Max_Reward,Min_Reward,Std_Deviation,"
         << "Learned_Q_Values,Exploration_Rate,Learning_Avg_Reward,Evaluation_Time_ms" 
         << std::endl;
    
    header_written = true;
}

void CSVWriter::writeEvaluationMetrics(unsigned episode, double avg_reward, double max_reward, 
                                      double min_reward, double std_deviation, 
                                      unsigned learned_q_values, double exploration_rate,
                                      double learning_avg_reward, double evaluation_time_ms) {
    if (!file.is_open()) {
        return;
    }
    
    file << episode << ","
         << std::fixed << std::setprecision(4) << avg_reward << ","
         << std::fixed << std::setprecision(4) << max_reward << ","
         << std::fixed << std::setprecision(4) << min_reward << ","
         << std::fixed << std::setprecision(4) << std_deviation << ","
         << learned_q_values << ","
         << std::fixed << std::setprecision(3) << exploration_rate << ","
         << std::fixed << std::setprecision(4) << learning_avg_reward << ","
         << std::fixed << std::setprecision(2) << evaluation_time_ms
         << std::endl;
}

void CSVWriter::close() {
    if (file.is_open()) {
        file.close();
    }
}

bool CSVWriter::isOpen() const {
    return file.is_open();
}
