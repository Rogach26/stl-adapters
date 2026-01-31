#pragma once
#include <vector>

struct AsVector {
    template <typename Range>
    auto operator()(const Range& range) const {
        return std::vector<typename Range::value_type>(range.begin(), range.end());
    }
};

template <typename Range>
auto operator|(const Range& range, const AsVector& asvector) {
    return asvector(range);
}