#include "MainWindow.hpp"
#include "../ui/components/Sidebar.hpp"
#include "../app/AppContext.hpp"
#include <FL/Enumerations.H>
#include <FL/Fl_Flex.H>
#include <vector>
#include <string>

/**
 * MainWindow::Impl
 * Contains essentials and logic for views
 */
struct MainWindow::Impl {
    MainWindow* self;
    SkejyContext* ctx;

    Sidebar* sidebar; // can be used to navigate between the views
    Fl_Flex* main_layout; // hosts the views
    Fl_Flex* view_container; // contains the views

    const Fl_Color background_color = fl_rgb_color(43, 45, 49);
    const double sidebar_width = 15.0;

    Impl(MainWindow* self_ptr, SkejyContext* context)
        : self(self_ptr), ctx(context)
    {
        main_layout = new Fl_Flex(0, 0, self->w(), self->h());
        main_layout->type(Fl_Flex::ROW);
        main_layout->box(FL_FLAT_BOX);
        main_layout->color(background_color);


        std::vector<std::string> tab_names;
        for (const auto& route : ctx->routes) {
            tab_names.push_back(route.name);
        }

        sidebar = new Sidebar(main_layout, tab_names); // not sure if maybe this should take "routes", maybe a specific Sidebar can (TODO)
        sidebar->set_callback([this](int index) { switch_view(index); });

        view_container = make_view_container(ctx->routes);

        main_layout->fixed(sidebar, sidebar_width);
        main_layout->end();
        self->resizable(main_layout);

        if (!ctx->routes.empty())  switch_view(ctx->active_index);
    }

    Fl_Flex * make_view_container(std::vector<SkejyRoute>& routes) {
        auto container = new Fl_Flex(0, 0, 0, 0);
        container->type(Fl_Flex::ROW);

        for (const auto& route : routes) {
            container->add(route.view_widget);
            route.view_widget->hide();
        }
        container->end();
        return container;
    }

    void switch_view(int index) {
        if (index < 0 || index >= (int)ctx->routes.size()) return;

        ctx->routes[ctx->active_index].view_widget->hide();
        ctx->active_index = index;
        ctx->routes[ctx->active_index].view_widget->show();

        sidebar->set_active(index);
        view_container->layout();
        self->redraw();
    }
};

MainWindow::MainWindow(int w, int h, const char* title, SkejyContext* context)
    : Fl_Double_Window(w, h, title),
      m_impl(std::make_unique<Impl>(this, context)) {}

MainWindow::~MainWindow() = default;
