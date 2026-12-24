
idf_component_register(
    SRCS
        "src/main.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/../../include/twai/twai.c"
    INCLUDE_DIRS
        "."
        "${CMAKE_CURRENT_LIST_DIR}/../../include"
)