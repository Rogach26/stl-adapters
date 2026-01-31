#pragma once

#include <optional>

template <typename Range>
class DropNulloptClass {
public:
    using value_type = typename Range::value_type;

    class const_iterator {
    public:
        using value_type = typename Range::value_type;
        using pointer = const value_type*;
        using reference = const value_type&;

        using difference_type = std::ptrdiff_t;
        using iterator_category = std::input_iterator_tag;

        const_iterator(Range::const_iterator cur, Range::const_iterator end) : cur_(cur), end_(end) {
            SkipInvalid();
        }

        reference operator*() const {
            return *cur_;
        }

        pointer operator->() const {
            return &(*cur_);
        }

        const_iterator& operator++() {
            ++cur_;
            SkipInvalid();
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator temp = *this;
            ++(*this);
            return temp;
        }

        bool operator==(const const_iterator& other) const {
            return cur_ == other.cur_;
        }

        bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }


    private:
        void SkipInvalid() {
            while (cur_ != end_ && *cur_ == std::nullopt) {
                ++cur_;
            }
        }

        Range::const_iterator cur_;
        Range::const_iterator end_;
    };
    
    DropNulloptClass(const Range& range) : range_(range) {}

    const_iterator begin() const {
        return const_iterator(range_.begin(), range_.end());
    }

    const_iterator end() const {
        return const_iterator(range_.end(), range_.end());
    }

private:
    const Range& range_;
};

struct DropNullopt {};

template <typename Range>
auto operator|(const Range& range, DropNullopt drop_null_opt) {
    return DropNulloptClass<Range>(range);
}