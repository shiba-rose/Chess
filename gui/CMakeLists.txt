
add_library(fltk_wrapper STATIC
    fltk_wrapper/Graph.cpp
    fltk_wrapper/GUI.cpp
    fltk_wrapper/Window.cpp
    fltk_wrapper/ResizableWindow.cpp
    fltk_wrapper/DialogWindow.cpp
)
 
target_include_directories(fltk_wrapper PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/fltk_wrapper
    ${FLTK_INCLUDE_DIR}
)
 
target_link_directories(fltk_wrapper PUBLIC
    ${FLTK_INCLUDE_DIR}/../lib
)
 
target_link_libraries(fltk_wrapper PUBLIC
    ${FLTK_LIBRARIES}
    fltk_jpeg
    fltk_png
    fltk_z
)
 
if(WIN32)
    target_link_libraries(fltk_wrapper PUBLIC gdiplus)
endif()
 

add_executable(chess
    app/main.cpp
 
    screens/MainMenu.cpp
    screens/GameWindow.cpp
    screens/HistoryView.cpp
    screens/LoadWindow.cpp
 
    board/BoardView.cpp
    board/CellView.cpp
    board/PieceImages.cpp
    board/BoardLabels.cpp
    board/ClockView.cpp
    board/CapturedPiecesView.cpp
 
    dialogs/PromotionDialog.cpp
    dialogs/SaveNameDialog.cpp
    dialogs/MessageDialog.cpp
)
 

target_include_directories(chess PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
 

target_compile_definitions(chess PRIVATE
    CHESS_ASSETS_DIR="${CHESS_ASSETS_DIR}"
)
 
target_link_libraries(chess PRIVATE
    chess_logic
    fltk_wrapper
    docdriver
)
 