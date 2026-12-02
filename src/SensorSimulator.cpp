#include "SensorSimulator.h"
#include <algorithm>
#include <numeric>
#include <iostream>
#include <random>
#include <chrono>
#include <thread>
#include <iomanip>
#include <sstream>
#include <string>

static std::string format_time(std::chrono::system_clock::time_point tp) {
    // 拆成 秒 和 毫秒 两部分
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(tp.time_since_epoch()) % 1000;
    std::time_t t = std::chrono::system_clock::to_time_t(tp);
    std::tm tm_buf{};
    #ifdef _WIN32
        if(localtime_s(&tm_buf, &t) != 0) return "[时间转换失败]";
    #else
        if(localtime_r(&t, &tm_buf) == nullptr) return "[时间转换失败]";
    #endif
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S")
        << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

SensorSimulator::SensorSimulator(double min_temp, double max_temp, int min_id, int max_id) : 
    rng_(std::random_device{}()), dist_temp_(min_temp, max_temp), dist_id_(min_id, max_id),
    sample_count_(0){}

void SensorSimulator::read_once(){
    double temp = dist_temp_(rng_);
    int id = dist_id_(rng_);
    //随机数日志
    std::string ts = format_time(std::chrono::system_clock::now());
    std::cout << "[" << ts << "] "
              << "传感器ID: " << std::setw(3) << id
              << " 温度: " << std::fixed << std::setprecision(2) << temp
              << "℃" << std::defaultfloat << std::setprecision(6) <<std::endl;
    history_temp_[id].push_back(temp);
    sample_count_++;
}

void SensorSimulator::run(int num_samples, int interval_ms){
    auto next = std::chrono::system_clock::now();
    for (int i = 0; i < num_samples; ++i) {
        read_once();
        next += std::chrono::milliseconds(interval_ms);
        std::this_thread::sleep_until(next);
    }
}

void SensorSimulator::print_stats() const{
    if (history_temp_.empty()) {
        std::cout << "无数据" << std::endl;
        return;
    }
    for(const auto& [id, vec] : history_temp_){
        if(vec.empty()) continue;
        std::cout << "\n传感器ID:" << id;
        std::cout << " 温度: ";
        for(int i = 0; i < vec.size(); i++){
            if(i) std::cout << " -> ";
            std::cout << std::fixed << std::setprecision(2) << vec[i];
        }
        std::cout << "\n平均温度:" << std::accumulate(vec.begin(), vec.end(), 0.0) / vec.size()
                  << " 最大温度:" << *std::max_element(vec.begin(), vec.end())
                  << " 最小温度:" << *std::min_element(vec.begin(), vec.end()) 
                  << std::defaultfloat << std::setprecision(6) << std::endl;
    }
    std::cout << "\n总采样轮数:" << sample_count_ << std::endl;
}