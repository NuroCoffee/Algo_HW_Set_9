#include <vector>

template<typename T, typename Func>
size_t partition(std::vector<T>& arr, size_t l, size_t r, Func lessStr) {
    T v = arr[(l + r) / 2];
    size_t il = l;
    size_t ir = r;
    while (il <= ir) {
        while (lessStr(arr[il], v)) ++il;
        while (!lessStr(arr[ir], v) && arr[ir] != v) --ir;
        if (il >= ir) break;
        std::swap(arr[il++], arr[ir--]);
    }
    return ir;
}

template<typename T, typename Func>
void quickSort(std::vector<T>& arr, size_t l, size_t r, Func lessStr) {
    if (l < r) {
        size_t q = partition(arr, l, r, lessStr);
        quickSort(arr, l, q, lessStr);
        quickSort(arr, q + 1, r, lessStr);
    }
}

template<typename T, typename Func>
void quickSort(std::vector<T>& arr, Func lessStr) {
    if (arr.empty()) return;
    quickSort(arr, 0, arr.size() - 1, lessStr);
}