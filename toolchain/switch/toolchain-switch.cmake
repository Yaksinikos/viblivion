# Nintendo Switch (libnx, aarch64): clang compiles against devkitA64's newlib, libstdc++ and libnx; devkitA64's g++
# links with libnx's switch.specs. Clang because the code needs -fms-compatibility, which GCC lacks.
#   cmake -G Ninja -B build/switch -DCMAKE_TOOLCHAIN_FILE=toolchain/switch/toolchain-switch.cmake
# Needs DEVKITPRO (default /opt/devkitpro) with devkitA64, libnx, deko3d, switch-sdl2 and switch-tools.

if(DEFINED ENV{DEVKITPRO})
    file(TO_CMAKE_PATH "$ENV{DEVKITPRO}" DEVKITPRO)
else()
    set(DEVKITPRO /opt/devkitpro)
endif()
if(NOT EXISTS "${DEVKITPRO}/libnx/switch.specs")
    message(FATAL_ERROR "No libnx under ${DEVKITPRO}; set DEVKITPRO.")
endif()
set(ENV{DEVKITPRO} "${DEVKITPRO}")   # switch.specs reads it at link time

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(NX ON CACHE BOOL "Nintendo Switch build" FORCE)

set(_a64 "${DEVKITPRO}/devkitA64")
file(GLOB _cxxdirs LIST_DIRECTORIES true "${_a64}/aarch64-none-elf/include/c++/*")
list(GET _cxxdirs 0 _cxx)

if(NOT CMAKE_C_COMPILER)
    set(CMAKE_C_COMPILER clang)
endif()
if(NOT CMAKE_CXX_COMPILER)
    set(CMAKE_CXX_COMPILER clang++)
endif()
set(CMAKE_C_COMPILER_TARGET aarch64-none-elf)
set(CMAKE_CXX_COMPILER_TARGET aarch64-none-elf)
set(CMAKE_AR "${_a64}/bin/aarch64-none-elf-ar" CACHE FILEPATH "")
set(CMAKE_RANLIB "${_a64}/bin/aarch64-none-elf-ranlib" CACHE FILEPATH "")
set(NX_LINKER "${_a64}/bin/aarch64-none-elf-g++")

# devkitA64 builds with -mtp=soft (TLS through __aarch64_read_tp), which clang lacks: emulated TLS instead, served
# by libgcc's __emutls_get_address.
set(_arch "-march=armv8-a+crc+crypto -mtune=cortex-a57 -fPIE -femulated-tls -ffunction-sections -fdata-sections")
set(_sys "-D__SWITCH__ -nostdlibinc -isystem ${_a64}/aarch64-none-elf/include -isystem ${DEVKITPRO}/libnx/include -isystem ${DEVKITPRO}/portlibs/switch/include")
set(CMAKE_C_FLAGS_INIT "${_arch} ${_sys}")
set(CMAKE_CXX_FLAGS_INIT "${_arch} -nostdinc++ -isystem ${_cxx} -isystem ${_cxx}/aarch64-none-elf ${_sys}")
# -fPIE at the link too: g++ then takes the pic multilib, whose vtables and typeinfo sit in .data.rel.ro rather than
# .rodata, which -z text (switch.specs) refuses to relocate.
set(CMAKE_EXE_LINKER_FLAGS_INIT "-fPIE -specs=${DEVKITPRO}/libnx/switch.specs -L${DEVKITPRO}/libnx/lib -L${DEVKITPRO}/portlibs/switch/lib")
# Compile flags stay off the link line: g++ rejects clang's.
set(CMAKE_C_LINK_EXECUTABLE "${NX_LINKER} <LINK_FLAGS> <OBJECTS> -o <TARGET> <LINK_LIBRARIES>")
set(CMAKE_CXX_LINK_EXECUTABLE "${NX_LINKER} <LINK_FLAGS> <OBJECTS> -o <TARGET> <LINK_LIBRARIES>")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(CMAKE_FIND_ROOT_PATH "${DEVKITPRO}/portlibs/switch" "${DEVKITPRO}/libnx")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
