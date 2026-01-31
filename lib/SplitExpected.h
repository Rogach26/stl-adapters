#pragma once

#include <expected>
#include <vector>

class SplitExpected {
public:
    template <typename Range>
    auto operator()(const Range& range) const {
        using Value = std::decay_t<decltype(std::declval<typename Range::value_type>().value())>;
        using Error = std::decay_t<decltype(std::declval<typename Range::value_type>().error())>;
        
        std::vector<Error> errors;
        std::vector<Value> values;
        for (const auto& el : range) {
            if (el.has_value()) {
                values.push_back(el.value());
            } else {
                errors.push_back(el.error());
            }
        }
        return std::make_pair(errors, values);
    }
};

template <typename Range>
auto operator|(const Range& range, const SplitExpected& split_expected) {
    return split_expected(range);
}
