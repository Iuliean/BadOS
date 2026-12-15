#include "mem/virt.hpp"
#include "console/console.hpp"
#include "cpu/cpu.h"
#include "libbad/bitset.hpp"
#include "libbad/debugger.hpp"
#include "libbad/memory.hpp"
#include "libbad/string.hpp"
#include "mem/memory.hpp"
#include "utils.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <optional>
#include <utility>

static constexpr std::size_t g_entry_count = 512;

enum mode
{
    read = 0,
    write = 0x02
};

enum access_mode
{
    supervisor = 0,
    user = 0x04
};



struct entry_base
{
    bad::bitset<64> m_entry;

    constexpr bool is_present() const { return m_entry[0]; }
    constexpr mode is_writeable() const { return static_cast<mode>(m_entry[1]); }
    constexpr access_mode get_access_mode() const { return static_cast<access_mode>(m_entry[2]); }
    constexpr std::uint64_t pwt() const { return m_entry[3]; }
    constexpr std::uint64_t pcd() const { return m_entry[4]; }
    constexpr bool is_accessed() const { return m_entry[5]; }
    constexpr bool is_dirty() const { return m_entry[6]; }
    constexpr bool is_restart() const { return m_entry[11]; }

    constexpr void prot_key() const = delete("Not implemented");
    constexpr void xd() const = delete("Not implemented");

    constexpr entry_base& set_present(bool value) { m_entry[0] = value; return *this; }
    constexpr entry_base& enable_write() { m_entry[1] = true; return *this; }
    constexpr entry_base& disable_writes() { m_entry[1] = false; return *this; }
    constexpr entry_base& set_access_mode(access_mode value) { m_entry[2] = value; return *this; }
    constexpr entry_base& set_pwt(bool value) { m_entry[3] = value; return *this; }
    constexpr entry_base& set_pcd(bool value) { m_entry[4] = value; return *this; }
    constexpr entry_base& set_access(bool value) { m_entry[5] = value; return *this; }
    constexpr entry_base& set_dirty(bool value) { m_entry[6] = value; return *this; }
    constexpr entry_base& set_restart(bool value) { m_entry[11] = value; return *this; }

};

struct pml4_entry : public entry_base
{
    constexpr phys_ptr address_of_pdpte() const { return std::bit_cast<std::uint64_t>(m_entry) & 0x00fffffffffff000; }
    constexpr void set_address_of_pdpte(phys_ptr address) { m_entry |= bad::bitset<64> { address }; }

};

struct pdpte_entry : public entry_base
{
    constexpr bool pat() const { return m_entry[12]; }

    constexpr bool is_frame() const { return m_entry[7]; }
    constexpr phys_ptr frame_address() const { return std::bit_cast<std::uint64_t>(m_entry) & 0x00ffffffc0000000; }
    constexpr phys_ptr pde_address() const { return std::bit_cast<std::uint64_t>(m_entry) & 0x00fffffffffff000; }

    constexpr void set_address(phys_ptr address) { m_entry |= bad::bitset<64>{ address }; }
};

struct pde_entry : public entry_base
{
    constexpr bool pat() const { return m_entry[12]; }

    constexpr bool is_frame() const { return m_entry[7]; }
    constexpr phys_ptr frame_address() const { return std::bit_cast<std::uint64_t>(m_entry) & 0x00fffffffff00000; }
    constexpr phys_ptr pte_address() const { return std::bit_cast<std::uint64_t>(m_entry) & 0x00fffffffffff000; }

    constexpr void set_address(phys_ptr address) { m_entry |= bad::bitset<64>{ address }; }
};

struct pte_entry : public entry_base
{
    constexpr phys_ptr frame_address() const { return std::bit_cast<std::uint64_t>(m_entry) & 0x00fffffffffff000; }

    constexpr void set_address(phys_ptr address) { m_entry |= bad::bitset<64>{ address }; }
};

template<typename T, std::size_t SIZE = 512>
class page_table
{
public:
    using iterator = T*;
    using const_iterator = const T*;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using reverse_const_iterator = std::reverse_iterator<const_iterator>;

    page_table(void* start)
        : m_table_start(std::start_lifetime_as_array<T>(start, SIZE))
    {
        ::bad::debugger::assert(reinterpret_cast<std::uint64_t>(start) % std::to_underlying(os::mem::page_size::_4k) == 0);
    }

    ~page_table() { }

    constexpr std::size_t size()const { return SIZE; }

    /************
    * ITERATORS *
    ************/

    iterator begin() { return m_table_start; }
    iterator end() { return m_table_start + size(); }
    const_iterator begin() const { return m_table_start; }
    const_iterator end() const { return m_table_start + size(); }

    reverse_iterator rbegin() { return reverse_iterator{ end() }; }
    reverse_iterator rend() { return reverse_iterator{ begin() }; }
    reverse_const_iterator rbegin() const { return reverse_const_iterator{ end() }; }
    reverse_const_iterator rend() const { return reverse_const_iterator{ begin() }; }

    /*****************
    * ELEMENT ACCESS *
    *****************/

    T& operator[](std::size_t idx) { return m_table_start[idx]; }
    const T& operator[](std::size_t idx)const { return m_table_start[idx]; }

    T* data() { return m_table_start; }

private:
    T* m_table_start;
};

using pml4 = page_table<pml4_entry>;
using pdpte = page_table<pdpte_entry>;
using pde = page_table<pde_entry>;
using pte = page_table<pte_entry>;

static void* g_top_level_page_table = nullptr;

constexpr static std::size_t get_page_index_at_position(void* addr, std::size_t pos)
{
    return (reinterpret_cast<std::size_t>(addr) >> pos) & 0x00ff;
}


constexpr static std::size_t get_pml4_index(void* addr) { return get_page_index_at_position(addr, 39); }
constexpr static std::size_t get_pdpte_index(void* addr) { return get_page_index_at_position(addr, 30); }
constexpr static std::size_t get_pde_index(void* addr) { return get_page_index_at_position(addr, 21); }
constexpr static std::size_t get_pte_index(void* addr) { return get_page_index_at_position(addr, 12); }
constexpr static std::size_t get_page_offset(void* addr) { return get_page_index_at_position(addr, 0); }

constexpr static std::uint64_t make_virt_ptr(std::size_t pml_idx, std::size_t pdpte_idx)
{
    std::uint64_t virt_ptr = 0xffff000000000000;

    if (pml_idx)
        virt_ptr |= pml_idx << 39;
    else
        return 0;

    if (pdpte_idx)
        virt_ptr |= pdpte_idx << 30;

    return virt_ptr;
}

constexpr static std::uint64_t make_virt_ptr(std::size_t pml_idx, std::size_t pdpte_idx, std::size_t pde_idx)
{
    return make_virt_ptr(pml_idx, pdpte_idx) | (pde_idx << 21);
}

constexpr static std::uint64_t make_virt_ptr(std::size_t pml_idx, std::size_t pdpte_idx, std::size_t pde_idx, std::size_t pte_idx)
{
    return make_virt_ptr(pml_idx, pdpte_idx, pde_idx) | (pte_idx << 12);
}


namespace os::mem::virt
{
    void init ()
    {
        std::uint64_t cr3 = ::os::cpu::get_cr3_value();
        cr3 &= 0xFFFFFFFFFFFFF000;
        g_top_level_page_table = ptr_to_hddm(cr3);

        pml4 pml {g_top_level_page_table};
        for (std::size_t pml_idx = 0; pml_idx < 512; ++pml_idx)
        {
            const auto pml_entry = pml[pml_idx];

            if (!pml_entry.is_present())
                continue;

            const pdpte pdpte_tbl{::os::mem::ptr_to_hddm(pml_entry.address_of_pdpte())};
            for (std::size_t pdpte_idx = 0; pdpte_idx < 512; ++pdpte_idx)
            {

                const auto pdpte_entry = pdpte_tbl[pdpte_idx];
                if (!pdpte_entry.is_present())
                    continue;

                if(pdpte_entry.is_frame())
                {
                    ::os::console::get_console().print(::bad::to_string(pdpte_entry.frame_address()) + " is mapped at : ");
                    ::os::console::get_console().println(::bad::to_string(::make_virt_ptr(pml_idx, pdpte_idx), 16) + " size of 1G");
                    continue;
                }

                const pde pde_tbl{::os::mem::ptr_to_hddm(pdpte_entry.pde_address())};

                for (std::size_t pde_idx = 0; pde_idx < 512; ++pde_idx)
                {
                    const auto pde_entry = pde_tbl[pde_idx];

                    if (!pde_entry.is_present())
                        continue;

                    if(pde_entry.is_frame())
                    {
                        ::os::console::get_console().print(::bad::to_string(pde_entry.frame_address()) + " is mapped at : ");
                        ::os::console::get_console().println(::bad::to_string(::make_virt_ptr(pml_idx, pdpte_idx, pde_idx), 16) + " size of 2M");
                        continue;
                    }

                    const pte pte_tbl{::os::mem::ptr_to_hddm(pde_entry.pte_address())};
                    for (std::size_t pte_idx = 0; pte_idx < 512; ++pte_idx)
                    {
                        const auto pte_entry = pte_tbl[pte_idx];
                        if (!pte_entry.is_present())
                            continue;

                        if(pte_entry.frame_address())
                        {
                            ::os::console::get_console().print(::bad::to_string(pte_entry.frame_address()) + " is mapped at : ");
                            ::os::console::get_console().println(::bad::to_string(::make_virt_ptr(pml_idx, pdpte_idx, pde_idx, pte_idx), 16) + " size of 4Kb");
                            continue;
                        }
                    }
                }
            }
        }
    }


}