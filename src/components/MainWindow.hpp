#pragma once
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Flex.H>
#include "Sidebar.hpp"
#include "../app/AppContext.hpp"

class MainWindow : public Fl_Double_Window {
private:
    SkejyContext* ctx;
    Fl_Flex* main_layout;
    Sidebar* sidebar;
    Fl_Flex* view_container;

    void switch_view(int index);

public:
    MainWindow(int w, int h, const char* title, SkejyContext* context);
};
