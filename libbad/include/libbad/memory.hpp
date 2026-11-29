#ifndef LIBBAG_MEMORY_HPP
#define LIBBAG_MEMORY_HPP
#include <cstddef>
#include <cstdint>
#include <utility>
#include <new>

namespace bad
{

    constexpr void *memcpy(void *dest, const void *src, size_t n) noexcept
    {
        uint8_t *pdest = (uint8_t *)dest;
        const uint8_t *psrc = (const uint8_t *)src;

        for (size_t i = 0; i < n; i++)
        {
            pdest[i] = psrc[i];
        }

        return dest;
    }

    constexpr void *memset(void *s, int c, size_t n) noexcept
    {
        uint8_t *p = (uint8_t *)s;

        for (size_t i = 0; i < n; i++)
        {
            p[i] = (uint8_t)c;
        }

        return s;
    }

    constexpr void *memmove(void *dest, const void *src, size_t n) noexcept
    {
        uint8_t *pdest = (uint8_t *)dest;
        const uint8_t *psrc = (const uint8_t *)src;

        if (src > dest)
        {
            for (size_t i = 0; i < n; i++)
            {
                pdest[i] = psrc[i];
            }
        }
        else if (src < dest)
        {
            for (size_t i = n; i > 0; i--)
            {
                pdest[i-1] = psrc[i-1];
            }
        }

        return dest;
    }

    constexpr int memcmp(const void *s1, const void *s2, size_t n) noexcept
    {
        const uint8_t *p1 = (const uint8_t *)s1;
        const uint8_t *p2 = (const uint8_t *)s2;

        for (size_t i = 0; i < n; i++)
        {
            if (p1[i] != p2[i])
            {
                return p1[i] < p2[i] ? -1 : 1;
            }
        }

        return 0;
    }

    constexpr std::size_t strlen(const char* string) noexcept
    {
        std::size_t size = 0;
        while(*string != '\0')
        {
            ++size; ++string;
        }

        return size;
    }

    template<typename T, typename ...Args>
    constexpr T* construct_at(T* ptr, Args&& ...args)
    {
        return new (ptr) T{ std::forward<Args>(args)... };
    }
}

#endif //LIBBAG_MEMORY_HPP
