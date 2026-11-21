project (kernel CXX ASM)

add_executable(kernel
    src/kmain.cpp
    src/framebuffer.cpp

    src/cpu/cpu.s
    
    src/mem/gdt.cpp
    src/mem/physical.cpp
    
    src/console/console.cpp
    src/console/font/font.cpp

    include/utils.hpp
    include/framebuffer.hpp

    include/mem/gdt.hpp
    include/mem/physical.hpp
    include/mem/allocators/freelist.hpp

    include/cpu/cpu.h
    
    include/console/console.hpp
    include/console/font/font.hpp
)


target_compile_options(kernel PRIVATE
    "-ffreestanding"
    "-fno-asynchronous-unwind-tables"
    "-g3"
    "-Wall"
    "-Wextra"
    "-fno-exceptions"
    "-fno-rtti"
    "-mcmodel=large"
    "-mabi=sysv"
)

target_link_options(kernel PRIVATE
    "-ffreestanding"
    "-nostdlib"
    "-nostartfiles"
    "-nodefaultlibs"
    -T ${CMAKE_SOURCE_DIR}/toolchain/linker.ld
)

target_include_directories(kernel PRIVATE ${limine_INCLUDE_DIR} include)
target_link_libraries(kernel
    PRIVATE fonts
    libbad
)

install(TARGETS kernel DESTINATION ${ISO_SYSROOT}/boot)
