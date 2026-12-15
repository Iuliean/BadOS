#include "console/console.hpp"

#include "console/font/font.hpp"
#include "framebuffer.hpp"
#include "libbad/debugger.hpp"
#include "libbad/string.hpp"
#include "libbad/string_view.hpp"
#include <memory>

namespace os
{
    static console instance;
    console& console::get_console()
    {
        return instance;
    }

    console::console()
        : m_width((framebuffer::get_width() / 8) - 1),
          m_height( (framebuffer::get_height() / font::get_glyph_data('s').size()) - 1),
          m_cursor()
    {
        print("Console width: " + ::bad::to_string(framebuffer::get_width()));
        println(" height: " + ::bad::to_string(framebuffer::get_height()));
    }

    void console::println(bad::string_view string)
    {
        print(string);

        /*
            if x == 0 and y == 0 after a print it means we have wrapped back to start of console
            so no new line will be printed
        */
        if (m_cursor.x != 0 || m_cursor.y != 0)
            new_line();
    }

    void console::println(const char* string)
    {
        println(bad::string_view{string});
    }

    void console::println(char c)
    {
        println(bad::string_view{std::addressof(c), 1});
    }

    void console::print(bad::string_view string)
    {
        for (const char c : string)
        {
            auto glyph = font::get_glyph_data(c);
            auto result= framebuffer::render_glyph_at(m_cursor.x * glyph.size(), m_cursor.y * 8, glyph);
            ::bad::debugger::assert(result.has_value());
            advance();
        }
    }

    void console::print(const char* string) { print(bad::string_view{string}); }
    void console::print(char c) { print(bad::string_view{std::addressof(c), 1}); }

    void console::clear_screen()
    {
        reset();
        framebuffer::clear();
    }

    /***********
    * PRIVATE *
    **********/

    void console::advance(std::size_t count)
    {
        if ((m_cursor.y + count) > m_width)
        {
            if (m_cursor.x + 1 > m_height)
            {
                reset();
                clear_screen();
            }

            m_cursor.y = 0;
            ++m_cursor.x;
        }
        else
            m_cursor.y += count;
    }

    void console::retreat(std::size_t count)
    {
        if (m_cursor.y < count)
        {
            m_cursor.y = 0;

            if (m_cursor.x < 2)
                m_cursor.x = 0;
            else
                --m_cursor.x;
        }
        else
            m_cursor.y -= count;
    }

    void console::reset() { m_cursor.x = 0; m_cursor.y = 0; }

    void console::new_line()
    {
        if (m_cursor.x != m_height)
        {
            ++m_cursor.x;
            m_cursor.y = 0;
        }
        else
        {
            reset();
            clear_screen();
        }
    }

}
