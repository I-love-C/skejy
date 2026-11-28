#include <FL/Fl.H>
#include <FL/Fl_Widget.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Button.H>
#include <iostream>
#include <sys/types.h>

void save_cb(Fl_Widget* w, void* data) {
    std::cout << "Something" << std::endl;
}

int main(int argc, char **argv) {
    Fl_Window *window = new Fl_Window(340, 180, "Skejuul");

    Fl_Button *btn = new Fl_Button(120, 70, 100, 40, "Something");
    btn->callback(save_cb);

    window->end();
    window->show(argc, argv);

    return Fl::run();
}
