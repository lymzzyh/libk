cmake_minimum_required(VERSION 3.19)

set(CMAKE_GENERATOR "Unix Makefiles")

set(COMPONENT_NAME k)

macro(ADD_SUBDIR subdir)
    string(REGEX REPLACE "/$" "" CURRENT_FOLDER_ABSOLUTE ${CMAKE_CURRENT_SOURCE_DIR})
    if(EXISTS ${CURRENT_FOLDER_ABSOLUTE}/${subdir}/CMakeLists.txt)
        add_subdirectory(${subdir})
    endif()
endmacro()

project(${COMPONENT_NAME} C ASM CXX)

add_library(${COMPONENT_NAME} STATIC version.c)

ADD_SUBDIR(src)

make_directory(${CMAKE_CURRENT_BINARY_DIR}/include/bits)

add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/include/bits/syscall.h
                    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/arch/${OS_ARCH}/bits
                    COMMAND cp syscall.h.in ${CMAKE_CURRENT_BINARY_DIR}/include/bits/syscall.h
                    COMMAND sed -n -e s/__NR_/SYS_/p < syscall.h.in >> ${CMAKE_CURRENT_BINARY_DIR}/include/bits/syscall.h
                    )

add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/include/bits/alltypes.h
                    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                    COMMAND sed -f tools/mkalltypes.sed include/arch/${OS_ARCH}/bits/alltypes.h.in include/alltypes.h.in > ${CMAKE_CURRENT_BINARY_DIR}/include/bits/alltypes.h
                    )

set(LIBK_GENERATED_HEADERS
    ${CMAKE_CURRENT_BINARY_DIR}/include/bits/alltypes.h
    ${CMAKE_CURRENT_BINARY_DIR}/include/bits/syscall.h
)

add_custom_target(libk_headers DEPENDS ${LIBK_GENERATED_HEADERS})

set_property(TARGET libk_headers APPEND PROPERTY
    ADDITIONAL_CLEAN_FILES ${LIBK_GENERATED_HEADERS}
)

# libk 自身依赖 headers
add_dependencies(${COMPONENT_NAME} libk_headers)


generate_git_version(
    "libk"
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}/git_version.h
)

add_dependencies(${COMPONENT_NAME} ${GIT_VERSION_TARGET})


target_compile_definitions(${COMPONENT_NAME} PRIVATE -D_XOPEN_SOURCE=700)
target_compile_options(${COMPONENT_NAME} PRIVATE -std=c99)
target_compile_options(${COMPONENT_NAME} PRIVATE -ffreestanding)
target_compile_options(${COMPONENT_NAME} PRIVATE -nostdinc -Wno-incompatible-pointer-types)
target_compile_options(${COMPONENT_NAME} PRIVATE -Wno-incompatible-pointer-types)
target_compile_options(${COMPONENT_NAME} PRIVATE -Wa,--noexecstack)

target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include/arch/${OS_ARCH})
target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include/arch/generic)
target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/internal)
target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/include)
target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/include)
target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
target_include_directories(${COMPONENT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(${COMPONENT_NAME} PRIVATE m)

# 获取 arch 和 generic 目录下的所有头文件
file(GLOB ARCH_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/include/arch/${OS_ARCH}/bits/*.h")
file(GLOB GENERIC_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/include/arch/generic/bits/*.h")

# 创建一个映射，用于记录已处理的文件名
set(PROCESSED_HEADERS)

# 安装 arch 目录下的所有头文件
foreach(ARCH_FILE ${ARCH_HEADERS})
    get_filename_component(FILENAME "${ARCH_FILE}" NAME)
    list(APPEND PROCESSED_HEADERS "${FILENAME}")
    install(FILES "${ARCH_FILE}" 
        DESTINATION libk/include/bits
        COMPONENT ${COMPONENT_NAME}
    )
endforeach()

# 安装 generic 目录下的头文件，如果它们未在 arch 中出现
foreach(GENERIC_FILE ${GENERIC_HEADERS})
    get_filename_component(FILENAME "${GENERIC_FILE}" NAME)
    list(FIND PROCESSED_HEADERS "${FILENAME}" INDEX)
    if(INDEX EQUAL -1)
    install(FILES "${GENERIC_FILE}" 
        DESTINATION libk/include/bits
        COMPONENT ${COMPONENT_NAME}
        )
    endif()
endforeach()

install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/include
        DESTINATION libk
        COMPONENT ${COMPONENT_NAME}
        FILES_MATCHING
        PATTERN "*.h"
        )
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include
        DESTINATION libk
        COMPONENT ${COMPONENT_NAME}
        FILES_MATCHING
        PATTERN "*.h"
        PATTERN "*/arch" EXCLUDE
        )
install(TARGETS ${COMPONENT_NAME} DESTINATION libk/libs COMPONENT ${COMPONENT_NAME})

os_register_component(${COMPONENT_NAME})

add_library(libk_interface INTERFACE)

# ---- 公共 include 路径 ----
target_include_directories(libk_interface INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/arch/${OS_ARCH}
    ${CMAKE_CURRENT_SOURCE_DIR}/include/arch/generic
    ${CMAKE_CURRENT_BINARY_DIR}/include
)

message(STATUS "libk_interface OS_ARCH=${OS_ARCH} PATH ${CMAKE_CURRENT_SOURCE_DIR}/include/arch/${OS_ARCH}/")
target_link_libraries(os_common_interface INTERFACE libk_interface)

add_dependencies(libk_interface libk_headers)
