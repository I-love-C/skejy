
#include "Sidebar.hpp"
#include <FL/Enumerations.H>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/fl_draw.H>
#include <cmath>


Sidebar::Sidebar(Fl_Flex* parent, const std::vector<std::string>& tab_names)
    : Fl_Flex(0,0,0,0), parent_container(parent), labels(tab_names)
{
    type(Fl_Flex::COLUMN);
    box(FL_FLAT_BOX);
    color(fl_rgb_color(30, 31, 34));

    for (size_t i = 0; i < labels.size(); i++) {
        auto btn = new Fl_Button(0,0,0,0);
        btn->box(FL_FLAT_BOX);
        btn->color(fl_rgb_color(30, 31, 34));
        btn->labelcolor(FL_WHITE);
        btn->clear_visible_focus();

        btn->callback(btn_cb, (void*)i);
        buttons.push_back(btn);
        fixed(btn, 40);
    }
    end();
}

void Sidebar::set_callback(std::function<void(int)> cb) { on_click = cb; }

void Sidebar::update_sidebar_items_visuals() {
    auto btn_color = current_state == State::Expanded ? color_active : color_idle;
    buttons[active_index]->color(btn_color);
    redraw();
}

/**
 * Sets the selected and last selected options background color
 * and updates the active_index
 */
void Sidebar::set_active(int index) {
    if (active_index == index) return;

    buttons[active_index]->color(color_idle);
    active_index = index;

    if (current_state == State::Expanded)
        buttons[active_index]->color(color_active);

    redraw();
}

void Sidebar::btn_cb(Fl_Widget* w, void* data) {
    auto sb = (Sidebar*)w->parent();
    if (sb->on_click) sb->on_click((long)data);
}

int Sidebar::handle(int event) {
    int ret = Fl_Flex::handle(event);

    if (event == FL_ENTER || event == FL_LEAVE || event == FL_MOVE) {
        bool inside = Fl::event_inside(this);
        auto new_state = inside ? State::Expanded : State::Collapsed;

        if (new_state != current_state) {
            current_state = new_state;
            target_width = (current_state == State::Expanded) ? width_expanded : width_collapsed;

            update_sidebar_items_visuals();

            if (!animating) {
                animating = true;
                Fl::add_timeout(1.0/60.0, timer_cb, this);
            }
        }
    }
    return ret;
}

void Sidebar::timer_cb(void* data) {
    auto sidebar = static_cast<Sidebar*>(data);

    sidebar->current_width += (sidebar->target_width - sidebar->current_width) * 0.3;

    if (std::abs(sidebar->target_width - sidebar->current_width) < 1.0) {
        sidebar->current_width = sidebar->target_width;
        sidebar->animating = false;
    } else {
        Fl::repeat_timeout(1.0/60.0, timer_cb, sidebar);
    }

    double text_reveal_threshold = sidebar->width_collapsed + ((sidebar->width_expanded - sidebar->width_collapsed) * 0.6);

    for (size_t i = 0; i < sidebar->buttons.size(); i++) {
        auto text_if_visible = sidebar->current_width > text_reveal_threshold ? sidebar->labels[i].c_str() : "";
        sidebar->buttons[i]->copy_label(text_if_visible);
    }

    sidebar->parent_container->fixed(sidebar, (int)sidebar->current_width);
    sidebar->parent_container->layout();
    sidebar->parent_container->redraw();
}

void Sidebar::draw() {
    Fl_Flex::draw();

    if (current_width <= width_collapsed + 1.0) {
        fl_color(FL_WHITE);
        fl_font(FL_HELVETICA, 14);
        fl_draw("@<", x(), y(), w(), h(), FL_ALIGN_CENTER);
    }
}
