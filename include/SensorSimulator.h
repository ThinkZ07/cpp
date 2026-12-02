#pragma once
#include <vector>
#include <random>
#include <map>

class SensorSimulator
{
private:
    std::map<int, std::vector<double>> history_temp_;   // 历史温度数据
    std::mt19937 rng_;              // 随机数引擎
    std::uniform_real_distribution<double> dist_temp_; // 温度范围
    std::uniform_int_distribution<int> dist_id_;       // ID范围
    int sample_count_;
public:
    SensorSimulator(double min_temp = 20.0, double max_temp = 30.0, int min_id = 1, int max_id = 5);
    void read_once();
    void run(int num_samples, int interval_ms = 500);
    void print_stats() const;
};