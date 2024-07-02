cmake_minimum_required(VERSION 3.10)

set(CMAKE_GENERATOR "Unix Makefiles")

set(TOOLCHAIN_PREFIX armv8-intewell-eabihf-)
    set(CMAKE_C_COMPILER ${TOOLCHAIN_PREFIX}gcc CACHE STRING "target" FORCE)
    set(CMAKE_ASM_COMPILER ${TOOLCHAIN_PREFIX}gcc CACHE STRING "target" FORCE)
    set(CMAKE_OBJDUMP  ${TOOLCHAIN_PREFIX}objdump CACHE STRING "target" FORCE)
    SET(CMAKE_CXX_COMPILER ${TOOLCHAIN_PREFIX}g++ CACHE STRING "target" FORCE)
    SET(CMAKE_OBJCOPY ${TOOLCHAIN_PREFIX}objcopy CACHE STRING "target" FORCE)
    SET(CMAKE_AR ${TOOLCHAIN_PREFIX}ar CACHE STRING "target" FORCE)
    SET(CMAKE_AS ${TOOLCHAIN_PREFIX}as CACHE STRING "target" FORCE)
    SET(CMAKE_LD  ${TOOLCHAIN_PREFIX}ld CACHE STRING "target" FORCE)
    SET(CMAKE_NM ${TOOLCHAIN_PREFIX}nm CACHE STRING "target" FORCE)
    SET(CMAKE_RANLIB ${TOOLCHAIN_PREFIX}ranlib CACHE STRING "target" FORCE)
    SET(CMAKE_STRIP  ${TOOLCHAIN_PREFIX}strip CACHE STRING "target" FORCE)

if (POLICY CMP0076)
  cmake_policy(SET CMP0076 NEW)
endif()

set(COMPONENT_NAME k)

macro(ADD_SUBDIR subdir)
    string(REGEX REPLACE "/$" "" CURRENT_FOLDER_ABSOLUTE ${CMAKE_CURRENT_SOURCE_DIR})
    if(EXISTS ${CURRENT_FOLDER_ABSOLUTE}/${subdir}/CMakeLists.txt)
        add_subdirectory(${subdir})
    endif()
endmacro()

project(${COMPONENT_NAME} C ASM CXX)

add_library(${COMPONENT_NAME} STATIC)

ADD_SUBDIR(src)

make_directory(${CMAKE_CURRENT_BINARY_DIR}/include/bits)

add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/include/bits/syscall.h
                    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/arch/${CONFIG_ARCH}/bits
                    COMMAND cp syscall.h.in ${CMAKE_CURRENT_BINARY_DIR}/include/bits/syscall.h
                    COMMAND sed -n -e s/__NR_/SYS_/p < syscall.h.in >> ${CMAKE_CURRENT_BINARY_DIR}/include/bits/syscall.h
                    )

add_custom_target(syscall.h DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/include/bits/syscall.h)

set_property(TARGET syscall.h APPEND PROPERTY ADDITIONAL_CLEAN_FILES ${CMAKE_CURRENT_BINARY_DIR}/include/bits/syscall.h)


add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/include/bits/alltypes.h
                    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                    COMMAND sed -f tools/mkalltypes.sed include/arch/${CONFIG_ARCH}/bits/alltypes.h.in include/alltypes.h.in > ${CMAKE_CURRENT_BINARY_DIR}/include/bits/alltypes.h
                    )

add_custom_target(alltypes.h DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/include/bits/alltypes.h)

set_property(TARGET alltypes.h APPEND PROPERTY ADDITIONAL_CLEAN_FILES ${CMAKE_CURRENT_BINARY_DIR}/include/bits/alltypes.h)



target_compile_definitions(${COMPONENT_NAME} PRIVATE -D_XOPEN_SOURCE=700)
target_compile_options(${COMPONENT_NAME} PRIVATE -std=c99)
target_compile_options(${COMPONENT_NAME} PRIVATE -ffreestanding)
target_compile_options(${COMPONENT_NAME} PRIVATE -nostdinc -Wno-incompatible-pointer-types)
target_compile_options(${COMPONENT_NAME} PRIVATE -Wno-incompatible-pointer-types)

add_dependencies(${COMPONENT_NAME} alltypes.h syscall.h)

target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include/arch/${CONFIG_ARCH})
target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include/arch/generic)
target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/internal)
target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/include)
target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/include)
target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/arch/${CONFIG_ARCH}/bits
        DESTINATION ${CMAKE_BINARY_DIR}/libk/include
        COMPONENT ${COMPONENT_NAME}
        FILES_MATCHING
        PATTERN "*.h"
        )
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/arch/generic/bits
        DESTINATION ${CMAKE_BINARY_DIR}/libk/include
        COMPONENT ${COMPONENT_NAME}
        FILES_MATCHING
        PATTERN "*.h"
        )
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/include
        DESTINATION ${CMAKE_BINARY_DIR}/libk
        COMPONENT ${COMPONENT_NAME}
        FILES_MATCHING
        PATTERN "*.h"
        )
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include
        DESTINATION ${CMAKE_BINARY_DIR}/libk
        COMPONENT ${COMPONENT_NAME}
        FILES_MATCHING
        PATTERN "*.h"
        PATTERN "arch" EXCLUDE
        )
install(TARGETS ${COMPONENT_NAME} DESTINATION ${CMAKE_BINARY_DIR}/libk/libs COMPONENT ${COMPONENT_NAME})

