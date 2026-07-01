#include "hstring.h"

namespace hstring
{

    HString::HString(const char *rhs)
        : length(StrUtil::length(rhs)),
          data(StrUtil::copy(rhs))
    {
        if (0 == length)
        {
            return;
        }

        if (nullptr == data)
        {
            length = 0;
            throw std::bad_alloc{};
        }
    }

    HString::HString(const HString &rhs)
        : HString(rhs.data)
    {
    }

    HString::HString(HString &&rhs)
        : length(rhs.length), data(rhs.data)
    {
        rhs.length = 0;
        rhs.data = nullptr;
    }

    HString &HString::operator=(const char *rhs)
    {
        if (data == rhs)
        {
            return *this;
        }
        if (nullptr == rhs)
        {
            data = nullptr;
            length = 0;
            return *this;
        }
        if (StrUtil::equal(data, rhs))
        {
            return *this;
        }

        char *copied = StrUtil::copy(rhs);
        if (nullptr == copied)
        {
            throw std::bad_alloc{};
        }
        data = copied;
        length = StrUtil::length(rhs);

        return *this;
    }

    HString &HString::operator=(const HString &rhs)
    {
        if (this == &rhs)
        {
            return *this;
        }
        if (nullptr == rhs.data)
        {
            data = nullptr;
            length = 0;
            return *this;
        }
        if (StrUtil::equal(data, rhs.data))
        {
            return *this;
        }

        char *copied = StrUtil::copy(rhs.data);
        if (nullptr == copied)
        {
            throw std::bad_alloc{};
        }
        data = copied;
        length = rhs.length;

        return *this;
    }

    HString &HString::operator=(HString &&rhs)
    {
        if (this == &rhs)
        {
            return *this;
        }

        data = rhs.data;
        length = rhs.length;

        rhs.data = nullptr;
        rhs.length = 0;

        return *this;
    }

    HString::operator char *() const
    {
        return data;
    }

    HString::operator const char *() const
    {
        return data;
    }

    std::size_t HString::find(const char *substr) const
    {
        return StrUtil::find(data, substr);
    }

    HString &HString::replace(std::size_t idx,
                              const char *src_substr,
                              const char *dst_substr)
    {
        if (length < idx)
        {
            return *this;
        }
        if (nullptr == data)
        {
            return *this;
        }

        char *cur = data + idx;
        std::size_t replace_idx = StrUtil::find(cur, src_substr);
        if (StrUtil::npos == replace_idx)
        {
            return *this;
        }

        std::size_t dts_len = StrUtil::length(dst_substr);
        std::size_t src_len = StrUtil::length(src_substr);
        std::size_t tail_len = length - idx - replace_idx - src_len;
        std::size_t new_len = idx + replace_idx + dts_len + tail_len;
        char *tail = data + idx + replace_idx + src_len;

        auto &buffer = BufferBlock::get_buffer_instance();
        char *new_data = buffer.allocate(new_len + 1);
        if (nullptr == new_data)
        {
            throw std::bad_alloc{};
        }

        memcpy(new_data, data, idx + replace_idx);
        memcpy(new_data + idx + replace_idx, dst_substr, dts_len);
        memcpy(new_data + idx + replace_idx + dts_len, tail, tail_len);

        data = new_data;
        length = new_len;
        data[length] = '\0';

        return *this;
    }

    HString HString::operator-(const HString &rhs) const
    {
        HString ret(*this);
        ret -= rhs;
        return ret;
    }

    HString HString::operator-(const char *rhs) const
    {
        HString ret(*this);
        ret -= rhs;
        return ret;
    }

    HString &HString::operator-=(const HString &rhs)
    {
        *this -= rhs.data;
        return *this;
    }

    HString &HString::operator-=(const char *rhs)
    {
        if (nullptr == data || nullptr == rhs)
        {
            return *this;
        }
        if (0 == StrUtil::length(rhs))
        {
            return *this;
        }

        data = StrUtil::remove(data, rhs);
        length = StrUtil::length(data);

        if (0 == length)
        {
            data = nullptr;
        }

        return *this;
    }

    HString operator-(const char *lhs, const HString &rhs)
    {
        HString ret(lhs);
        ret -= rhs;
        return ret;
    }

    HString HString::operator+(const HString &rhs) const
    {
        return *this + rhs.data;
    }

    HString HString::operator+(const char *rhs) const
    {
        HString ret{data};
        ret += rhs;
        return ret;
    }

    HString operator+(const char *lhs, const HString &rhs)
    {
        HString ret{lhs};
        ret += rhs;
        return ret;
    }

    HString &HString::operator+=(const HString &rhs)
    {
        *this += rhs.data;
        return *this;
    }

    HString &HString::operator+=(const char *rhs)
    {
        const std::size_t new_len = length + StrUtil::length(rhs);
        char *new_data = StrUtil::concat(data, rhs);
        if (0 != new_len && nullptr == new_data)
        {
            throw std::bad_alloc{};
        }

        data = new_data;
        length = new_len;

        return *this;
    }

    char *HString::c_str() const
    {
        return data;
    }

    std::size_t HString::size() const
    {
        return length;
    }

} // namespace hstring
