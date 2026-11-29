
#ifndef ALLOCATORS_FREELIST_HPP
#define ALLOCATORS_FREELIST_HPP

#include "libbad/debugger.hpp"
#include "libbad/memory.hpp"

namespace os::mem::allocators
{

    class freelist
    {
    public:
        struct node
        {
            node* next;
        };

        freelist()noexcept;

        //
        std::size_t available_pages_count() { return m_available_pages; }
        std::size_t total_pages_count() { return m_total_page_count; }

        void* allocate_page();
        void free_page(void* page);

        void append_page(void* page);

    private:

        node* m_head;
        std::size_t m_available_pages;
        std::size_t m_total_page_count;
    };
}

#endif //ALLOCATORS_FREELIST_HPP