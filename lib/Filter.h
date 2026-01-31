#pragma once

template <typename Range, typename Predicate>
class FilterClass {
public:
    using value_type = typename Range::value_type;

    class const_iterator {
    public:
        using value_type = typename Range::value_type;
        using pointer = const value_type*;
        using reference = const value_type&;

        using difference_type = std::ptrdiff_t;
        using iterator_category = std::input_iterator_tag;

        const_iterator(Range::const_iterator cur, Range::const_iterator end, Predicate predicate) : cur_(cur), end_(end), predicate_(predicate) {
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
            while (cur_ != end_ && !predicate_(*cur_)) {
                ++cur_;
            }
        }

        Range::const_iterator cur_;
        Range::const_iterator end_;
        Predicate predicate_;
    };
    
    FilterClass(const Range& range, Predicate predicate) : range_(range), predicate_(predicate) {}

    const_iterator begin() const {
        return const_iterator(range_.begin(), range_.end(), predicate_);
    }

    const_iterator end() const {
        return const_iterator(range_.end(), range_.end(), predicate_);
    }

private:
    const Range& range_;
    Predicate predicate_;
};

template <typename Predicate>
struct Filter {
    Predicate predicate;
};

template <typename Range, typename Predicate>
auto operator|(const Range& range, const Filter<Predicate>& filter) {
    return FilterClass<Range, Predicate>(range, filter.predicate);
}