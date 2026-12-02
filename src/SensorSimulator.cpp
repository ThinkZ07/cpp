#include "SensorSimulator.h"
#include "utils.h"
#include <algorithm>
#include <numeric>
#include <iostream>
#include <random>
#include <chrono>
#include <thread>
#include <iomanip>
#include <sstream>
#include <string>
#include <filesystem>
#include <fstream>

Sensor::Sensor(int id) : id_(id), avg_temp_(0), extreme_temp_({0, 0}){ history_temp_.reserve(100); }

void Sensor::record(double value){
        double sum = avg_temp_ * history_temp_.size();
        double mn = history_temp_.empty() ? value : extreme_temp_.first;
        double mx = history_temp_.empty() ? value : extreme_temp_.second; 
        sum += value; mn = std::min(mn, value); mx = std::max(mx, value); 
        history_temp_.push_back(value);
        avg_temp_ = sum / history_temp_.size();
        extreme_temp_ = {mn, mx};
}

SensorSimulator::SensorSimulator(double min_temp, double max_temp, int min_id, int max_id) : 
    rng_(std::random_device{}()), dist_temp_(min_temp, max_temp), dist_id_(min_id, max_id),
    sample_count_(0){}

void SensorSimulator::read_once(){
    double temp = dist_temp_(rng_);
    int id = dist_id_(rng_);
    //随机数日志
    std::string ts = format_time(std::chrono::system_clock::now());
    //终端输出
    std::cout << "[" << ts << "] "
              << "传感器ID: " << std::setw(3) << id
              << " 温度: " << std::fixed << std::setprecision(2) << temp
              << "℃" << std::defaultfloat << std::setprecision(6) <<std::endl;
    //文件输出
    std::filesystem::path p;
    if(ts != "[时间转换失败]")
        p = std::filesystem::path("log") / ts.substr(0, 10) / "sensor_log.txt";
    else
        p = std::filesystem::path("log") / "unclassified" / "sensor_log.txt";
    std::error_code ec;
    std::filesystem::create_directories(p.parent_path(), ec);
    if(ec){
        std::cerr << "无法创建目录: " << ec.message() << std::endl;
    }
    std::ofstream fout(p, std::ios::app);
    fout << "[" << ts << "] "
         << "传感器ID: " << std::setw(3) << id
         << " 温度: " << std::fixed << std::setprecision(2) << temp
         << "℃" << std::defaultfloat << std::setprecision(6) <<std::endl;
    sensor_.try_emplace(id, id).first->second.record(temp);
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
    if (sensor_.empty()) {
        std::cout << "无数据" << std::endl;
        return;
    }
    for(const auto& [id, sensor] : sensor_){
        if(sensor.history_temp().empty()) continue;
        std::cout << "\n传感器ID:" << id;
        std::cout << " 温度: ";
        for(size_t i = 0; i < sensor.history_temp().size(); i++){
            if(i){
                std::cout << " -> ";
            }
            std::cout << std::fixed << std::setprecision(2) << sensor.history_temp()[i];
        }
        std::cout << "\n平均温度:" << sensor.avg_temp()
                  << " 最小温度:" << sensor.extreme_temp().first
                  << " 最大温度:" << sensor.extreme_temp().second
                  << std::defaultfloat << std::setprecision(6) << std::endl;
    }
    std::cout << "\n总采样轮数:" << sample_count_ << std::endl;
}