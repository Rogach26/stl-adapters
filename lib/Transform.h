#pragma once

template <typename Range, typename Function>
class TransformClass {
public:
    using value_type = decltype(std::declval<Function>()(std::declval<typename Range::value_type>()));

    class const_iterator {
    public:
        using value_type = typename Range::value_type;
        using pointer = const value_type*;
        using reference = const value_type&;

        using difference_type = std::ptrdiff_t;
        using iterator_category = std::input_iterator_tag;
    
        const_iterator(Range::const_iterator it, Function function) : it_(it), function_(function) {}

        auto operator*() const {
            return function_(*it_);
        }

        const_iterator& operator++() {
            ++it_;
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator temp = *this;
            ++it_;
            return temp;
        }

        bool operator==(const const_iterator& other) const {
            return it_ == other.it_;
        }

        bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }


    private:
        Range::const_iterator it_;
        Function function_;
    };
    
    TransformClass(const Range& range, Function function) : range_(range), function_(function) {}

    const_iterator begin() const {
        return const_iterator(range_.begin(), function_);
    }

    const_iterator end() const {
        return const_iterator(range_.end(), function_);
    }

private:
    const Range& range_;
    Function function_;
};

template <typename Function>
struct Transform {
    Function function;
};

template <typename Range, typename Function>
auto operator|(const Range& range, const Transform<Function>& transform) {
    return TransformClass<Range, Function>(range, transform.function);
}