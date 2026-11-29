#pragma once
#include <FL/Enumerations.H>
#include <FL/Fl_Flex.H>
#include <FL/Fl_Button.H>
#include <vector>
#include <string>
#include <functional>

class Sidebar : public Fl_Flex {
    public:
        enum class State { Collapsed, Expanded };

    // Sidebar internal
    private:
        Fl_Flex* parent_container;
        std::vector<Fl_Button*> buttons;
        std::vector<std::string> labels;
        std::function<void(int)> on_click;

        int active_index = 0;
        State current_state = State::Collapsed;

    // Animation constants
    private:
        const double width_collapsed = 15.0;
        const double width_expanded = 150.0;
        double current_width = width_collapsed;
        double target_width = width_collapsed;
        bool animating = false;

        static void timer_cb(void* data);
        static void btn_cb(Fl_Widget* w, void* data);

    // Colors
    private:
        const Fl_Color color_active = fl_rgb_color(88, 101, 242);
        const Fl_Color color_idle = fl_rgb_color(30, 31, 34);

    protected:
        void draw() override;
        void update_sidebar_items_visuals();

    public:
        Sidebar(Fl_Flex* parent, const std::vector<std::string>& tab_names);
        void set_active(int index);
        void add_tab(const std::string& name);
        void set_callback(std::function<void(int)> cb);
        int handle(int event) override;
};
