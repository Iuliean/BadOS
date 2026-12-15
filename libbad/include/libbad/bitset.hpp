#ifndef LIBBAD_BITSET_HPP
#define LIBBAD_BITSET_HPP

#include "algorithm.hpp"
#include "debugger.hpp"
#include "error.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <bit>

namespace bad
{
    template<std::size_t N>
    class bitset
    {
    public:
        using word_t = std::uint64_t;
        class reference
        {
        public:
            constexpr reference(word_t* byte, std::size_t idx) noexcept
                : m_byte{byte}, m_idx{idx}
            { debugger::assert(idx < s_bits_in_word); }

            constexpr auto&& operator=(this auto&& self, bool value)noexcept 
            {
                (*self.m_byte) &= (static_cast<word_t>(value ? 1 : 0) << self.m_idx);
                return std::forward<decltype(self)>(self);
            }

            constexpr auto&& operator=(this auto&& self, const reference& other) noexcept
            {
                return std::forward<decltype(self)>(self)=static_cast<bool>(other);
            }

            constexpr operator bool()const noexcept
            {
                return (*m_byte & (word_t{1} << m_idx));
            }

            constexpr bool operator~()const noexcept
            {
                return !static_cast<bool>(*this);
            }

            constexpr auto&& flip(this auto&& self) noexcept
            {
                self = !self;
                return std::forward<decltype(self)>(self);
            }

        private:
            word_t* m_byte;
            std::size_t m_idx;
        };

        constexpr bitset() noexcept
            : m_data{} { }

        constexpr bitset(unsigned long long value)noexcept
            : m_data{} { m_data[0] = static_cast<word_t>(value); }

        constexpr bool operator==(const bitset& rhs) const noexcept
        {
            for (std::size_t idx = 0; idx < bad::min(size(), rhs.size()); ++idx)
                if (m_data[idx] != rhs.m_data[idx])
                    return false;
            return true;
        }
        /*****************
        * ELEMENT ACCESS *
        *****************/
        constexpr bool operator[](std::size_t idx) const noexcept
        {
            debugger::assert(idx < size());
            return m_data[idx/8] & (1 << (idx % 8));
        }

        constexpr reference operator[](std::size_t idx) noexcept
        {
            debugger::assert(idx < size());
            return reference{m_data + (idx / 8), idx % 8};
        }

        constexpr result<bool> test(std::size_t pos) const noexcept
        {
            if (pos >= size())
                return ::bad::make_unexpected_error(generic_errors::out_of_bounds_access, "Invalid bit index");

            return (*this)[pos];
        }

        constexpr bool all() const noexcept
        {
            for(std::size_t idx = 0; idx < size() - 1; ++idx)
                if ((*this)[idx] != std::numeric_limits<word_t>::max())
                    return false;
            return m_data[s_max_index] == s_max_top_value;
        }

        constexpr bool any() const noexcept
        {
            for (std::size_t idx = 0; idx < size(); ++idx)
                if ((*this)[idx] != std::numeric_limits<word_t>::min())
                    return true;
            return false;
        }

        constexpr bool none() const noexcept
        {
            for (std::size_t idx = 0; idx < size() - 1; ++idx)
                if ((*this)[idx] != std::numeric_limits<word_t>::min())
                    return false;
            return m_data[s_max_index] == std::numeric_limits<word_t>::min();
        }

        constexpr std::size_t count() const noexcept
        {
            std::size_t sum{0};
            for (std::size_t idx = 0; idx < size(); ++idx)
                sum += std::popcount(m_data[idx]);
            return sum;
        }

        /***********
        * CAPACITY *
        ***********/
        constexpr word_t size() const noexcept { return N; }

        /************
        * MODIFIERS *
        ************/

        constexpr auto operator&=(this auto&& self, const bitset& other) noexcept
        {
            debugger::assert(self.size() == other.size());
            for (std::size_t idx = 0; idx < self.size(); ++idx)
                self.m_data[idx] &= other.m_data[idx];
            return std::forward<decltype(self)>(self);
        }

        constexpr auto operator|=(this auto&& self, const bitset& other) noexcept
        {
            debugger::assert(self.size() == other.size());
            for (std::size_t idx = 0; idx < self.size(); ++idx)
                self.m_data[idx] |= other.m_data[idx];
            return std::forward<decltype(self)>(self);
        }

        constexpr auto operator^=(this auto&& self, const bitset& other) noexcept
        {
            debugger::assert(self.size() == other.size());
            for (std::size_t idx = 0; idx < self.size(); ++idx)
                self.m_data[idx] ^= other.m_data[idx];
            return std::forward<decltype(self)>(self);
        }

        constexpr bitset operator~()const noexcept
        {
            bitset<N> out{};
            for (std::size_t idx = 0; idx < size(); ++idx)
                out.m_data[idx] = ~m_data[idx];
            return out;
        }

        constexpr bitset& operator<<=(std::size_t pos) noexcept = delete("Not implemented");
        constexpr bitset operator<<(std::size_t pos) const noexcept = delete("Not implemented");
        constexpr bitset& operator>>=(std::size_t pos) noexcept = delete("Not implemented");
        constexpr bitset operator>>(std::size_t pos) const noexcept = delete("Not implemented");

        constexpr bitset& set() noexcept = delete("Not implemented");
        constexpr bitset& set(std::size_t pos, bool value = true) noexcept = delete("Not implemented");

        constexpr bitset& reset() noexcept = delete("Not implemented");
        constexpr bitset& reset(std::size_t pos) noexcept = delete("Not implemented");

        constexpr bitset& flip() noexcept = delete("Not implemented");
        constexpr bitset& flip(std::size_t pos) noexcept
        {
            (*this)[pos].flip();
            return *this;
        }

    private:

        constexpr static inline std::size_t s_bits_in_word = sizeof(word_t) * 8;
        constexpr static inline std::size_t s_word_count = N % s_bits_in_word == 0 ? N / s_bits_in_word : (N / s_bits_in_word) + 1;
        constexpr static inline std::size_t s_max_index = s_word_count - 1;
        //computes the remaining bits for the top most bits in the set
        //Example: if word is expected to only have the first 4 bits set then it coputes: 0b001111
        constexpr static inline word_t s_max_top_value = (std::numeric_limits<word_t>::max() >> (64 - (N % 64)));

        word_t m_data [s_word_count];
    };
}

#endif //LIBBAD_BITSET_HPP