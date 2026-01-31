#pragma once

template <typename Container>
class AsDataFlowClass{
public:
    using value_type = typename Container::value_type;

    class const_iterator {
    public:
        using value_type = typename Container::value_type;
        using pointer = const value_type*;
        using reference = const value_type&;

        using difference_type = std::ptrdiff_t;
        using iterator_category = std::input_iterator_tag;

        const_iterator(Container::const_iterator it) : it_(it) {}

        reference operator*() const {
            return *it_;
        }

        pointer operator->() const {
            return &(*it_);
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
        Container::const_iterator it_;
    };

    AsDataFlowClass(const Container& container) : container_(container) {}

    const_iterator begin() const {
        return const_iterator(container_.begin());
    }

    const_iterator end() const {
        return const_iterator(container_.end());
    }

private:
    const Container& container_;
};

template <typename Container>
auto AsDataFlow(const Container& container) {
    return AsDataFlowClass<Container>(container);
}