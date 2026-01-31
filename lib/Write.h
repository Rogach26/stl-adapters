#pragma once

template <typename Range, typename Stream, typename Delimeter>
class WriteClass {
public:
    WriteClass(const Range& range, Stream& stream, const Delimeter& delimeter) : range_(range), stream_(stream), delimeter_(delimeter) {
        for (const auto& it : range_) {
            stream_ << it << delimeter_;
        }
    }

private:
    const Range& range_;
    Stream& stream_;
    Delimeter delimeter_;
};

template <typename Stream, typename Delimeter>
struct Write {
    Stream& stream;
    const Delimeter& delimeter;
};

template <typename Range, typename Stream, typename Delimeter>
auto operator|(const Range& range, const Write<Stream, Delimeter>& write) {
    return WriteClass<Range, Stream, Delimeter>(range, write.stream, write.delimeter);
}