
#ifndef ALLOCATORS_FREELIST_HPP
#define ALLOCATORS_FREELIST_HPP

#include "libbad/debugger.hpp"
#include <algorithm>
#include <new>
namespace os::mem::allocators
{



    class freelist
    {
    public:
        struct node
        {
            node* next;
        };

        freelist()noexcept : m_head(nullptr) { }

        void* allocate_page()
        {
            bad::debugger::assert(m_head != nullptr);
            auto out = m_head;
            m_head = m_head->next;
            return out;
        }

        void free_page(void* page)
        {
            append_page(page);
        }

        void append_page(void* page)
        {
            bad::debugger::assert(page != nullptr);
            m_head = new (page) node{m_head};
        }

        private:

        node* m_head;
    };
}

#endif //ALLOCATORS_FREELIST_HPP