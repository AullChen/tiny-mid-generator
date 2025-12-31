# 添加测试文件
file(GLOB TEST_FILES "*.tiny")

# 为每个测试文件创建测试
foreach(TEST_FILE ${TEST_FILES})
    get_filename_component(TEST_NAME ${TEST_FILE} NAME_WE)
    add_test(
        NAME ${TEST_NAME}
        COMMAND $<TARGET_FILE:tiny_gen> ${TEST_FILE}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    )
endforeach()