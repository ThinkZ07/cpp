#pragma once
#include <vector>
#include <random>
#include <algorithm>
#include <map>

class Sensor{
private:
    int id_;    // 传感器ID
    std::vector<double> history_temp_;   // 历史温度数据
    double avg_temp_;   //平均温度
    std::pair<double, double> extreme_temp_;  // 最值温度
public:
    Sensor(int id);
    void record(double value);
    // 外部接口
    const std::vector<double>& history_temp() const { return history_temp_; }
    const double& avg_temp() const { return avg_temp_; }
    const std::pair<double, double>& extreme_temp() const { return extreme_temp_; }
};

class SensorSimulator{
private:
    std::mt19937 rng_;  // 随机数引擎
    std::uniform_real_distribution<double> dist_temp_; // 温度范围
    std::uniform_int_distribution<int> dist_id_;       // ID范围
    std::map<int, Sensor> sensor_;  //传感器
    int sample_count_;
public:
    SensorSimulator(double min_temp = 20.0, double max_temp = 30.0, int min_id = 1, int max_id = 5);
    void read_once();
    void run(int num_samples, int interval_ms = 500);
    void print_stats() const;
};