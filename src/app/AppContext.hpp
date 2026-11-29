#pragma once
#include <string>
#include <vector>
#include <FL/Fl_Widget.H>

/**
 * A route like in a web application, here just being the widget would want to show
 *
 */
struct SkejyRoute {
    std::string name;
    Fl_Widget* view_widget;
};

/**
 * Context of the application, will contain the view being shown as well as other "services"/utilities
 * in the future for things like storage, audio and more
 */
class SkejyContext {
public:
    std::vector<SkejyRoute> routes;
    int active_index = 0;
    SkejyContext(std::vector<SkejyRoute> routes) : routes(std::move(routes)) {}
};
