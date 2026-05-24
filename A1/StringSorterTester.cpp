#include "StringGenerator.cpp"
#include <vector>
#include <string>
#include "chrono"

template<typename Func>
class StringSorterTester {
private:
    size_t _cnt = 0;

    Func _sortFunc;

    std::vector<std::vector<std::string>> sg_10;
    std::vector<std::vector<std::string>> sg_25;
    std::vector<std::vector<std::string>> sg_50;
    std::vector<std::vector<std::string>> sg_100;
    std::vector<std::vector<std::string>> sg_200;

    std::vector<std::vector<double>> _time;
    std::vector<std::vector<double>> _comp;

    void genRand(std::vector<std::vector<std::string>>& sgArr, size_t n) {
        auto sg = StringGenerator(n, 3000);
        auto arr = sg.genRand();
        for (size_t i = 0; i < 30; ++i) {
            sgArr[i] = std::vector<std::string>(arr.begin(), arr.begin() + 100 * (i + 1));
        }
    }

    void genReverseSorted(std::vector<std::vector<std::string>>& sgArr, size_t n) {
        auto sg = StringGenerator(n, 3000);
        auto arr = sg.genReverseSorted();
        for (size_t i = 0; i < 30; ++i) {
            sgArr[i] = std::vector<std::string>(arr.begin(), arr.begin() + 100 * (i + 1));
        }
    }

    void genAlmostSorted(std::vector<std::vector<std::string>>& sgArr, size_t n) {
        auto sg = StringGenerator(n, 3000);
        auto arr = sg.genReverseSorted();
        for (size_t i = 0; i < 30; ++i) {
            sgArr[i] = std::vector<std::string>(arr.begin(), arr.begin() + 100 * (i + 1));
        }
    }

    bool _lessStr(std::string& a, std::string& b) {
        size_t n = std::min(a.size(), b.size());
        for (size_t i = 0; i < n; ++i) {
            ++_cnt;
            if (a[i] != b[i]) return a[i] < b[i];
        }
        ++_cnt;
        return a.size() < b.size();
    }

    void test(std::vector<std::vector<double>>& time, std::vector<std::vector<double>>& comp, std::vector<std::vector<std::string>>& sgArr, size_t idx) {
        std::cout << "Testing " << idx << "...\n";
        size_t i = 0;
        for (auto& exp : sgArr) {
            _cnt = 0;
            auto start = std::chrono::high_resolution_clock::now();
            _sortFunc(exp, [this](std::string l, std::string r) {
                return this->_lessStr(l, r);
            });
            auto end = std::chrono::high_resolution_clock::now();
            time[idx][i] = std::chrono::duration<double>(end - start).count();
            comp[idx][i] = static_cast<double>(_cnt);
            ++i;
        }
    }

public:
    StringSorterTester(Func sortFunc) : _sortFunc(sortFunc) {};

    void genSgRand() {
        std::cout << "Generating sg_10...\n";
        sg_10.clear();
        sg_10.resize(30);
        genRand(sg_10, 10);

        std::cout << "Generating sg_25...\n";
        sg_25.clear();
        sg_25.resize(30);
        genRand(sg_25, 25);

        std::cout << "Generating sg_50...\n";
        sg_50.clear();
        sg_50.resize(30);
        genRand(sg_50, 50);

        std::cout << "Generating sg_100...\n";
        sg_100.clear();
        sg_100.resize(30);
        genRand(sg_100, 100);

        std::cout << "Generating sg_200...\n";
        sg_200.clear();
        sg_200.resize(30);
        genRand(sg_200, 200);
    };

    void genSgReverseSorted() {
        std::cout << "Generating sg_10...\n";
        sg_10.clear();
        sg_10.resize(30);
        genReverseSorted(sg_10, 10);

        std::cout << "Generating sg_25...\n";
        sg_25.clear();
        sg_25.resize(30);
        genReverseSorted(sg_25, 25);

        std::cout << "Generating sg_50...\n";
        sg_50.clear();
        sg_50.resize(30);
        genReverseSorted(sg_50, 50);

        std::cout << "Generating sg_100...\n";
        sg_100.clear();
        sg_100.resize(30);
        genReverseSorted(sg_100, 100);

        std::cout << "Generating sg_200...\n";
        sg_200.clear();
        sg_200.resize(30);
        genReverseSorted(sg_200, 200);
    };

    void genSgAlmostSorted() {
        std::cout << "Generating sg_10...\n";
        sg_10.clear();
        sg_10.resize(30);
        genAlmostSorted(sg_10, 10);

        std::cout << "Generating sg_25...\n";
        sg_25.clear();
        sg_25.resize(30);
        genAlmostSorted(sg_25, 25);

        std::cout << "Generating sg_50...\n";
        sg_50.clear();
        sg_50.resize(30);
        genAlmostSorted(sg_50, 50);

        std::cout << "Generating sg_100...\n";
        sg_100.clear();
        sg_100.resize(30);
        genAlmostSorted(sg_100, 100);

        std::cout << "Generating sg_200...\n";
        sg_200.clear();
        sg_200.resize(30);
        genAlmostSorted(sg_200, 200);
    };

    void start() {
        std::vector<std::vector<double>> time(5, std::vector<double>(30, 0.0));
        std::vector<std::vector<double>> comp(5, std::vector<double>(30, 0.0));
        test(time, comp, sg_10, 0);
        test(time, comp, sg_25, 1);
        test(time, comp, sg_50, 2);
        test(time, comp, sg_100, 3);
        test(time, comp, sg_200, 4);
        _time = time;
        _comp = comp;
    };

    std::vector<std::vector<double>> getTime() { return _time; }
    std::vector<std::vector<double>> getComp() { return _comp; }
};