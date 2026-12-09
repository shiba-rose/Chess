
#pragma once

#include <optional>
#include <string>
#include <vector>

#include "GUI.h"
#include "ResizableWindow.h"
#include "document_driver.h"

class LoadWindow : public Graph_lib::ResizableWindow
{
public:
    LoadWindow(
        Graph_lib::Point xy,
        int w,
        int h,
        const std::string& title,
        DocumentDriver& driver
    );

    bool load_requested() const;
    std::optional<std::size_t> load_index() const;

    bool back_requested() const;

    void clear_load_request();
    void clear_back_request();

protected:
    void on_resize(int w, int h) override;

private:
    void update_layout(int w, int h);
    void refresh_list();

    void load_selected();
    void delete_selected();

    static void load_callback(Graph_lib::Address, Graph_lib::Address);

    static void delete_callback(Graph_lib::Address, Graph_lib::Address);

    static void back_callback(Graph_lib::Address, Graph_lib::Address);

    DocumentDriver& driver_;

    Graph_lib::Rectangle accent_line_;
    Graph_lib::Text title_;
    Graph_lib::Text subtitle_;

    Graph_lib::List_box list_box_;

    Graph_lib::Styled_button load_button_;
    Graph_lib::Styled_button delete_button_;
    Graph_lib::Styled_button back_button_;

    std::optional<std::size_t> load_index_;
    bool back_requested_ = false;
};
