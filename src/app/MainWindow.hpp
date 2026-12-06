#pragma once
#include <memory>
#include <FL/Fl_Flex.H>
#include <FL/Fl_Double_Window.H>
#include "../app/AppContext.hpp"

struct SkejyContext;

class MainWindow : public Fl_Double_Window {
public:
    MainWindow(int w, int h, const char* title, SkejyContext* context);
    ~MainWindow() override;

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};
