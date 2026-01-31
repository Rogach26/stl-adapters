#pragma once

#include <vector>
#include <unordered_map>


template <typename T, typename AggregateFunction, typename KeyFunction>
struct AggregateByKey {
    template <typename Range>
    auto operator()(const Range& range) const {
        using Key = decltype(key_function(std::declval<typename Range::value_type>()));
        
        std::unordered_map<Key, T> map;
        std::vector<Key> order;
        
        for (const auto& item : range) {
            Key key = key_function(item); 
            if (map.find(key) == map.end()) {
                map[key] = t;
                order.push_back(key);
            }
            aggregate_function(item, map[key]);
        }
        
        std::vector<std::pair<Key, T>> result;
        for (const auto& key : order) {
            result.push_back(std::make_pair(key, map[key]));
        }
        return result;
    }

    T t;
    AggregateFunction aggregate_function;
    KeyFunction key_function;
};

template <typename Range, typename T, typename AggregateFunction, typename KeyFunction>
auto operator|(const Range& range, const AggregateByKey<T, AggregateFunction, KeyFunction>& aggregate_by_key) {
    return aggregate_by_key(range);
}