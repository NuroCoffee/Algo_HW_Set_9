#include <random>
#include <string>
#include <vector>
#include <algorithm>

class StringGenerator {
private:
    std::string _charSet = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!@#%:;^&*()-";
    std::mt19937 _mt;
    std::uniform_int_distribution<size_t> _dist;

    size_t _strLen;
    size_t _arrSize;

    std::string genStr() {
        std::string res = "";
        res.reserve(_strLen);
        for (size_t i = 0; i < _strLen; ++i) {
            res += _charSet[_dist(_mt)];
        }
        return res;
    };

    std::vector<std::string> genArr() {
        std::vector<std::string> res;
        res.reserve(_arrSize);
        for (size_t i = 0; i < _arrSize; ++i) {
            res.push_back(genStr());
        }
        return res;
    };

public:
    StringGenerator() : _strLen(200), _arrSize(3000) {
        std::random_device rd;
        _mt = std::mt19937(rd());
        _dist = std::uniform_int_distribution<size_t>(0, _charSet.length() - 1);
    };

    StringGenerator(size_t strLen, size_t arrSize) : StringGenerator() {
       _strLen = strLen;
       _arrSize = arrSize;
    };

    std::vector<std::string> genRand() { return genArr(); };

    std::vector<std::string> genReverseSorted() {
        auto tmp = genRand();
        std::sort(tmp.rbegin(), tmp.rend());
        return tmp;
    };

    std::vector<std::string> genAlmostSorted() {
        auto tmp = genRand();
        std::sort(tmp.begin(), tmp.end());
        std::uniform_int_distribution<size_t> dist(0, _arrSize - 1);
        for (size_t i = 0; i < _arrSize / 20; ++i) {
            std::swap(tmp[dist(_mt)], tmp[dist(_mt)]);
        }
        return tmp;
    };
};