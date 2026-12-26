#ifndef VEC_UTILS_H
#define VEC_UTILS_H

#include <utils/mystl/myvector.h>

#include <initializer_list>
#include <vector>
#include <set>
#include <algorithm>

template <typename T>
bool vec_contains(const my::vector<T>& vec, const T& elem) {
    auto res = std::find(vec.begin(), vec.end(), elem);
    return res == vec.end()? false : true;
}

template <typename T>
my::vector<T> vec_union(const std::initializer_list<my::vector<T>>& vecs) {
    std::set<T> tmp;
    for (auto vec: vecs) {
        tmp.insert(vec.begin(), vec.end());
    }
    return my::vector<T>(tmp.begin(), tmp.end());
}

template <typename T>
my::vector<T> vec_concat(const std::initializer_list<my::vector<T>>& vecs) {
    my::vector<T> res;
    for (auto vec: vecs) {
        res.insert(res.end(), vec.begin(), vec.end());
    }
    return res;
}

template <typename R, typename T>
my::vector<R> vec_cast(const my::vector<T>& input) {
    my::vector<R> res;
    for (auto t: input) {
        res.push_back(R(t));
    }
    return res;
}

#endif // VEC_UTILS_H
