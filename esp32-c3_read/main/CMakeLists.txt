idf_component_register(
    SRCS
        "src/main.cpp"

    INCLUDE_DIRS
        "."
        "${CMAKE_CURRENT_LIST_DIR}/../../include"
    REQUIRES driver
)
