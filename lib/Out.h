#pragma once

template <typename Range, typename Stream>
class OutClass {
public:
    OutClass(const Range& range, Stream& stream) : range_(range), stream_(stream) {
        for (const auto& it : range_) {
            stream_ << it << '\n';
        }
    }

private:
    const Range& range_;
    Stream& stream_;
};

template <typename Stream>
struct Out {
    Stream& stream;
};

template <typename Range, typename Stream>
auto operator|(const Range& range, const Out<Stream>& write) {
    return OutClass<Range, Stream>(range, write.stream);
}