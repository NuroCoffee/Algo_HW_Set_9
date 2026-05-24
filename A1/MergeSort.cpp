#include <vector>

template<typename T, typename Func>
void merge(std::vector<T>& arr, size_t l, size_t m, size_t r, Func lessStr) {
    size_t il = 0, ir = 0;
    std::vector<T> tmp(r - l, T());
    while (l + il < m && m + ir < r) {
        if (lessStr(arr[l + il], arr[m + ir])) {
            tmp[il + ir] = arr[l + il];
            ++il;
        } else {
            tmp[il + ir] = arr[m + ir];
            ++ir;
        }
    }
    while (l + il < m) {
        tmp[il + ir] = arr[l + il];
        ++il;
    }
    while (m + ir < r) {
        tmp[il + ir] = arr[m + ir];
        ++ir;
    }
    for (size_t i = 0; i < il + ir; ++i) {
        arr[l + i] = tmp[i];
    }
};

template<typename T, typename Func>
void mergeSort(std::vector<T>& arr, size_t l, size_t r, Func lessStr) {
    if (l + 1 >= r) return;
    size_t m = l + (r - l) / 2;
    mergeSort(arr, l, m, lessStr);
    mergeSort(arr, m, r, lessStr);
    merge(arr, l, m, r, lessStr);
}

template<typename T, typename Func>
void mergeSort(std::vector<T>& arr, Func lessStr) {
    if (arr.empty()) return;
    mergeSort(arr, 0, arr.size(), lessStr);
}