#include <cstddef>
#include <cstdint>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <mem/physical.hpp>
#include <bitset>
#include "console/console.hpp"
#include "console/font/font.hpp"
#include "libbad/string.hpp"
#include "mem/gdt.hpp"
#include "framebuffer.hpp"
#include "libbad/color.hpp"
#include "libbad/fixed_string.hpp"
#include "limine.h"
#include "cpu/cpu.h"
#include <span>
#include <utility>


// Set the base revision to 3, this is recommended as this is the latest
// base revision described by the Limine boot protocol specification.
// See specification for further info.

__attribute__((used, section(".limine_requests")))
static volatile LIMINE_BASE_REVISION(3);


__attribute__((used, section(".limine_requests")))
static volatile struct limine_paging_mode_request limine_paging_mode = {
    .id = LIMINE_PAGING_MODE_REQUEST,
    .revision = 0,
};

static bad::string_view map_type_to_string(std::uint64_t v)
{
    switch(v)
    {
        case 0: return bad::string_view{"USABLE"};
        case 1: return bad::string_view{"RESERVED"};
        case 2: return bad::string_view{"ACPI RECLAIMABLE"};
        case 3: return bad::string_view{"ACPI_NVS"};
        case 4: return bad::string_view{"BAD MEMORY"};
        case 5: return bad::string_view{"BOOT RECLAIMABLE"};
        case 6: return bad::string_view{"EXE AND MODULES"};
        case 7: return bad::string_view{"FRAMEBUFFER"};
        case 8: return bad::string_view{"RESERVED MAPPED"};
    }
    std::unreachable();
}


// Finally, define the start and end markers for the Limine requests.
// These can also be moved anywhere, to any .c file, as seen fit.

__attribute__((used, section(".limine_requests_start")))
static volatile LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile LIMINE_REQUESTS_END_MARKER;

extern void (*__init_array[])();
extern void (*__init_array_end[])();

// Halt and catch fire function.
static void hcf(void) noexcept{
    for (;;) {
        asm ("hlt");
    }
}

// The following will be our kernel's entry point.d
// If renaming kmain() to something else, make sure to change the
// linker script accordingly.
extern "C" void kmain(void) {
    // Call global constructors.
    for (std::size_t i = 0; &__init_array[i] != __init_array_end; i++) {
        __init_array[i]();
    }
    // Ensure the bootloader actually understands our base revision (see spec).
    if (LIMINE_BASE_REVISION_SUPPORTED == false) {
        hcf();
    }

    os::mem::gdt::init();
    os::mem::phys::init();

    bad::fixed_string<32> str = "Hello, Str";
    os::console::get_console().println(str);

    str[2] = 'M';

    os::console::get_console().println(bad::to_string(-12));
    os::console::get_console().println(str.front());
    os::console::get_console().println(str.back());

    str.erase(1, 2);
    os::console::get_console().println(str.back());
    str.insert(1, 2, 's');
    os::console::get_console().println(str.back());

    str.insert(5, "iulian");
    os::console::get_console().println(str.back());


    const std::uint8_t addr_width = os::cpu::phys_address_width();
    hcf();
}
