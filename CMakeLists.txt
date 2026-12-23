# Clang build of the game and Havok: clang-cl on Windows, clang on Linux. Units come from the .vcproj files
# (toolchain/cmake_sources.py), as in toolchain/build_x64.py, which stays the MSVC build.
#   Windows: cmake -G Ninja -B build/clang -DCMAKE_C_COMPILER=clang-cl -DCMAKE_CXX_COMPILER=clang-cl
#            -DCMAKE_LINKER=lld-link (SDL2/OpenAL from toolchain/get_deps.py)
#   Linux:   cmake -G Ninja -B build/linux -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
#            (SDL2 and OpenAL Soft from the system; minimp3 from toolchain/deps; Vulkan headers, volk and VMA vendored)
#   Release (Linux, macOS): -DVIBLIVION_STATIC_DEPS=<toolchain/tools/build_deps.sh output>, static SDL2, OpenAL Soft and
#            glslang; macOS also -DCMAKE_OSX_DEPLOYMENT_TARGET=13.3
#   macOS:   cmake -G Ninja -B build/macos -DCMAKE_PREFIX_PATH=$(brew --prefix openal-soft)
#            (Apple clang and ld64; SDL2, OpenAL Soft, MoltenVK and shaderc from Homebrew)
#   Switch:  cmake --preset switch (devkitPro); toolchain/switch/build.sh adds deps
cmake_minimum_required(VERSION 3.20)
project(Oblivion C CXX)
if(DEFINED TES4_STATIC_DEPS AND NOT DEFINED VIBLIVION_STATIC_DEPS)   # the old name
    set(VIBLIVION_STATIC_DEPS ${TES4_STATIC_DEPS})
endif()

set(CMAKE_CXX_STANDARD 14)   # as MSVC's default; 17 adds std::byte, which clashes with the code's byte
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(VIBLIVION_SOURCES_CMAKE ${CMAKE_BINARY_DIR}/sources.cmake)
execute_process(COMMAND ${Python3_EXECUTABLE} -I ${CMAKE_SOURCE_DIR}/toolchain/cmake_sources.py
                        ${VIBLIVION_SOURCES_CMAKE}
                RESULT_VARIABLE VIBLIVION_GEN_RESULT)
if(NOT VIBLIVION_GEN_RESULT EQUAL 0)
    message(FATAL_ERROR "toolchain/cmake_sources.py failed")
endif()
include(${VIBLIVION_SOURCES_CMAKE})
file(GLOB_RECURSE VIBLIVION_VCPROJS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.vcproj)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
             ${CMAKE_SOURCE_DIR}/Oblivion.sln ${CMAKE_SOURCE_DIR}/Havok.sln ${VIBLIVION_VCPROJS})

set(SRC ${CMAKE_SOURCE_DIR}/src)
set(DEPS ${CMAKE_SOURCE_DIR}/toolchain/deps)
set(VIBLIVION_DEFINES VIBLIVION VIBLIVION_OBSE VIBLIVION_SDL)
set(VIBLIVION_VULKAN ON)
set(VIBLIVION_INCLUDES ${SRC} ${DEPS}/minimp3-48e3a08)

if(WIN32)
    set(SDL_DIR ${DEPS}/SDL2-2.30.12)
    set(OAL_DIR ${DEPS}/openal-soft-1.25.2-bin)
    # __PRFCHWINTRIN_H: SDL_endian.h would redefine clang-cl's _m_prefetch builtin.
    list(APPEND VIBLIVION_DEFINES WIN32 _WINDOWS _WIN32_WINNT=0x0601 WINVER=0x0601 __PRFCHWINTRIN_H)
    list(APPEND VIBLIVION_INCLUDES ${SDL_DIR}/include ${OAL_DIR}/include)
    set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)
    # hkBsdSocket passes void* as HWND (as in build_x64.py).
    set_property(SOURCE ${SRC}/Havok/sdk/include/common/hkbase/stream/impl/hkBsdSocket.cpp APPEND PROPERTY
                 COMPILE_DEFINITIONS NO_STRICT)
    # As build_x64.py; -fno-delayed-template-parsing shows two-phase lookup errors here before Linux does.
    set(VIBLIVION_OPTIONS /Zc:threadSafeInit- /Zc:wchar_t /Zc:forScope /GF /Gy /Oi /bigobj
        -fno-delayed-template-parsing -fno-strict-aliasing -Wno-everything)
else()
    if(NX)
        # devkitPro's switch-sdl2; OpenAL Soft from toolchain/switch/build-openal.sh (the portlib is too old).
        set(NX_PORTLIBS ${DEVKITPRO}/portlibs/switch)
        set(NX_OPENAL_DIR ${CMAKE_SOURCE_DIR}/build/openal-switch CACHE PATH "OpenAL Soft: toolchain/switch/build-openal.sh")
        set(SDL2_INCLUDE_DIRS ${NX_PORTLIBS}/include/SDL2)
        set(OPENAL_INCLUDE_DIR ${NX_OPENAL_DIR}/include)
        set(OPENAL_LIBRARY ${NX_OPENAL_DIR}/lib/libopenal.a)
        set(VIBLIVION_DEKO3D ON)
        set(VIBLIVION_VULKAN OFF)
        list(APPEND VIBLIVION_DEFINES VIBLIVION_DEKO3D)
    else()
        if(APPLE)
            set(CMAKE_FIND_FRAMEWORK LAST)   # OpenAL Soft, not Apple's deprecated OpenAL.framework (no alext.h)
        endif()
        set(VIBLIVION_STATIC_DEPS "" CACHE PATH "static SDL2, OpenAL Soft and glslang (toolchain/tools/build_deps.sh)")
        if(VIBLIVION_STATIC_DEPS)
            set(SDL2_INCLUDE_DIRS ${VIBLIVION_STATIC_DEPS}/include/SDL2)
            set(OPENAL_INCLUDE_DIR ${VIBLIVION_STATIC_DEPS}/include/AL)
            set(OPENAL_LIBRARY ${VIBLIVION_STATIC_DEPS}/lib/libopenal.a)
            if(APPLE)
                # The frameworks libSDL2.a links (sdl2-config --static-libs, saved by build_deps.sh).
                file(READ ${VIBLIVION_STATIC_DEPS}/lib/sdl2-static-libs.txt VIBLIVION_SDL2_LIBS)
                separate_arguments(VIBLIVION_SDL2_LIBS UNIX_COMMAND "${VIBLIVION_SDL2_LIBS}")
                list(FILTER VIBLIVION_SDL2_LIBS EXCLUDE REGEX "^-L|^-lSDL2$|libSDL2\\.a$")
                set(SDL2_LIBRARIES ${VIBLIVION_STATIC_DEPS}/lib/libSDL2.a ${VIBLIVION_SDL2_LIBS})
                list(APPEND OPENAL_LIBRARY "-framework CoreAudio" "-framework AudioToolbox" "-framework CoreFoundation")
            else()
                set(SDL2_LIBRARIES ${VIBLIVION_STATIC_DEPS}/lib/libSDL2.a m dl pthread rt)
            endif()
        else()
            find_package(SDL2 REQUIRED)
            find_package(OpenAL REQUIRED)
        endif()
    endif()
    # The vcprojs' WIN32 (cmake_sources.py drops it with _WIN32): Gamebryo then takes its Windows paths, which
    # Win32Compat.h covers; its other branches were never built. _WIN32 stays undefined.
    list(APPEND VIBLIVION_DEFINES WIN32)
    # OPENAL_INCLUDE_DIR ends in AL/ (FindOpenAL); the code includes <AL/al.h>.
    get_filename_component(VIBLIVION_OPENAL_PARENT ${OPENAL_INCLUDE_DIR} DIRECTORY)
    list(APPEND VIBLIVION_INCLUDES ${SDL2_INCLUDE_DIRS} ${OPENAL_INCLUDE_DIR} ${VIBLIVION_OPENAL_PARENT})
    # Win32Compat.h stands in for the Win32 API (Port/Posix/include for the system header names).
    list(PREPEND VIBLIVION_INCLUDES ${SRC}/Port/Posix/include)
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64")
        list(PREPEND VIBLIVION_INCLUDES ${SRC}/Port/Posix/include-aarch64)   # x86 intrinsics headers -> sse2neon
    endif()
    if(APPLE)
        list(PREPEND VIBLIVION_INCLUDES ${SRC}/Port/Posix/include-macos)     # glibc header names
    endif()
    if(NX)
        list(PREPEND VIBLIVION_INCLUDES ${SRC}/Port/Switch/include)
        list(APPEND VIBLIVION_DEFINES _GNU_SOURCE)   # newlib hides POSIX and GNU names under strict -std=c++NN
    endif()
    # MS compatibility as clang-cl has it (dependent-base lookup, false as a null pointer, duplicate explicit
    # instantiations); this version keeps char16_t and defines no _MSC_VER, and the GNU version keeps glibc working.
    # C units (zlib, volk) take only the MS extensions: MS compatibility drops __STDC__, which glibc needs.
    set(VIBLIVION_OPTIONS -include ${SRC}/Port/Win32Compat.h
        "$<IF:$<COMPILE_LANGUAGE:CXX>,-fms-compatibility;-fms-compatibility-version=19.40,-fms-extensions>"
        -fgnuc-version=4.2.1 -fsigned-char -fno-strict-aliasing -fwrapv
        -fno-delete-null-pointer-checks -Wno-everything -Werror=return-type)
    if(NOT APPLE AND NOT NX)
        # glibc before 2.36 (Ubuntu 22.04, the release build's base) also rejects C++ units without __STDC__.
        list(APPEND VIBLIVION_OPTIONS "$<$<COMPILE_LANGUAGE:CXX>:-D__STDC__=1>")
    endif()
    # No build-machine paths in __FILE__ or the debug info.
    list(APPEND VIBLIVION_OPTIONS -ffile-prefix-map=${CMAKE_SOURCE_DIR}/=)
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64")
        # Volatile as MSVC: acquire loads and release stores. The engine's lock-free code (hazard pointers, flags
        # spun on) was written for x86 ordering and has no fences of its own.
        list(APPEND VIBLIVION_OPTIONS -fms-volatile)
    endif()
endif()

function(viblivion_target name)
    # C files under .cpp names (zlib).
    if(${name}_C_SOURCES)
        set_source_files_properties(${${name}_C_SOURCES} PROPERTIES LANGUAGE C
                                    COMPILE_OPTIONS "$<IF:$<BOOL:${WIN32}>,/TC,-xc>")
    endif()
    target_compile_definitions(${name} PRIVATE ${VIBLIVION_DEFINES} ${${name}_DEFINES})
    target_include_directories(${name} PRIVATE ${${name}_INCLUDES} ${VIBLIVION_INCLUDES})
    target_compile_options(${name} PRIVATE ${VIBLIVION_OPTIONS})
    if(WIN32)
        target_compile_options(${name} PRIVATE $<IF:$<BOOL:${${name}_EH}>,/EHsc,/EHs-c->)
        if(NOT ${name}_RTTI)
            target_compile_options(${name} PRIVATE /GR-)
        endif()
    else()
        if(NOT ${name}_EH)
            target_compile_options(${name} PRIVATE -fno-exceptions)
        endif()
        # RTTI everywhere: units built with it take typeinfo of Havok classes, which Itanium emits only with RTTI.
    endif()
endfunction()

set(VIBLIVION_LIBS "")
foreach(p ${VIBLIVION_PROJECTS})
    if(p STREQUAL "Oblivion")
        continue()
    endif()
    add_library(${p} STATIC ${${p}_SOURCES})
    viblivion_target(${p})
    list(APPEND VIBLIVION_LIBS ${p})
endforeach()

# Movies play through the minimal LGPL FFmpeg (Bink only): toolchain/ffmpeg from tools/build_ffmpeg.py on Windows,
# toolchain/ffmpeg-linux-<arch> from tools/build_ffmpeg.sh elsewhere. Only these units see its headers.
set(VIBLIVION_FFMPEG_FILES ${SRC}/BinkFFmpeg.cpp ${SRC}/Port/MovieDecoder.cpp)
if(WIN32)
    set(FFMPEG_DIR ${CMAKE_SOURCE_DIR}/toolchain/ffmpeg)
    set(FFMPEG_INCLUDE_DIRS ${FFMPEG_DIR}/include)
    set(FFMPEG_LIBRARIES ${FFMPEG_DIR}/lib/avformat.lib ${FFMPEG_DIR}/lib/avcodec.lib ${FFMPEG_DIR}/lib/avutil.lib
        ${FFMPEG_DIR}/lib/swscale.lib)
elseif(NX)
    # Static Bink-only build: toolchain/tools/build_ffmpeg.sh switch build/ffmpeg-switch
    set(FFMPEG_DIR ${CMAKE_SOURCE_DIR}/build/ffmpeg-switch CACHE PATH "FFmpeg for Switch")
    set(FFMPEG_INCLUDE_DIRS ${FFMPEG_DIR}/include)
    set(FFMPEG_LINK_LIBRARIES ${FFMPEG_DIR}/lib/libavformat.a ${FFMPEG_DIR}/lib/libavcodec.a
        ${FFMPEG_DIR}/lib/libswscale.a ${FFMPEG_DIR}/lib/libavutil.a)
else()
    if(APPLE)
        set(VIBLIVION_FFMPEG_TARGET macos-${CMAKE_SYSTEM_PROCESSOR})
        set(VIBLIVION_SO .dylib)
    else()
        set(VIBLIVION_FFMPEG_TARGET linux-${CMAKE_SYSTEM_PROCESSOR})
        set(VIBLIVION_SO .so)
    endif()
    if(VIBLIVION_STATIC_DEPS OR APPLE)
        set(FFMPEG_DIR ${CMAKE_SOURCE_DIR}/toolchain/ffmpeg-${VIBLIVION_FFMPEG_TARGET}
            CACHE PATH "build_ffmpeg.sh prefix")
        if(NOT EXISTS ${FFMPEG_DIR}/include/libavcodec/avcodec.h)
            message(FATAL_ERROR "no FFmpeg in ${FFMPEG_DIR}: "
                "run toolchain/tools/build_ffmpeg.sh ${VIBLIVION_FFMPEG_TARGET} ${FFMPEG_DIR}")
        endif()
        set(FFMPEG_LIBRARIES ${FFMPEG_DIR}/lib/libavformat${VIBLIVION_SO} ${FFMPEG_DIR}/lib/libavcodec${VIBLIVION_SO}
            ${FFMPEG_DIR}/lib/libavutil${VIBLIVION_SO} ${FFMPEG_DIR}/lib/libswscale${VIBLIVION_SO})
        set(FFMPEG_INCLUDE_DIRS ${FFMPEG_DIR}/include)
    else()
        # Linux dev builds: the system FFmpeg (pkg_check_modules sets FFMPEG_INCLUDE_DIRS too).
        find_package(PkgConfig REQUIRED)
        pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET libavformat libavcodec libavutil libswscale)
        set(FFMPEG_LIBRARIES PkgConfig::FFMPEG)
    endif()
endif()
if(APPLE OR WIN32 OR NX OR VIBLIVION_STATIC_DEPS)
  set_property(SOURCE ${VIBLIVION_FFMPEG_FILES} APPEND PROPERTY INCLUDE_DIRECTORIES ${FFMPEG_INCLUDE_DIRS})
endif()

set(TP ${SRC}/ThirdParty)
# src/RHI, not in the vcprojs: C++17. Vulkan comes through volk; nothing links libvulkan.
# deko3d builds take only the shader generators from Vulkan/.
if(VIBLIVION_VULKAN)
    file(GLOB_RECURSE RHI_SOURCES CONFIGURE_DEPENDS ${SRC}/RHI/*.cpp)
    list(FILTER RHI_SOURCES EXCLUDE REGEX "/RHI/Deko3d/")
    list(APPEND RHI_SOURCES ${TP}/volk/volk.c)
else()
    file(GLOB RHI_SOURCES CONFIGURE_DEPENDS ${SRC}/RHI/*.cpp)
    list(APPEND RHI_SOURCES ${SRC}/RHI/Vulkan/DxsoTranslator.cpp ${SRC}/RHI/Vulkan/VkFixedFunction.cpp)
endif()
if(VIBLIVION_DEKO3D)
    file(GLOB RHI_DEKO3D_SOURCES CONFIGURE_DEPENDS ${SRC}/RHI/Deko3d/*.cpp)
    list(APPEND RHI_SOURCES ${RHI_DEKO3D_SOURCES})
endif()
add_library(RHI STATIC ${RHI_SOURCES})
set_target_properties(RHI PROPERTIES CXX_STANDARD 17)
target_compile_definitions(RHI PRIVATE ${VIBLIVION_DEFINES} ${Oblivion_DEFINES} NOMINMAX)
target_include_directories(RHI PRIVATE ${Oblivion_INCLUDES} ${VIBLIVION_INCLUDES})
if(VIBLIVION_VULKAN)
    target_compile_definitions(RHI PRIVATE VK_NO_PROTOTYPES $<$<BOOL:${WIN32}>:VK_USE_PLATFORM_WIN32_KHR>)
    target_include_directories(RHI PRIVATE ${TP}/vulkan-headers/include ${TP}/volk ${TP}/vma ${TP}/shaderc/include)
    if(VIBLIVION_STATIC_DEPS)
        target_compile_definitions(RHI PRIVATE VIBLIVION_GLSLANG)   # no shaderc to load on the player's system
        target_include_directories(RHI PRIVATE ${VIBLIVION_STATIC_DEPS}/include)
    endif()
endif()
if(VIBLIVION_DEKO3D)
    set(VIBLIVION_UAM_DIR ${CMAKE_SOURCE_DIR}/build/uam-switch CACHE PATH "libuam: toolchain/switch/build-uam.sh")
    if(EXISTS ${VIBLIVION_UAM_DIR}/lib/libuam.a)
        target_compile_definitions(RHI PRIVATE VIBLIVION_UAM)
        target_include_directories(RHI PRIVATE ${VIBLIVION_UAM_DIR}/include)
        set(VIBLIVION_UAM_LIB ${VIBLIVION_UAM_DIR}/lib/libuam.a)
        message(STATUS "deko3d: run-time shader compiles on ${VIBLIVION_UAM_LIB}")
    else()
        message(STATUS "deko3d: no ${VIBLIVION_UAM_DIR}/lib/libuam.a, shaders come only from the pack and SD cache")
    endif()
    set(VIBLIVION_UAM_LINKED "${VIBLIVION_UAM_LIB}" CACHE INTERNAL "libuam linked (package.sh ships its licence)")
    option(VIBLIVION_DEKO3D_DEBUG "link deko3d's debug build" OFF)
endif()
target_compile_options(RHI PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:${VIBLIVION_OPTIONS}>" $<$<BOOL:${WIN32}>:/EHsc>)
list(APPEND VIBLIVION_LIBS RHI)

if(NOT WIN32)
    # #pragma init_seg(lib) in these (MSVC only): their objects go first, as ELF and Mach-O run initialisers in link
    # order. The POSIX layer goes before them: game initialisers already open files, which takes its locks (Darwin
    # rejects a not yet constructed mutex where glibc accepts the zeroed one).
    set(VIBLIVION_INIT_FIRST ${SRC}/Port/Posix/Win32Posix.cpp ${SRC}/Port/Posix/FilesPosix.cpp
        ${SRC}/TESShared/Settings/XGameSetting.cpp ${SRC}/TESShared/Settings/XINISetting.cpp
        ${SRC}/TESShared/Settings/XRegSetting.cpp)
    list(REMOVE_ITEM Oblivion_SOURCES ${VIBLIVION_INIT_FIRST})
    list(PREPEND Oblivion_SOURCES ${VIBLIVION_INIT_FIRST})
endif()

if(NX)
    # Horizon.cpp is libnx code: built apart, without Win32Compat.h, whose names clash with libnx's.
    add_library(SwitchHorizon STATIC ${SRC}/Port/Switch/Horizon.cpp)
    set_target_properties(SwitchHorizon PROPERTIES CXX_STANDARD 17)
    target_include_directories(SwitchHorizon PRIVATE ${SRC})
    target_compile_definitions(SwitchHorizon PRIVATE _GNU_SOURCE)
    target_compile_options(SwitchHorizon PRIVATE -fno-exceptions -Werror=return-type)
    list(APPEND VIBLIVION_LIBS SwitchHorizon)
    list(APPEND Oblivion_SOURCES ${SRC}/Port/Switch/SwitchIni.cpp)
endif()

if(WIN32)
    add_executable(Oblivion WIN32 ${Oblivion_SOURCES} ${CMAKE_SOURCE_DIR}/build/link/Oblivion.res)
else()
    add_executable(Oblivion ${Oblivion_SOURCES})
endif()
viblivion_target(Oblivion)

if(WIN32)
    target_link_libraries(Oblivion PRIVATE ${VIBLIVION_LIBS}
        kernel32 user32 gdi32 advapi32 shell32 ole32 version winmm comctl32 wsock32 uuid dinput8 dsound dxguid
        strmiids ${SDL_DIR}/lib/x64/SDL2.lib ${OAL_DIR}/libs/Win64/OpenAL32.lib ${FFMPEG_LIBRARIES})
    target_link_options(Oblivion PRIVATE /OPT:REF /OPT:ICF /MAP /ERRORLIMIT:0)
    add_custom_command(TARGET Oblivion POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SDL_DIR}/lib/x64/SDL2.dll $<TARGET_FILE_DIR:Oblivion>/SDL2.dll
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${OAL_DIR}/bin/Win64/soft_oal.dll
                $<TARGET_FILE_DIR:Oblivion>/OpenAL32.dll
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${FFMPEG_DIR}/bin $<TARGET_FILE_DIR:Oblivion>)
elseif(APPLE)
    # ld64 resolves archives that reference each other without groups. No --wrap: Win32Compat.h renames fopen.
    # LinkFixes.cpp's folds as -alias lines, made from elf_aliases.rsp with Mach-O's leading underscore.
    file(STRINGS ${SRC}/Port/Posix/elf_aliases.rsp VIBLIVION_ELF_ALIASES)
    set(VIBLIVION_MACHO_ALIASES "")
    foreach(l ${VIBLIVION_ELF_ALIASES})
        if(l MATCHES "^--defsym=([^=]+)=(.+)$")
            string(APPEND VIBLIVION_MACHO_ALIASES "-alias _${CMAKE_MATCH_2} _${CMAKE_MATCH_1}\n")
        endif()
    endforeach()
    file(WRITE ${CMAKE_BINARY_DIR}/macho_aliases.txt "${VIBLIVION_MACHO_ALIASES}")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${SRC}/Port/Posix/elf_aliases.rsp)
    target_link_libraries(Oblivion PRIVATE ${VIBLIVION_LIBS} ${SDL2_LIBRARIES} ${OPENAL_LIBRARY} ${FFMPEG_LIBRARIES})
    if(VIBLIVION_STATIC_DEPS)
        target_link_libraries(Oblivion PRIVATE ${VIBLIVION_STATIC_DEPS}/lib/libglslang-all.a)
    endif()
    target_link_options(Oblivion PRIVATE -Wl,@${CMAKE_BINARY_DIR}/macho_aliases.txt -Wl,-dead_strip)
    # FFmpeg's dylibs (install names @rpath) go next to the binary.
    set_target_properties(Oblivion PROPERTIES INSTALL_RPATH "@executable_path" BUILD_WITH_INSTALL_RPATH ON)
    file(GLOB VIBLIVION_FFMPEG_SOS ${FFMPEG_DIR}/lib/*.*.dylib)
    # The Vulkan loader too (it finds MoltenVK through its ICD manifest); the game loads it from its own folder.
    find_library(VIBLIVION_VULKAN_LOADER NAMES vulkan.1 vulkan REQUIRED)
    add_custom_command(TARGET Oblivion POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${VIBLIVION_FFMPEG_SOS} $<TARGET_FILE_DIR:Oblivion>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${VIBLIVION_VULKAN_LOADER}
                $<TARGET_FILE_DIR:Oblivion>/libvulkan.1.dylib)
elseif(NX)
    # SDL2's EGL/GLES and libdrm_nouveau only for SDL's own video code.
    set_target_properties(Oblivion PROPERTIES OUTPUT_NAME Oblivion SUFFIX .elf)
    set(NX_DEKO3D $<IF:$<BOOL:${VIBLIVION_DEKO3D_DEBUG}>,deko3dd,deko3d>)
    target_link_libraries(Oblivion PRIVATE -Wl,--start-group ${VIBLIVION_LIBS} -Wl,--end-group
        ${FFMPEG_LINK_LIBRARIES} ${VIBLIVION_UAM_LIB} ${OPENAL_LIBRARY}
        -Wl,--start-group SDL2 EGL glapi drm_nouveau GLESv2 ${NX_DEKO3D} nx -Wl,--end-group stdc++ m)
    target_link_options(Oblivion PRIVATE -Wl,--wrap=pthread_create
        -Wl,--wrap=fopen -Wl,@${SRC}/Port/Posix/elf_aliases.rsp -Wl,-Map,Oblivion.map)

    # .nro: nacp, icon and romfs (the ini preset); game data stays on the SD card.
    set(NX_TOOLS ${DEVKITPRO}/tools/bin)
    set(NX_VERSION "0.1.0" CACHE STRING "Version shown in the homebrew menu")
    set(NX_ROMFS ${CMAKE_BINARY_DIR}/romfs)
    set(NX_ICON ${CMAKE_SOURCE_DIR}/toolchain/switch/icon.jpg)
    add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/Oblivion.nacp
        COMMAND ${NX_TOOLS}/nacptool --create "Oblivion" "Bethesda / new-coke" "${NX_VERSION}" ${CMAKE_BINARY_DIR}/Oblivion.nacp
        VERBATIM)
    file(GLOB_RECURSE NX_GLYPHS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/toolchain/glyphs/*.dds)
    set(NX_ROMFS_COMMANDS "")
    set(NX_ROMFS_DEPENDS "")
    if(VIBLIVION_DEKO3D)
        # Same clang for dksh_pack: GCC's cpuid.h clashes with Win32Compat.h.
        set(VIBLIVION_DKSH_PACK ${CMAKE_SOURCE_DIR}/build/dksh.pack CACHE FILEPATH "deko3d shader pack for romfs")
        set(VIBLIVION_GAME_DIR "$ENV{OBLIVION_DIR}" CACHE PATH "game folder for the shader precompile")
        set(NX_DKSH_TOOL ${CMAKE_SOURCE_DIR}/toolchain/tools/dksh_pack/build.py)
        set(NX_MANIFEST ${CMAKE_SOURCE_DIR}/toolchain/switch/pipelines.manifest)
        set(NX_UAM ${VIBLIVION_UAM_DIR}/bin/uam)
        if(NOT EXISTS ${NX_UAM} AND EXISTS ${NX_TOOLS}/uam)
            message(WARNING "dksh.pack: no ${NX_UAM}, using devkitPro's uam, whose dual issue breaks some shaders on "
                "hardware; run toolchain/switch/build-uam.sh")
            set(NX_UAM ${NX_TOOLS}/uam)
        endif()
        if(EXISTS ${NX_DKSH_TOOL} AND EXISTS ${NX_UAM})
            set(NX_DKSH_ARGS --uam ${NX_UAM} --manifest ${NX_MANIFEST} --out ${VIBLIVION_DKSH_PACK})
            set(NX_DKSH_INPUTS ${NX_DKSH_TOOL})
            if(VIBLIVION_GAME_DIR AND EXISTS "${VIBLIVION_GAME_DIR}/Data/Shaders")
                file(GLOB NX_SDP CONFIGURE_DEPENDS "${VIBLIVION_GAME_DIR}/Data/Shaders/*.sdp")
                list(APPEND NX_DKSH_ARGS --shaders "${VIBLIVION_GAME_DIR}/Data/Shaders")
                list(APPEND NX_DKSH_INPUTS ${NX_SDP})
            else()
                message(STATUS "dksh.pack: fixed-function shaders only (set OBLIVION_DIR for the game's)")
            endif()
            # The port's DkShaderMisses GLSL, plus VIBLIVION_DKSH_GLSL folders.
            set(VIBLIVION_DKSH_GLSL "" CACHE STRING "extra GLSL folders for dksh.pack (;-separated)")
            foreach(_dir ${CMAKE_SOURCE_DIR}/toolchain/switch/dksh-glsl ${VIBLIVION_DKSH_GLSL})
                if(IS_DIRECTORY ${_dir})
                    file(GLOB _glsl CONFIGURE_DEPENDS ${_dir}/*.vert ${_dir}/*.frag)
                    list(APPEND NX_DKSH_ARGS --glsl ${_dir})
                    list(APPEND NX_DKSH_INPUTS ${_glsl})
                endif()
            endforeach()
            add_custom_command(OUTPUT ${VIBLIVION_DKSH_PACK}
                COMMAND ${CMAKE_COMMAND} -E env CXX=${CMAKE_CXX_COMPILER} ${Python3_EXECUTABLE} -I ${NX_DKSH_TOOL}
                        --out ${CMAKE_BINARY_DIR}/dksh_pack --depfile ${CMAKE_BINARY_DIR}/dksh_pack.d
                        --dep-target ${VIBLIVION_DKSH_PACK} -- ${NX_DKSH_ARGS}
                DEPENDS ${NX_DKSH_INPUTS} ${NX_MANIFEST} ${NX_UAM}
                DEPFILE ${CMAKE_BINARY_DIR}/dksh_pack.d
                COMMENT "Compiling shaders to dksh.pack"
                VERBATIM)
            add_custom_target(dksh_pack DEPENDS ${VIBLIVION_DKSH_PACK})
            list(APPEND NX_ROMFS_DEPENDS ${VIBLIVION_DKSH_PACK})
        elseif(EXISTS ${VIBLIVION_DKSH_PACK})
            list(APPEND NX_ROMFS_DEPENDS ${VIBLIVION_DKSH_PACK})
        else()
            message(STATUS "dksh.pack: none (no toolchain/tools/dksh_pack or uam)")
        endif()
        file(WRITE ${CMAKE_BINARY_DIR}/copy_if_exists.cmake
            "if(EXISTS \"\${FROM}\")\n"
            "    execute_process(COMMAND \"\${CMAKE_COMMAND}\" -E copy \"\${FROM}\" \"\${TO}\")\n"
            "endif()\n")
        set(NX_ROMFS_COMMANDS COMMAND ${CMAKE_COMMAND} -DFROM=${VIBLIVION_DKSH_PACK} -DTO=${NX_ROMFS}/dksh.pack
            -P ${CMAKE_BINARY_DIR}/copy_if_exists.cmake)
    endif()
    add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/Oblivion.nro
        COMMAND ${CMAKE_COMMAND} -E rm -rf ${NX_ROMFS}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NX_ROMFS}
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/toolchain/switch/preset.txt ${NX_ROMFS}/preset.txt
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/toolchain/glyphs ${NX_ROMFS}/Glyphs
        ${NX_ROMFS_COMMANDS}
        COMMAND ${NX_TOOLS}/elf2nro $<TARGET_FILE:Oblivion> ${CMAKE_BINARY_DIR}/Oblivion.nro --icon=${NX_ICON}
                --nacp=${CMAKE_BINARY_DIR}/Oblivion.nacp --romfsdir=${NX_ROMFS}
        DEPENDS Oblivion ${CMAKE_BINARY_DIR}/Oblivion.nacp ${NX_ICON} ${CMAKE_SOURCE_DIR}/toolchain/switch/preset.txt
                ${NX_GLYPHS} ${NX_ROMFS_DEPENDS}
        VERBATIM)
    add_custom_target(nro ALL DEPENDS ${CMAKE_BINARY_DIR}/Oblivion.nro)
else()
    # Libraries reference each other in both directions (the vcproj build links them as one set).
    target_link_libraries(Oblivion PRIVATE -Wl,--start-group ${VIBLIVION_LIBS} -Wl,--end-group
        ${SDL2_LIBRARIES} ${OPENAL_LIBRARY} ${FFMPEG_LIBRARIES} pthread dl)
    # LinkFixes.cpp's folds as --defsym lines (toolchain/tools/gen_elf_aliases.py).
    target_link_options(Oblivion PRIVATE -fuse-ld=lld -Wl,--error-limit=0 -Wl,--wrap=fopen -Wl,@${SRC}/Port/Posix/elf_aliases.rsp
        -Wl,--disable-new-dtags)   # DT_RPATH: $ORIGIN also serves FFmpeg's libraries loading each other
    if(VIBLIVION_STATIC_DEPS)
        # Release: nothing beyond glibc and the FFmpeg libraries beside it (toolchain/linux/check-deps.sh).
        target_link_libraries(Oblivion PRIVATE ${VIBLIVION_STATIC_DEPS}/lib/libglslang-all.a)
        target_link_options(Oblivion PRIVATE -static-libstdc++ -static-libgcc -Wl,-z,noexecstack)
    endif()
    # FFmpeg's shared libraries go next to the binary, found through $ORIGIN.
    set_target_properties(Oblivion PROPERTIES INSTALL_RPATH "$ORIGIN" BUILD_WITH_INSTALL_RPATH ON)
    file(GLOB VIBLIVION_FFMPEG_SOS ${FFMPEG_DIR}/lib/*.so.*)
    add_custom_command(TARGET Oblivion POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${VIBLIVION_FFMPEG_SOS} $<TARGET_FILE_DIR:Oblivion>)
endif()
if(NOT NX)
    # Controller prompt glyphs (GamepadUI::GlyphTexture) beside the binary; the Switch carries them in romfs.
    # Its own target, so new glyphs are copied without the binary relinking.
    add_custom_target(glyphs ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/toolchain/glyphs $<TARGET_FILE_DIR:Oblivion>/Glyphs
        DEPENDS Oblivion)
endif()

if(NX)
    return()   # the rest builds host tools
endif()

# Build-time SPIR-V of the game's shader packages into VkShaders next to the binary, as build_x64.py does, so a first
# launch compiles nothing. Needs the game data (VIBLIVION_GAME_DIR, default $OBLIVION_DIR); skipped without it.
set(VIBLIVION_GAME_DIR "$ENV{OBLIVION_DIR}" CACHE PATH "game folder for the shader precompile")
add_executable(shader_precompile ${CMAKE_SOURCE_DIR}/toolchain/tools/shader_precompile/shader_precompile.cpp
    ${SRC}/RHI/Vulkan/DxsoTranslator.cpp ${SRC}/RHI/Vulkan/ShaderCompiler.cpp)
set_target_properties(shader_precompile PROPERTIES CXX_STANDARD 17)
target_include_directories(shader_precompile PRIVATE ${SRC}/RHI/Vulkan ${TP}/shaderc/include)
target_compile_definitions(shader_precompile PRIVATE NOMINMAX)
if(WIN32)
    target_compile_options(shader_precompile PRIVATE /EHsc)
elseif(APPLE)
    # shaderc loads at run time from next to the binaries (dyld does not search Homebrew's lib for bare names).
    find_library(VIBLIVION_SHADERC NAMES shaderc_shared REQUIRED)
    add_custom_command(TARGET shader_precompile POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${VIBLIVION_SHADERC}
                $<TARGET_FILE_DIR:shader_precompile>/libshaderc_shared.1.dylib)
else()
    target_link_libraries(shader_precompile PRIVATE dl pthread)
    target_link_options(shader_precompile PRIVATE -fuse-ld=lld)
endif()
if(VIBLIVION_GAME_DIR AND EXISTS "${VIBLIVION_GAME_DIR}/Data/Shaders")
    file(GLOB VIBLIVION_SHADER_PACKAGES CONFIGURE_DEPENDS "${VIBLIVION_GAME_DIR}/Data/Shaders/*.sdp")
    set(VIBLIVION_VKSHADERS ${CMAKE_BINARY_DIR}/VkShaders)
    add_custom_command(OUTPUT ${VIBLIVION_VKSHADERS}/stamp.txt
        COMMAND ${CMAKE_COMMAND} -E rm -rf ${VIBLIVION_VKSHADERS}
        COMMAND $<TARGET_FILE:shader_precompile> "${VIBLIVION_GAME_DIR}/Data/Shaders" ${VIBLIVION_VKSHADERS}
        COMMAND ${CMAKE_COMMAND} -E touch ${VIBLIVION_VKSHADERS}/stamp.txt
        DEPENDS shader_precompile ${VIBLIVION_SHADER_PACKAGES}
        COMMENT "Precompiling the game's shaders to SPIR-V")
    add_custom_target(VkShaders ALL DEPENDS ${VIBLIVION_VKSHADERS}/stamp.txt)
else()
    message(STATUS "shader precompile skipped (set OBLIVION_DIR or VIBLIVION_GAME_DIR to the game folder)")
endif()
