# P00 engine evaluation build: one headless harness executable per candidate
# libretro core, plus (Android only) the core as a shared library so that the
# 16 KB page alignment of shipped .so files can be checked.
#
# Sources come from third_party_eval/ (fetched at pinned commits by
# fetch_cores.sh, never committed). Build flags mirror each core's own
# jni/Android.mk; optional features (NTSC filter, HD packs, zlib) are disabled
# identically on every platform so host and Android builds are comparable.
cmake_minimum_required(VERSION 3.22)
project(retroduo_engine_eval C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 11)
set(EVAL_SRC "${CMAKE_CURRENT_LIST_DIR}/../../third_party_eval" CACHE PATH "Fetched cores")
get_filename_component(EVAL_SRC "${EVAL_SRC}" ABSOLUTE)
option(EVAL_ASAN "Build with AddressSanitizer" OFF)

if(MSVC)
  add_compile_definitions(_CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS NOMINMAX)
  add_compile_options(/W1 /utf-8 /EHsc)
  if(EVAL_ASAN)
    add_compile_options(/fsanitize=address /Zi)
    add_link_options(/INCREMENTAL:NO /DEBUG)
  endif()
else()
  add_compile_options(-w)
  if(EVAL_ASAN)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
  endif()
endif()
if(ANDROID)
  add_compile_definitions(ANDROID)
  # Required for Android 15+ devices with 16 KB pages (NDK r28 default, kept explicit).
  add_link_options("-Wl,-z,max-page-size=16384")
endif()

set(HARNESS_SRC "${CMAKE_CURRENT_LIST_DIR}/harness/retroduo_headless.c")
set(LIBRETRO_API_INC "${EVAL_SRC}/libretro-common/include")

# add_candidate(<name> <sources> <includes> <defines>)
function(add_candidate name sources includes defines)
  add_library(core_${name} STATIC ${sources})
  target_include_directories(core_${name} PRIVATE ${includes})
  target_compile_definitions(core_${name} PRIVATE ${defines})
  set_target_properties(core_${name} PROPERTIES POSITION_INDEPENDENT_CODE ON)

  add_executable(headless_${name} ${HARNESS_SRC})
  target_include_directories(headless_${name} PRIVATE ${LIBRETRO_API_INC})
  target_compile_definitions(headless_${name} PRIVATE HARNESS_CORE_LABEL="${name}")
  target_link_libraries(headless_${name} PRIVATE core_${name})
  if(NOT MSVC)
    target_link_libraries(headless_${name} PRIVATE m)
  endif()

  if(ANDROID)
    add_library(retro_${name} SHARED ${sources})
    target_include_directories(retro_${name} PRIVATE ${includes})
    target_compile_definitions(retro_${name} PRIVATE ${defines})
  endif()
endfunction()

# ---------------------------------------------------------------- FCEUmm
set(FC "${EVAL_SRC}/fceumm/src")
if(EXISTS "${FC}/fceu.c")
  set(FC_COMM "${FC}/drivers/libretro/libretro-common")
  file(GLOB FC_BOARDS "${FC}/boards/*.c")
  file(GLOB FC_INPUT "${FC}/input/*.c")
  set(FC_SRC ${FC_BOARDS} ${FC_INPUT})
  foreach(f drivers/libretro/libretro.c drivers/libretro/libretro_dipswitch.c cart.c
            cheat.c crc32.c fceu-endian.c fceu-memory.c fceu.c fds.c fds_apu.c file.c
            filter.c general.c input.c md5.c nsf.c palette.c ppu.c sound.c state.c
            video.c vsuni.c ines.c unif.c x6502.c)
    list(APPEND FC_SRC "${FC}/${f}")
  endforeach()
  foreach(f compat/compat_posix_string.c compat/compat_snprintf.c compat/compat_strcasestr.c
            compat/compat_strl.c compat/fopen_utf8.c encodings/encoding_utf.c
            file/file_path.c file/file_path_io.c streams/file_stream.c
            streams/file_stream_transforms.c string/stdstring.c time/rtime.c
            vfs/vfs_implementation.c)
    list(APPEND FC_SRC "${FC_COMM}/${f}")
  endforeach()
  add_candidate(fceumm "${FC_SRC}"
    "${FC}/drivers/libretro;${FC_COMM}/include;${FC};${FC}/input;${FC}/boards"
    "__LIBRETRO__;PATH_MAX=1024;FCEU_VERSION_NUMERIC=9900;FRONTEND_SUPPORTS_RGB565;PSS_STYLE=1")
endif()

# -------------------------------------------------------------- QuickNES
set(QN "${EVAL_SRC}/quicknes")
if(EXISTS "${QN}/Makefile.common")
  # Lines end with "\" continuations, which would escape CMake list
  # separators: match over the whole file instead of per line.
  file(READ "${QN}/Makefile.common" QN_MK)
  string(REGEX MATCHALL "\\$\\(CORE_DIR\\)/[A-Za-z0-9_/.]+\\.cpp" QN_REFS "${QN_MK}")
  set(QN_SRC "")
  foreach(ref ${QN_REFS})
    string(REPLACE "$(CORE_DIR)" "${QN}" path "${ref}")
    list(APPEND QN_SRC "${path}")
  endforeach()
  list(LENGTH QN_SRC QN_COUNT)
  message(STATUS "QuickNES sources: ${QN_COUNT}")
  # NO_UNALIGNED_ACCESS (Android.mk) relies on GCC's __attribute((packed)):
  # GCC/Clang only. It changes the load method, not the emulated result.
  set(QN_DEFS "__LIBRETRO__")
  if(NOT MSVC)
    list(APPEND QN_DEFS NO_UNALIGNED_ACCESS)
  endif()
  add_candidate(quicknes "${QN_SRC}"
    "${QN};${QN}/nes_emu;${QN}/libretro;${QN}/libretro/libretro-common/include"
    "${QN_DEFS}")
endif()

# -------------------------------------------------------------- Nestopia
set(NS "${EVAL_SRC}/nestopia-libretro")
if(EXISTS "${NS}/libretro/Makefile.common")
  file(STRINGS "${NS}/libretro/Makefile.common" NS_LINES REGEX "^SOURCES_(C|CXX) \\+= ")
  set(NS_SRC "")
  foreach(line ${NS_LINES})
    string(REGEX REPLACE "^SOURCES_(C|CXX) \\+= " "" path "${line}")
    string(STRIP "${path}" path)
    string(REPLACE "$(LIBRETRO_COMM_DIR)" "${NS}/libretro/libretro-common" path "${path}")
    string(REPLACE "$(CORE_DIR)" "${NS}" path "${path}")
    list(APPEND NS_SRC "${path}")
  endforeach()
  add_candidate(nestopia "${NS_SRC}"
    "${NS}/libretro;${NS};${NS}/libretro/libretro-common/include"
    "__LIBRETRO__;NST_NO_ZLIB")
  if(NOT MSVC)
    # Same as upstream jni/Android.mk.
    target_compile_options(core_nestopia PRIVATE -Wno-c++11-narrowing)
    if(TARGET retro_nestopia)
      target_compile_options(retro_nestopia PRIVATE -Wno-c++11-narrowing)
    endif()
  endif()
endif()
