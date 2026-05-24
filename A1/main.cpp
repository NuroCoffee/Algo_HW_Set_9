#include <iostream>
#include <vector>
#include <string>
#include "MergeSort.cpp"
#include "StringSorterTester.cpp"
#include <matplot/matplot.h>
#include <functional>

using namespace matplot;

int main() {
    auto sorter = [](std::vector<std::string>& arr,
                 std::function<bool(std::string, std::string)> lessStr) {
        mergeSort(arr, lessStr);
    };
    std::vector<std::vector<double>> avgTime(5, std::vector<double>(30, 0.0));
    std::vector<std::vector<double>> avgComp(5, std::vector<double>(30, 0.0));
    for (size_t test = 0; test < 5; ++test) {
        std::cout << "RUN #" << test + 1 << "\n";
        StringSorterTester tester(sorter);
        tester.genSgRand();
        tester.start();
        auto temp = tester.getTime();
        auto comp = tester.getComp();
        for (size_t i = 0; i < 5; ++i) {
            for (size_t j = 0; j < 30; ++j) {
                avgTime[i][j] += temp[i][j];
                avgComp[i][j] += comp[i][j];
            }
        }
    }
    for (size_t i = 0; i < 5; ++i) {
        for (size_t j = 0; j < 30; ++j) {
            avgTime[i][j] /= 5.0;
            avgComp[i][j] /= 5.0;
        }
    }
    std::vector<double> x(30);
    for (size_t i = 0; i < 30; ++i) {
        x[i] = 100 * (i + 1);
    }
    std::vector<std::string> titles = {
        "String length = 10",
        "String length = 25",
        "String length = 50",
        "String length = 100",
        "String length = 200"
    };
    for (size_t i = 0; i < 5; ++i) {
        figure();
        plot(x, avgTime[i]);
        title("MergeSort Time | " + titles[i]);
        xlabel("Count of strings");
        ylabel("Time (sec)");
        grid(on);
    }
    for (size_t i = 0; i < 5; ++i) {
        figure();
        plot(x, avgComp[i]);
        title("MergeSort Comparisons | " + titles[i]);
        xlabel("Count of strings");
        ylabel("Comparisons");
        grid(on);
    }
    show(); 
    return 0;
}