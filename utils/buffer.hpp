#ifndef UTILS_BUFFER_HPP
#define UTILS_BUFFER_HPP

#include <cstddef>

namespace hstring
{

    const std::size_t BUFFER_BLOCK_SIZE = 4096 * 2;

    class BufferBlock
    {
    private:
        char buffer[BUFFER_BLOCK_SIZE]{};
        char *cur_str_ptr{};
        std::size_t available_size{};

        BufferBlock() : cur_str_ptr(buffer),
                        available_size(BUFFER_BLOCK_SIZE)
        {
        }

    public:
        ~BufferBlock() = default;

        BufferBlock(const BufferBlock &) = delete;
        BufferBlock(BufferBlock &&) = delete;
        BufferBlock &operator=(const BufferBlock &) = delete;
        BufferBlock &operator=(BufferBlock &&) = delete;

        inline char *allocate(const std::size_t byte_size)
        {
            if (byte_size > available_size || 0 == byte_size)
            {
                return nullptr;
            }

            char *ret = cur_str_ptr;
            cur_str_ptr += byte_size;
            available_size -= byte_size;

            return ret;
        }

        inline static BufferBlock &get_buffer_instance()
        {
            static BufferBlock buffer_instance;
            return buffer_instance;
        }
    };

} // namespace hstring

#endif