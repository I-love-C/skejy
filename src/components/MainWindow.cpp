#include "MainWindow.hpp"
#include <vector>

MainWindow::MainWindow(int w, int h, const char* title, SkejyContext* context)
    : Fl_Double_Window(w, h, title), ctx(context)
{
    main_layout = new Fl_Flex(0, 0, w, h);
    main_layout->type(Fl_Flex::ROW);
    main_layout->box(FL_FLAT_BOX);
    main_layout->color(fl_rgb_color(43, 45, 49));

    std::vector<std::string> tab_names;
    for (const auto& route : ctx->routes) tab_names.push_back(route.name);

    sidebar = new Sidebar(main_layout, tab_names);
    main_layout->fixed(sidebar, 15);

    view_container = new Fl_Flex(0, 0, 0, 0);
    view_container->type(Fl_Flex::ROW);

    for (const auto& route : ctx->routes) {
        view_container->add(route.view_widget);
        route.view_widget->hide();
    }
    view_container->end();

    main_layout->end();
    resizable(main_layout);

    sidebar->set_callback([&](int index) { switch_view(index); });

    if (!ctx->routes.empty()) switch_view(ctx->active_index);
}

void MainWindow::switch_view(int index) {
    if (index < 0 || index >= (int)ctx->routes.size()) return;

    ctx->routes[ctx->active_index].view_widget->hide();
    ctx->active_index = index;
    ctx->routes[ctx->active_index].view_widget->show();

    sidebar->set_active(index);
    view_container->layout();
    redraw();
}
