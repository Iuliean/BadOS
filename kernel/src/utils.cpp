#include "utils.hpp"
#include "console/console.hpp"
#include "libbad/memory.hpp"
#include "libbad/string.hpp"

[[noreturn]]
static void hcf(void) noexcept
{
    for (;;) {
        asm ("hlt");
    }
}

constexpr char g_panic_message_start[]{"Panic at: "};

namespace utils
{

    void panic(std::source_location location)
    {
        char message[256];
        char* iter = message;

        ::bad::memcpy(iter, g_panic_message_start, sizeof(g_panic_message_start));
        iter += sizeof(g_panic_message_start) - 1;

        ::bad::memcpy(iter, location.file_name(), ::bad::strlen(location.file_name()));
        iter += ::bad::strlen(location.file_name());

        ::bad::memcpy(iter, ": ", 2);
        iter += 2;

        const auto line = ::bad::to_string(location.line());
        ::bad::memcpy(iter, line.data(), line.size());

        ::os::console::get_console().println(message);
        ::hcf();
    }
}