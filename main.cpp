#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>
#include <algorithm>
#include <string>
#include <functional>
#include <map>

#include "intro.hpp"   
#include "merge.hpp"   
#include "quick.hpp"   


bool verify_sort(const std::vector<int>& vec) {
    for (size_t i = 1; i < vec.size(); ++i) {
        if (vec[i] < vec[i - 1]) return false;
    }
    return true;
}

std::vector<int> generate_array(int size, const std::string& type, double percent = 0.0) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(1, size * 10);

    std::vector<int> vec(size);
    for (int& x : vec) x = dist(gen);

    if (type == "partial") {
        int sorted_count = static_cast<int>(size * (percent / 100.0));
        std::sort(vec.begin(), vec.begin() + sorted_count);
    } else if (type == "reverse") {
        std::sort(vec.rbegin(), vec.rend());
    }
    return vec;
}

struct Scenario {
    std::string name;
    std::string type;
    double percent;
};

struct Algorithm {
    std::string name;
    std::function<void(std::vector<int>&)> func;
};

int main() {
    const std::vector<int> SIZES = {10000, 50000, 100000, 500000, 1000000};
    
    const std::vector<Scenario> SCENARIOS = {
        {"Losowe", "random", 0.0},
        {"25_procent", "partial", 25.0},
        {"50_procent", "partial", 50.0},
        {"75_procent", "partial", 75.0},
        {"95_procent", "partial", 95.0},
        {"99_procent", "partial", 99.0},
        {"99_7_procent", "partial", 99.7},
        {"Odwrotne", "reverse", 0.0}
    };

    std::vector<Algorithm> algorithms = {
        {"Introsort", [](std::vector<int>& arr) { intro_sort(arr.data(), 0, arr.size()-1); }},
        {"Mergesort", [](std::vector<int>& arr) { mergeSort(arr, std::less<int>()); }},
        {"Quicksort", [](std::vector<int>& arr) { quick_sort(arr.data(), 0, arr.size()-1); }}
    };

    // global result map: results[size][scenario_name][algo_name] = avg_time
    std::map<int, std::map<std::string, std::map<std::string, double>>> results;

    std::cout << "RUNNING TESTS\n";

    for (int size : SIZES) {
        const int num_tries = 100;
        std::cout << "Size: " << size << "\n";

        for (const auto& scen : SCENARIOS) {
            std::map<std::string, double> times_sum;

            for (int i = 0; i < num_tries; ++i) {
                auto base_arr = generate_array(size, scen.type, scen.percent);

                for (const auto& algo : algorithms) {

                    auto arr_copy = base_arr;
                    auto start = std::chrono::high_resolution_clock::now();
                    algo.func(arr_copy);
                    auto end = std::chrono::high_resolution_clock::now();
                    
                    if (!verify_sort(arr_copy)) {
                        std::cerr << "  [!] SORTING ERROR: " << algo.name << " in scenario " << scen.name << "\n";
                    }

                    times_sum[algo.name] += std::chrono::duration<double, std::milli>(end - start).count();
                }
            }

            // Writing mean times to global result structure
            for (const auto& algo : algorithms) {
                results[size][scen.name][algo.name] = times_sum[algo.name] / num_tries;
            }
        }
    }

    std::cout << "TESTS COMPLETED. GENERARING .csv FILES.\n";

    // generates scenario files
    for (const auto& scen : SCENARIOS) {
        std::ofstream out("wyniki_scenariusz_" + scen.name + ".csv");
        out << "Rozmiar";
        for (const auto& algo : algorithms) out << ";" << algo.name;
        out << "\n";

        for (int size : SIZES) {
            out << size;
            for (const auto& algo : algorithms) {
                out << ";" << results[size][scen.name][algo.name];
            }
            out << "\n";
        }
        out.close();
    }

    // generates algorithm overview files
    for (const auto& algo : algorithms) {
        std::ofstream out("wyniki_algorytm_" + algo.name + ".csv");
        out << "Rozmiar";
        for (const auto& scen : SCENARIOS) out << ";" << scen.name;
        out << "\n";

        for (int size : SIZES) {
            out << size;
            for (const auto& scen : SCENARIOS) {
                out << ";" << results[size][scen.name][algo.name];
            }
            out << "\n";
        }
        out.close();
    }

    std::cout << "\nCode executed with success.\n";
    return 0;
}