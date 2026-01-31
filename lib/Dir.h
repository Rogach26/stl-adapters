#pragma once

#include <filesystem>
#include <variant>

namespace fs = std::filesystem;

class Dir {
public:
    using value_type = fs::directory_entry;

    class const_iterator {
    public:
        using value_type = fs::directory_entry;
        using pointer = const value_type*;
        using reference = const value_type&;

        using difference_type = std::ptrdiff_t;
        using iterator_category = std::input_iterator_tag;

        const_iterator(const fs::path& dir, bool recursive) {
            if (recursive) {
                it_ = fs::recursive_directory_iterator(dir);
            } else {
                it_ = fs::directory_iterator(dir);
            }
        }

        const_iterator(const fs::directory_iterator& it) : it_(it) {}

        const_iterator(const fs::recursive_directory_iterator& it) : it_(it) {}

        reference operator*() const {
            return std::visit([](const auto& it) -> reference {return *it;}, it_);
        }

        pointer operator->() const {
            return std::visit([](const auto& it) -> pointer {return &(*it);}, it_);
        }

        const_iterator& operator++() {
            std::visit([](auto& it) {++it;}, it_);
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator temp = *this;
            ++(*this);
            return temp;
        }

        bool operator==(const const_iterator& other) const {
            return it_ == other.it_;
        }

        bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }
    private:
        std::variant<fs::directory_iterator, fs::recursive_directory_iterator> it_;
    };

    const_iterator begin() const {
        return const_iterator(path_, recursive_);
    }

    const_iterator end() const {
        if (recursive_) {
            return const_iterator(fs::recursive_directory_iterator());
        } else {
            return const_iterator(fs::directory_iterator());
        }
    }

    Dir(const fs::path& path, bool recursive) : path_(path), recursive_(recursive) {};
private:
    fs::path path_;
    bool recursive_;
};