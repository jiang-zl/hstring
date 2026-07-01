#include "hstring.h"
#include "str_util.hpp"
#include "buffer.hpp"

#include <cstddef>
#include <exception>
#include <iostream>
#include <new>

#define HS_CSTR(x) ((x).c_str())
#define HS_SIZE(x) ((x).size())

#define REQUIRE(expr)                                                        \
    do                                                                       \
    {                                                                        \
        if (!(expr))                                                         \
        {                                                                    \
            std::cerr << "[FAILED] " << __FILE__ << ":" << __LINE__          \
                      << " | " << #expr << '\n';                            \
            return false;                                                    \
        }                                                                    \
    } while (false)

namespace
{
    using hstring::BufferBlock;
    using hstring::HString;
    using hstring::StrUtil;

    const char *safe_cstr(const HString &s)
    {
        const char *p = HS_CSTR(s);
        return p == nullptr ? "" : p;
    }

    bool expect_hstring(const HString &s, const char *expected)
    {
        const char *real_expected = expected == nullptr ? "" : expected;

        if (!StrUtil::equal(safe_cstr(s), real_expected))
        {
            std::cerr << "[VALUE ERROR] expected=[" << real_expected
                      << "], actual=[" << safe_cstr(s) << "]\n";
            return false;
        }

        if (HS_SIZE(s) != StrUtil::length(real_expected))
        {
            std::cerr << "[LENGTH ERROR] expected length="
                      << StrUtil::length(real_expected)
                      << ", actual length=" << HS_SIZE(s) << '\n';
            return false;
        }

        return true;
    }

    bool test_str_util_length_equal()
    {
        REQUIRE(StrUtil::length(nullptr) == 0);
        REQUIRE(StrUtil::length("") == 0);
        REQUIRE(StrUtil::length("a") == 1);
        REQUIRE(StrUtil::length("abc") == 3);

        REQUIRE(StrUtil::equal(nullptr, nullptr));
        REQUIRE(!StrUtil::equal(nullptr, "abc"));
        REQUIRE(!StrUtil::equal("abc", nullptr));
        REQUIRE(StrUtil::equal("", ""));
        REQUIRE(StrUtil::equal("abc", "abc"));
        REQUIRE(!StrUtil::equal("abc", "abcd"));
        REQUIRE(!StrUtil::equal("abcd", "abc"));
        REQUIRE(!StrUtil::equal("abc", "abx"));

        return true;
    }

    bool test_str_util_find()
    {
        REQUIRE(StrUtil::find(nullptr, "a") == StrUtil::npos);
        REQUIRE(StrUtil::find("abc", nullptr) == StrUtil::npos);

        REQUIRE(StrUtil::find("", "") == 0);
        REQUIRE(StrUtil::find("abc", "") == 0);

        REQUIRE(StrUtil::find("abc", "a") == 0);
        REQUIRE(StrUtil::find("abc", "b") == 1);
        REQUIRE(StrUtil::find("abc", "c") == 2);
        REQUIRE(StrUtil::find("abc", "abc") == 0);
        REQUIRE(StrUtil::find("abc", "bc") == 1);
        REQUIRE(StrUtil::find("abc", "abcd") == StrUtil::npos);
        REQUIRE(StrUtil::find("abcabc", "abc") == 0);
        REQUIRE(StrUtil::find("xxabc", "abc") == 2);
        REQUIRE(StrUtil::find("aaaaa", "aaa") == 0);
        REQUIRE(StrUtil::find("123456", "34") == 2);

        return true;
    }

    bool test_str_util_copy_concat_remove()
    {
        char *copied = StrUtil::copy("abc");
        REQUIRE(copied != nullptr);
        REQUIRE(StrUtil::equal(copied, "abc"));

        REQUIRE(StrUtil::copy(nullptr) == nullptr);

        char *cat1 = StrUtil::concat("abc", "def");
        REQUIRE(cat1 != nullptr);
        REQUIRE(StrUtil::equal(cat1, "abcdef"));

        char *cat2 = StrUtil::concat(nullptr, "abc");
        REQUIRE(cat2 != nullptr);
        REQUIRE(StrUtil::equal(cat2, "abc"));

        char *cat3 = StrUtil::concat("abc", nullptr);
        REQUIRE(cat3 != nullptr);
        REQUIRE(StrUtil::equal(cat3, "abc"));

        char *cat4 = StrUtil::concat(nullptr, nullptr);
        REQUIRE(cat4 == nullptr);

        char buf1[] = "123456789";
        REQUIRE(StrUtil::remove(buf1, "456") == buf1);
        REQUIRE(StrUtil::equal(buf1, "123789"));

        char buf2[] = "abcabcabc";
        StrUtil::remove(buf2, "abc");
        REQUIRE(StrUtil::equal(buf2, "abcabc"));

        char buf3[] = "abc";
        StrUtil::remove(buf3, "xxx");
        REQUIRE(StrUtil::equal(buf3, "abc"));

        char buf4[] = "abc";
        StrUtil::remove(buf4, "");
        REQUIRE(StrUtil::equal(buf4, "abc"));

        REQUIRE(StrUtil::remove(nullptr, "a") == nullptr);

        return true;
    }

    bool test_buffer_basic()
    {
        auto &buffer = BufferBlock::get_buffer_instance();

        REQUIRE(buffer.allocate(0) == nullptr);
        REQUIRE(buffer.allocate(hstring::BUFFER_BLOCK_SIZE + 1) == nullptr);

        char *p = buffer.allocate(1);
        REQUIRE(p != nullptr);
        p[0] = 'x';

        return true;
    }

    bool test_constructor_copy_move()
    {
        HString empty1;
        REQUIRE(expect_hstring(empty1, ""));

        HString empty2(nullptr);
        REQUIRE(expect_hstring(empty2, ""));

        HString empty3("");
        REQUIRE(expect_hstring(empty3, ""));

        HString s1("abc");
        REQUIRE(expect_hstring(s1, "abc"));

        HString s2(s1);
        REQUIRE(expect_hstring(s2, "abc"));
        REQUIRE(expect_hstring(s1, "abc"));

        HString s3(static_cast<HString &&>(s2));
        REQUIRE(expect_hstring(s3, "abc"));
        REQUIRE(expect_hstring(s2, ""));

        return true;
    }

    bool test_assignment_char_ptr()
    {
        HString s;

        s = "abc";
        REQUIRE(expect_hstring(s, "abc"));

        s = "abc";
        REQUIRE(expect_hstring(s, "abc"));

        s = "";
        REQUIRE(expect_hstring(s, ""));

        s = nullptr;
        REQUIRE(expect_hstring(s, ""));

        s = "hello";
        REQUIRE(expect_hstring(s, "hello"));

        return true;
    }

    bool test_assignment_hstring()
    {
        HString a("abc");
        HString b("xyz");

        b = a;
        REQUIRE(expect_hstring(b, "abc"));
        REQUIRE(expect_hstring(a, "abc"));

        b = b;
        REQUIRE(expect_hstring(b, "abc"));

        HString empty;
        b = empty;
        REQUIRE(expect_hstring(b, ""));

        HString moved("move");
        b = static_cast<HString &&>(moved);
        REQUIRE(expect_hstring(b, "move"));
        REQUIRE(expect_hstring(moved, ""));

        b = static_cast<HString &&>(b);
        REQUIRE(expect_hstring(b, "move"));

        return true;
    }


    bool test_plus()
    {
        HString a("123");
        HString b("abc");

        HString c = a + b;
        REQUIRE(expect_hstring(c, "123abc"));

        HString d = a + "xyz";
        REQUIRE(expect_hstring(d, "123xyz"));

        HString e = "xyz" + a;
        REQUIRE(expect_hstring(e, "xyz123"));

        HString empty;
        HString f = empty + a;
        REQUIRE(expect_hstring(f, "123"));

        HString g = a + empty;
        REQUIRE(expect_hstring(g, "123"));

        HString h = empty + empty;
        REQUIRE(expect_hstring(h, ""));

        HString i = static_cast<const char *>(nullptr) + empty;
        REQUIRE(expect_hstring(i, ""));

        return true;
    }

    bool test_plus_equal()
    {
        HString s("abc");

        s += "def";
        REQUIRE(expect_hstring(s, "abcdef"));

        HString rhs("ghi");
        s += rhs;
        REQUIRE(expect_hstring(s, "abcdefghi"));

        s += "";
        REQUIRE(expect_hstring(s, "abcdefghi"));

        s += static_cast<const char *>(nullptr);
        REQUIRE(expect_hstring(s, "abcdefghi"));

        HString empty;
        empty += "";
        REQUIRE(expect_hstring(empty, ""));

        empty += "x";
        REQUIRE(expect_hstring(empty, "x"));

        return true;
    }

    bool test_minus()
    {
        HString s("123456789");

        HString r1 = s - "456";
        REQUIRE(expect_hstring(r1, "123789"));
        REQUIRE(expect_hstring(s, "123456789"));

        HString r2 = s - HString("123");
        REQUIRE(expect_hstring(r2, "456789"));

        HString r3 = s - "789";
        REQUIRE(expect_hstring(r3, "123456"));

        HString r4 = s - "xxx";
        REQUIRE(expect_hstring(r4, "123456789"));

        HString repeat("abcabcabc");
        HString r5 = repeat - "abc";
        REQUIRE(expect_hstring(r5, "abcabc"));

        HString empty;
        HString r6 = empty - "a";
        REQUIRE(expect_hstring(r6, ""));

        HString r7 = "123456" - HString("34");
        REQUIRE(expect_hstring(r7, "1256"));

        return true;
    }

    bool test_minus_equal()
    {
        HString s("123456789");

        s -= "456";
        REQUIRE(expect_hstring(s, "123789"));

        s -= HString("123");
        REQUIRE(expect_hstring(s, "789"));

        s -= "789";
        REQUIRE(expect_hstring(s, ""));

        s -= "x";
        REQUIRE(expect_hstring(s, ""));

        HString repeat("abcabcabc");
        repeat -= "abc";
        REQUIRE(expect_hstring(repeat, "abcabc"));

        HString no_change("abc");
        no_change -= "";
        REQUIRE(expect_hstring(no_change, "abc"));

        return true;
    }

    bool test_find_member()
    {
        HString s("123456");

        REQUIRE(s.find("12") == 0);
        REQUIRE(s.find("34") == 2);
        REQUIRE(s.find("56") == 4);
        REQUIRE(s.find("xx") == StrUtil::npos);
        REQUIRE(s.find("") == 0);
        REQUIRE(s.find(nullptr) == StrUtil::npos);

        HString empty;
        REQUIRE(empty.find("a") == StrUtil::npos);
        REQUIRE(empty.find("") == StrUtil::npos);

        return true;
    }

    bool test_replace_basic()
    {
        HString s("123456789");

        s.replace(2, "34", "abc");
        REQUIRE(expect_hstring(s, "12abc56789"));

        s.replace(0, "12", "X");
        REQUIRE(expect_hstring(s, "Xabc56789"));

        s.replace(1, "abc", "ABC");
        REQUIRE(expect_hstring(s, "XABC56789"));

        s.replace(7, "89", "!");
        REQUIRE(expect_hstring(s, "XABC567!"));

        return true;
    }

    bool test_replace_from_index_find_forward()
    {
        HString s("12xx34yy");

        s.replace(2, "34", "abc");
        REQUIRE(expect_hstring(s, "12xxabcyy"));

        return true;
    }

    bool test_replace_insert_delete()
    {
        HString s("123456789");

        s.replace(2, "", "abc");
        REQUIRE(expect_hstring(s, "12abc3456789"));

        s.replace(0, "", "START");
        REQUIRE(expect_hstring(s, "START12abc3456789"));

        s.replace(HS_SIZE(s), "", "END");
        REQUIRE(expect_hstring(s, "START12abc3456789END"));

        HString d("123456789");
        d.replace(2, "34", "");
        REQUIRE(expect_hstring(d, "1256789"));

        d.replace(0, "12", "");
        REQUIRE(expect_hstring(d, "56789"));

        d.replace(0, "56789", "");
        REQUIRE(expect_hstring(d, ""));

        return true;
    }

    bool test_replace_invalid_or_not_found()
    {
        HString s("abcdef");

        s.replace(100, "a", "x");
        REQUIRE(expect_hstring(s, "abcdef"));

        s.replace(2, "xx", "yy");
        REQUIRE(expect_hstring(s, "abcdef"));

        s.replace(2, "", "yy");
        REQUIRE(expect_hstring(s, "abyycdef"));

        s.replace(2, "yy", nullptr);
        REQUIRE(expect_hstring(s, "abcdef"));

        HString empty;
        empty.replace(0, "", "abc");
        REQUIRE(expect_hstring(empty, ""));

        return true;
    }

    bool test_buffer_exhaustion_last()
    {
        auto &buffer = BufferBlock::get_buffer_instance();

        while (buffer.allocate(1) != nullptr)
        {
        }

        REQUIRE(buffer.allocate(1) == nullptr);
        REQUIRE(buffer.allocate(hstring::BUFFER_BLOCK_SIZE + 1) == nullptr);

        return true;
    }

    bool run_test(const char *name, bool (*fn)())
    {
        std::cout << "[RUN] " << name << '\n';

        try
        {
            if (!fn())
            {
                std::cerr << "[FAIL] " << name << '\n';
                return false;
            }
        }
        catch (const std::bad_alloc &)
        {
            std::cerr << "[BAD_ALLOC] " << name << '\n';
            return false;
        }
        catch (const std::exception &e)
        {
            std::cerr << "[EXCEPTION] " << name << " | " << e.what() << '\n';
            return false;
        }
        catch (...)
        {
            std::cerr << "[UNKNOWN EXCEPTION] " << name << '\n';
            return false;
        }

        std::cout << "[PASS] " << name << '\n';
        return true;
    }

} // namespace

int main()
{
    int failed = 0;

    failed += !run_test("StrUtil length/equal", test_str_util_length_equal);
    failed += !run_test("StrUtil find", test_str_util_find);
    failed += !run_test("StrUtil copy/concat/remove", test_str_util_copy_concat_remove);

    failed += !run_test("Buffer basic", test_buffer_basic);

    failed += !run_test("HString constructor/copy/move", test_constructor_copy_move);
    failed += !run_test("HString assignment char*", test_assignment_char_ptr);
    failed += !run_test("HString assignment HString", test_assignment_hstring);

    failed += !run_test("operator+", test_plus);
    failed += !run_test("operator+=", test_plus_equal);
    failed += !run_test("operator-", test_minus);
    failed += !run_test("operator-=", test_minus_equal);

    failed += !run_test("find member", test_find_member);

    failed += !run_test("replace basic", test_replace_basic);
    failed += !run_test("replace from idx forward", test_replace_from_index_find_forward);
    failed += !run_test("replace insert/delete", test_replace_insert_delete);
    failed += !run_test("replace invalid/not found", test_replace_invalid_or_not_found);

    // 必须最后执行，因为你的 BufferBlock 是全局单例且没有 reset。
    failed += !run_test("Buffer exhaustion last", test_buffer_exhaustion_last);

    if (0 == failed)
    {
        std::cout << "\nALL TESTS PASSED\n";
        return 0;
    }

    std::cerr << "\nFAILED TEST COUNT = " << failed << '\n';
    return 1;
}