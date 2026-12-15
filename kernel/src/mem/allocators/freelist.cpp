#include "mem/allocators//freelist.hpp"
#include <memory>

namespace os::mem::allocators
{
    freelist::freelist()noexcept
        : m_head(nullptr),
          m_available_pages(0),
          m_total_page_count()
    { }


    void* freelist::allocate_page()
    {
        bad::debugger::assert(m_head != nullptr);
        auto out = m_head;
        m_head = m_head->next;
        --m_available_pages;
        return out;
    }

    void freelist::free_page(void* page)
    {
        ++m_available_pages;
        append_page(page);
    }

    void freelist::append_page(void* page)
    {
        bad::debugger::assert(page != nullptr);
        m_head = std::construct_at<node>(reinterpret_cast<node*>(page), m_head);
        ++m_total_page_count;
        ++m_available_pages;
    }

}