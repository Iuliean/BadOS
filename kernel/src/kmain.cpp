#include <cstddef>
#include <cstdint>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <mem/physical.hpp>
#include "console/console.hpp"
#include "console/font/font.hpp"
#include "libbad/debugger.hpp"
#include "libbad/string.hpp"
#include "libbad/utility.hpp"
#include "mem/gdt.hpp"
#include "framebuffer.hpp"
#include "libbad/color.hpp"
#include "libbad/fixed_string.hpp"
#include "limine.h"
#include "cpu/cpu.h"
#include "mem/memory.hpp"
#include "mem/virt.hpp"
#include "utils.hpp"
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
    .response{},
    .mode{},
    .max_mode {},
    .min_mode{}
};


// Finally, define the start and end markers for the Limine requests.
// These can also be moved anywhere, to any .c file, as seen fit.

__attribute__((used, section(".limine_requests_start")))
static volatile LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile LIMINE_REQUESTS_END_MARKER;

extern void (*__init_array[])();
extern void (*__init_array_end[])();

void assert_handler([[maybe_unused]] std::source_location location)
{
    ::utils::panic();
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
        ::utils::panic();
    }
    const auto cpu_info = ::os::cpu::cpu_info();

    ::os::console::get_console().println("CPU vendor: " + cpu_info.vendor_id);
    ::os::console::get_console().println("Max CPUID leaf: " + ::bad::to_string(cpu_info.max_leaf));

    ::os::console::get_console().println(::os::cpu::is_lass_supported() ? "true" : "false" );

    ::os::mem::gdt::init();
    ::os::mem::phys::init(os::mem::page_size::_4k);
    ::os::mem::virt::init();

    ::utils::panic();
}
