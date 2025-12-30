# file(GLOB SOURCE_FILE_LIST RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/*.c ${CMAKE_CURRENT_SOURCE_DIR}/*.S ${CMAKE_CURRENT_SOURCE_DIR}/*.s)
# target_sources(${COMPONENT_NAME} PRIVATE ${SOURCE_FILE_LIST})

# # 包含子文件夹
# if(CONFIG_ARCH)
# ADD_SUBDIR(${CONFIG_ARCH})
# endif(CONFIG_ARCH)


# 先获取所有文件
file(GLOB ALL_SOURCE_FILES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/*.c)

# 如果有架构特定的实现，排除通用实现
if(CONFIG_ARCH AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${CONFIG_ARCH})
    # 获取架构特定的文件列表
    file(GLOB ARCH_FILES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} 
         ${CMAKE_CURRENT_SOURCE_DIR}/${CONFIG_ARCH}/*.c)
    
    # 从文件名提取基本名（去掉路径）
    foreach(arch_file ${ARCH_FILES})
        get_filename_component(basename ${arch_file} NAME)
        list(APPEND ARCH_BASENAMES ${basename})
    endforeach()
    
    # 过滤：如果架构目录有特定实现，排除主目录的通用实现
    foreach(file ${ALL_SOURCE_FILES})
        get_filename_component(basename ${file} NAME)
        if(basename IN_LIST ARCH_BASENAMES)
            message(STATUS "Excluding ${file} (arch-specific implementation exists)")
        else()
            list(APPEND SOURCE_FILE_LIST ${file})
        endif()
    endforeach()
    
    # 添加架构特定文件
    list(APPEND SOURCE_FILE_LIST ${ARCH_FILES})
else()
    set(SOURCE_FILE_LIST ${ALL_SOURCE_FILES})
endif()

message(STATUS "Final source files: ${SOURCE_FILE_LIST}")
target_sources(${COMPONENT_NAME} PRIVATE ${SOURCE_FILE_LIST})