#ifndef LIBBAD_FIXED_STRING_HPP
#define LIBBAD_FIXED_STRING_HPP
#include <cstddef>
#include <iterator>
#include <limits>
#include <utility>

#include "libbad/debugger.hpp"
#include "libbad/memory.hpp"
#include "libbad/error.hpp"
#include "libbad/algorithm.hpp"
#include "libbad/string_view.hpp"

namespace bad
{
    template<std::size_t Capacity>
    class fixed_string
    {
    public:
        inline static constexpr std::size_t npos = std::numeric_limits<std::size_t>::max();

        using ref = char&;
        using iterator = char*;
        using const_ref = const char&;
        using const_iterator = const char*;
        using reverse_const_iter = std::reverse_iterator<const_iterator>;
        using SelfT = fixed_string<Capacity>;

        constexpr fixed_string()noexcept
            :m_data{},
             m_length(0)
        {
        }

        constexpr fixed_string(const char* string, std::size_t size) noexcept
        {
            assign(string, size);
        }

        constexpr fixed_string(const char* string) noexcept 
            : fixed_string(string, strlen(string)) { }

        constexpr fixed_string(string_view string) noexcept
            : fixed_string(string.data(), string.size()) { }

        constexpr fixed_string& operator=(const char* string) noexcept { assign(string); return *this; }

        /************
        * ITERATORS *
        ************/


        constexpr auto begin(this auto&& self) noexcept { return &self.m_data[0]; }
        constexpr auto end(this auto&& self) noexcept { return &self.m_data[self.m_length]; }
        constexpr auto rbegin(this auto&& self) noexcept { return reverse_const_iter{self.end()}; }
        constexpr auto rend(this auto&& self) noexcept { return reverse_const_iter{self.begin()}; }


        /*****************
        * ELEMENT ACCESS *
        *****************/

        constexpr auto&& operator[](this auto&& self, std::size_t index) noexcept
        { return std::forward<decltype(self)>(self).at(index); }

        constexpr auto&& at (this auto&& self, std::size_t index) noexcept
        {
            debugger::assert(index <= self.m_length);
            debugger::assert(index <= self.capacity());
            return std::forward<decltype(self)>(self).m_data[index];
        }

        constexpr auto&& front(this auto&& self) noexcept
        {
            debugger::assert(!self.empty());
            return std::forward<decltype(self)>(self).m_data[0];
        }

        constexpr auto&& back(this auto&& self) noexcept
        {
            debugger::assert(!self.empty());
            return std::forward<decltype(self)>(self).m_data[self.m_length - 1];
        }

        constexpr auto data(this auto&& self) noexcept
        { return std::forward<decltype(self)>(self).m_data; }

        constexpr const char* c_str() const noexcept { return m_data; }
        constexpr operator string_view() { return string_view{m_data, m_length}; }

        /***********
        * CAPACITY *
        ***********/

        constexpr std::size_t size() const noexcept { return m_length; }
        constexpr std::size_t length() const noexcept { return m_length; }
        constexpr std::size_t capacity() const noexcept { return Capacity; }
        constexpr std::size_t max_size() const noexcept { return capacity() - 1; }
        [[nodiscard]]
        constexpr bool empty() const noexcept { return m_length == 0; }

        /*************
        * ASSIGNMENT *
        *************/

        constexpr void assign(const char* string, std::size_t size) noexcept
        {
            m_length = min(size, max_size());
            bad::memcpy(m_data, string, m_length);
            m_data[m_length] = '\0';
        }

        constexpr void assign(const char* string) noexcept { assign(string, strlen(string)); }
        constexpr void assign(string_view string) noexcept { assign(string.data(), string.size()); }
        /************
        * MODIFIERS *
        ************/

        constexpr result<SelfT&> erase(std::size_t index = 0, std::size_t count = npos)
        {
            if ( index > size() || index > capacity())
                return make_unexpected_error(
                        generic_errors::out_of_bounds_access,
                        "Index out of bounds"
                    );
            const std::size_t final_position = index + min(count, size());
            memcpy(
                m_data + index,
                m_data + final_position,
                size() + 1 - index - count
            );
            m_length -= count;

            return result<fixed_string&>{ *this };
        }

        constexpr result<iterator> erase(const_iterator position)
        {
            const std::size_t index = position - m_data;
            erase(index, 1);
            return length() == 0 ? end() : position;
        }

        constexpr result<iterator> erase(iterator position)
        {
            return erase(static_cast<const_iterator>(position));
        }

        constexpr result<iterator> erase(const_iterator first, const_iterator last)
        {
            const std::size_t index = first - m_data;
            const std::size_t count = last - first;
            erase(index, count);
            return length() == 0 ? end() : last;
        }

        constexpr result<iterator> erase(iterator first, iterator last)
        {
            return erase(static_cast<const_iterator>(first), static_cast<const_iterator>(last));
        }

        constexpr void clear() { erase(begin(), end()); }

        constexpr result<SelfT&> insert(std::size_t index, std::size_t count, char c)
        {
            RETURN_IF_UNEXPECTED(shift_index_right(index, count));

            memset(m_data + index, c, count);
            return result<SelfT&>{ *this };
        }

        constexpr result<SelfT&> insert(std::size_t index, string_view string, std::size_t count)
        {
            RETURN_IF_UNEXPECTED(shift_index_right(index, count));
            memcpy(m_data + index, string.data(), count);
            return result<SelfT&> { *this };
        }

        constexpr result<SelfT&> insert(std::size_t index, string_view string) { return insert(index, string, string.length()); }

        template<std::size_t N>
        constexpr result<SelfT&> insert(std::size_t index, fixed_string<N> string, std::size_t count = npos)
        {
            return insert(index, string_view{string}.substr(index, count));
        }

        constexpr result<SelfT&> insert(const_iterator iter, std::size_t count, char c) { return insert (iter - begin(), count, c); }
        constexpr result<SelfT&> insert(const_iterator iter, string_view string, std::size_t count) { return insert (iter - begin(), count, string); }
        constexpr result<SelfT&> insert(const_iterator iter, string_view string) { return insert (iter - begin(), string); }
        template<std::size_t N>
        constexpr result<SelfT&> insert(const_iterator iter, fixed_string<N> string, std::size_t count = npos) { return insert (iter - begin(), string, count); }

        constexpr result<SelfT&> append(std::size_t count, char c) noexcept { return insert(end(), count, c); }
        constexpr result<SelfT&> append(string_view string) noexcept { return insert(end(), string); }

    private:

        constexpr result<void> shift_index_right(std::size_t index, std::size_t count = 0)
        {
            if (count + size() > max_size())
                return make_unexpected_error(
                    generic_errors::length_error,
                    "Size + count goes exceeds max_size()"
                );

            bad::debugger::assert(index <= m_length);

            //if we insert at the end there is no need to move
            //we just need to increment
            if (index != size())
                memmove(
                    m_data + index + count,
                    m_data + index,
                    size() + 1 - index
                );
            m_length += count;

            return result<void>{}; 
        }
        char m_data[Capacity];
        std::size_t m_length;
    };
}

template<std::size_t N>
constexpr bad::fixed_string<N> join_strings(bad::string_view lhs, bad::string_view rhs)
{
    bad::fixed_string<N> result;
    //we should assert here since the point of this is to make a new correct string
    //if the append fails we probably miscalculated the size requirements
    if (!result.append(lhs))
        ::bad::debugger::assert(false);
    if (!result.append(rhs))
        ::bad::debugger::assert(false);
    return result;
}


template<std::size_t N, std::size_t M, std::size_t SIZE= N + M - 1>
constexpr bad::fixed_string<SIZE> operator+(const bad::fixed_string<M>& lhs, const char (&rhs)[N])
{
    return ::join_strings<SIZE>(lhs, bad::string_view{rhs, N - 1 });
}

template<std::size_t N, std::size_t M, std::size_t SIZE= N + M - 1>
constexpr bad::fixed_string<SIZE> operator+(const char (&lhs)[N], const bad::fixed_string<M>& rhs)
{
    return ::join_strings<SIZE>(bad::string_view{lhs, N - 1} , rhs);
}

#endif //LIBBAD_STRING_HPP