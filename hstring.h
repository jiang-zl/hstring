#ifndef LIBHSTRING_HSTRING_H
#define LIBHSTRING_HSTRING_H

#include "utils/str_util.hpp"
#include <new>

namespace hstring
{

    class HString
    {

    /**************************** PUBLIC ****************************/

    public:
        // [feature-1] Add(lsh/this concats rhs) Operation
        HString operator+(const HString &rhs) const;
        HString operator+(const char *rhs) const;
        friend HString operator+(const char *lsh, const HString &rhs);
        HString &operator+=(const HString &rhs);
        HString &operator+=(const char *rhs);

        // [feature-2] Minus(lsh/this remove the first substr) Operation
        HString operator-(const HString &rhs) const;
        HString operator-(const char *rhs) const;
        friend HString operator-(const char *lhs, const HString &rhs);
        HString &operator-=(const HString &rhs);
        HString &operator-=(const char *rhs);

        // [feature-3] Replace src_substr with dst_substr
        HString &replace(std::size_t idx, const char *src_substr, const char *dst_substr);

        // [feature-4] Find the first substr
        std::size_t find(const char *substr) const;

        // [feature-5] Type casting
        operator char *() const;
        operator const char *() const;

        // [feature-6] Others
        char *c_str() const;
        std::size_t size() const;

        // Assignment Operations
        HString &operator=(const char *rhs);
        HString &operator=(const HString &rhs);
        HString &operator=(HString &&rhs);

        // Constructor
        HString(const char *rhs = nullptr);
        HString(const HString &rhs);
        HString(HString &&rhs);

        // Destructor
        ~HString() = default;

    /**************************** PRIVATE ****************************/

    private:

        char *data{};
        std::size_t length{};
    };

} // namespace hstring

#endif