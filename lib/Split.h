#pragma once

#include <vector>
#include <string>
#include <iostream>

template <typename Range>
class SplitClass {
public:
    using value_type = std::string;

    class const_iterator {
    public:
        using value_type = std::string;
        using pointer = const value_type*;
        using reference = const value_type&;
        
        using difference_type = std::ptrdiff_t;
        using iterator_category = std::input_iterator_tag;

        const_iterator(Range::const_iterator cur, Range::const_iterator end, const std::string* delimeters) : 
                 cur_(cur), end_(end), delimeters_(delimeters), is_(nullptr), token_("") {
            ++(*this);
        }

        reference operator*() const {
            return token_;
        }

        pointer operator->() const {
            return &token_;
        }

        const_iterator& operator++() {
            token_.clear();
            bool is_found = false;
            while (true) {
                if (is_) {
                    char c;
                    while (is_->get(c)) {
                        if (delimeters_->find(c) != std::string::npos) {
                            is_found = true;
                            break;
                        } else {
                            token_.push_back(c);
                        }
                    }
                    if (is_found || !token_.empty()) {
                        break;
                    }
                    is_ = nullptr;
                }
                if (cur_ == end_) {
                    break;
                }
                is_ = static_cast<std::istream*>(const_cast<typename Range::value_type*>(&(*cur_)));
                if(is_ && is_->peek() == EOF) {
                    ++cur_;
                    is_ = nullptr;
                    continue;
                }
            }
            return *this;
        }
        

        const_iterator operator++(int) {
            const_iterator temp = *this;
            ++(*this);
            return temp;
        }

        bool operator==(const const_iterator& other) const {
            return is_ == other.is_;
        }

        bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }


    private:
        Range::const_iterator cur_;
        Range::const_iterator end_;
        std::istream* is_;
        const std::string* delimeters_;
        std::string token_;
    };

    SplitClass(const Range& range, const std::string& delimeters) : range_(range), delimeters_(delimeters) {}

    const_iterator begin() const {
        return const_iterator(range_.begin(), range_.end(), &delimeters_);
    }

    const_iterator end() const {
        return const_iterator(range_.end(), range_.end(), &delimeters_);
    }

private:
    const Range& range_;
    std::string delimeters_;
};

struct Split {
    const std::string& delimeters;
};

template <typename Range>
auto operator|(const Range& range, Split filter) {
    return SplitClass<Range>(range, filter.delimeters);
}