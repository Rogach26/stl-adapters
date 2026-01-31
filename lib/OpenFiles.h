#pragma once

#include <filesystem>
#include <fstream>
#include <memory>

namespace fs = std::filesystem;

template <typename Range>
class OpenFilesClass {
public:
    using value_type = std::ifstream;
    
    class const_iterator {
    public:
        using value_type = std::ifstream;
        using pointer = value_type*;
        using reference = value_type&;
        
        const_iterator(std::decay_t<Range>::const_iterator cur, std::decay_t<Range>::const_iterator end) : cur_(cur), end_(end) {
            if (cur_ != end_) {
                is_ = std::make_shared<std::ifstream>(cur_->path());
            }
        }
        
        reference operator*() {
            return *is_;
        }
        
        pointer operator->() {
            return is_.get();
        }
        
        const_iterator& operator++() {
            ++cur_;
            if (cur_ != end_) {
                is_ = std::make_shared<std::ifstream>(cur_->path());
            } else {
                is_.reset();
            }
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
        std::decay_t<Range>::const_iterator cur_;
        std::decay_t<Range>::const_iterator end_;
        std::shared_ptr<std::ifstream> is_;
    };
    
    OpenFilesClass(Range&& range) : range_(std::forward<Range>(range)) {}
    
    auto begin() const {
        return const_iterator(range_.begin(), range_.end());
    }
    
    auto end() const {
        return const_iterator(range_.end(), range_.end());
    }
    
private:
    std::decay_t<Range> range_;
};

struct OpenFiles {};

template <typename Range>
auto operator|(Range&& range, const OpenFiles& open_files) {
    return OpenFilesClass<Range>(std::forward<Range>(range));
}
