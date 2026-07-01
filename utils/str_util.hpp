#ifndef UTILS_STR_UTIL_HPP
#define UTILS_STR_UTIL_HPP

#include "buffer.hpp"
#include <cstring>

namespace hstring
{

    class StrUtil
    {
    public:
        inline static constexpr std::size_t npos = static_cast<std::size_t>(-1);

        static bool equal(const char *s1, const char *s2);

        static char *concat(const char *s1, const char *s2);

        static char *remove(char *src, const char *substr);

        static std::size_t find(const char *s, const char *substr);

        static char *copy(const char *src);

        static std::size_t length(const char *s);
    };

    inline std::size_t StrUtil::length(const char *s)
    {
        if (nullptr == s)
        {
            return 0;
        }

        std::size_t ret_length = 0;
        while ('\0' != s[ret_length])
        {
            ++ret_length;
        }

        return ret_length;
    }

    inline bool StrUtil::equal(const char *s1, const char *s2)
    {
        if (s1 == s2)
        {
            return true;
        }

        if (nullptr == s1 || nullptr == s2)
        {
            return false;
        }

        std::size_t i = 0;
        while ('\0' != s1[i] && '\0' != s2[i] && s1[i] == s2[i])
        {
            ++i;
        }

        return '\0' == s1[i] && '\0' == s2[i];
    }

    inline char *StrUtil::concat(const char *s1, const char *s2)
    {
        if (nullptr == s1 && nullptr == s2)
        {
            return nullptr;
        }

        const std::size_t s1_length = length(s1);
        const std::size_t s2_length = length(s2);
        const std::size_t co_length = s1_length + s2_length;

        auto &buffer = BufferBlock::get_buffer_instance();

        char *ret = buffer.allocate(co_length + 1);
        if (nullptr == ret)
        {
            return nullptr;
        }

        std::memcpy(ret, s1, s1_length);
        std::memcpy(ret + s1_length, s2, s2_length);
        ret[co_length] = '\0';

        return ret;
    }

    inline char *StrUtil::remove(char *src, const char *substr)
    {
        if (nullptr == src || nullptr == substr)
        {
            return src;
        }

        const std::size_t idx = find(src, substr);
        if (npos == idx)
        {
            return src;
        }

        const std::size_t substr_length = length(substr);
        const std::size_t tail_length = length(src + idx + substr_length);

        std::memmove(src + idx, src + idx + substr_length, tail_length + 1);

        return src;
    }

    inline std::size_t StrUtil::find(const char *s, const char *substr)
    {
        if (nullptr == s || nullptr == substr)
        {
            return npos;
        }
        if ('\0' == substr[0])
        {
            return 0;
        }

        for (std::size_t i = 0; '\0' != s[i]; ++i)
        {
            if (s[i] == substr[0])
            {
                std::size_t j = 0;
                while ('\0' != s[i + j] && '\0' != substr[j])
                {
                    if (s[i + j] != substr[j])
                    {
                        break;
                    }
                    ++j;
                }

                if ('\0' == substr[j])
                {
                    return i;
                }
            }
        }

        return npos;
    }

    inline char *StrUtil::copy(const char *src)
    {
        if (nullptr == src)
        {
            return nullptr;
        }

        auto &buffer = BufferBlock::get_buffer_instance();

        const std::size_t s_length = length(src);
        char *ret = buffer.allocate(s_length + 1);
        if (nullptr == ret)
        {
            return nullptr;
        }

        std::memcpy(ret, src, s_length);
        ret[s_length] = '\0';

        return ret;
    }

} // namespace hstring

#endif