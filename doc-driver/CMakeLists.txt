add_library(docdriver STATIC
    document_driver.cpp
)

target_compile_features(docdriver PRIVATE cxx_std_20)

target_include_directories(docdriver
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(docdriver
    PUBLIC
        chess_logic
    PRIVATE
        nlohmann_json::nlohmann_json
)