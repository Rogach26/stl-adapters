#pragma once

#include <vector>
#include <unordered_map>
#include <optional>

template <typename Key, typename Value>
struct KV {
	Key key;
	Value value;
};

template <typename Base, typename Joined>
struct JoinResult {
	Base base;
	std::optional<Joined> joined;
    bool operator==(const JoinResult&) const = default;
};

template <typename RightRange, typename LeftFunction = void, typename RightFunction = void>
struct Join;

template <typename RightRange>
struct Join<RightRange, void, void> {
    const RightRange& right_range;
};

template <typename RightRange, typename LeftFunction, typename RightFunction>
struct Join {
    const RightRange& right_range;
    LeftFunction left_function;
    RightFunction right_function;
};

template <typename LeftRange, typename RightRange>
class JoinClass {
public:
    using LeftElement = typename LeftRange::value_type;
    using RightElement = typename RightRange::value_type;
    using Key = decltype(std::declval<LeftElement>().key);
    using LeftValue = decltype(std::declval<LeftElement>().value);
    using RightValue = decltype(std::declval<RightElement>().value);
    using Result = JoinResult<LeftValue, RightValue>;

    JoinClass(const LeftRange& left_range, const RightRange& right_range) : left_range_(left_range), right_range_(right_range) {}

    auto operator()() const {
        std::unordered_map<Key, RightElement> right_map;
        for (const auto& r : right_range_) {
            right_map.insert({r.key, r});
        }
        std::vector<Result> results;
        for (const auto& l : left_range_) {
            Key key = l.key;
            auto it = right_map.find(key);
            if (it != right_map.end()) {
                results.push_back(Result{l.value, it->second.value});
            } else {
                results.push_back(Result{l.value, std::nullopt});
            }
        }
        return results;
    }
private:
    const LeftRange& left_range_;
    const RightRange& right_range_;
};


template <typename LeftRange, typename RightRange, typename LeftFunction, typename RightFunction>
class JoinExtClass {
public:
    using LeftElement = typename LeftRange::value_type;
    using RightElement = typename RightRange::value_type;
    using Key = decltype(std::declval<LeftFunction>()(std::declval<LeftElement>()));
    using Result = JoinResult<LeftElement, RightElement>;

    JoinExtClass(const LeftRange& left_range, const RightRange& right_range, LeftFunction left_function, RightFunction right_function)
        : left_range_(left_range), right_range_(right_range), left_function_(left_function), right_function_(right_function) {}

    auto operator()() const {
        std::unordered_map<Key, RightElement> right_map;
        for (const auto& r : right_range_) {
            right_map.insert({right_function_(r), r});
        }
        std::vector<Result> results;
        for (const auto& l : left_range_) {
            Key key = left_function_(l);
            auto it = right_map.find(key);
            if (it != right_map.end()) {
                results.push_back(Result{l, it->second});
            } else {
                results.push_back(Result{l, std::nullopt});
            }
        }
        return results;
    }
private:
    const LeftRange& left_range_;
    const RightRange& right_range_;
    LeftFunction left_function_;
    RightFunction right_function_;
};


template <typename LeftRange, typename RightRange>
auto operator|(const LeftRange& left, const Join<RightRange>& join) {
    return JoinClass<LeftRange, RightRange>(left, join.right_range)();
}

template <typename LeftRange, typename RightRange, typename LeftKey, typename RightKey>
auto operator|(const LeftRange& left, const Join<RightRange, LeftKey, RightKey>& join) {
    return JoinExtClass<LeftRange, RightRange, LeftKey, RightKey>(left, join.right_range, join.left_function, join.right_function)();
}
