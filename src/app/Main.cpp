#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include "../components/MainWindow.hpp"
#include "AppContext.hpp"

Fl_Flex * placeholder_view(const char * view_title) {
    auto task_view = new Fl_Flex(0,0,0,0);
    auto t_label = new Fl_Box(0,0,0,0, view_title);
    t_label->labelcolor(FL_WHITE);
    task_view->end();
    return task_view;
}

int main(int argc, char **argv) {
    Fl::scheme("gtk+");
    Fl::background(43, 45, 49); // discord ish color

    auto ctx = SkejyContext({
        {"Tasks",      placeholder_view("Tasks View")},
        {"Settings",   placeholder_view("Settings View")}
    });

    auto win = new MainWindow(800, 600, "Skejy", &ctx);

    win->show(argc, argv);
    return Fl::run();
}
