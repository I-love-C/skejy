#include "Sidebar.hpp"
#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <cmath>
#include <optional>

/**
 * This namespace contains items used only by this implementation of a Sidebar
 * unsure if this will ever be made public or if these will become the base classes or just components
 * kept here for now
 */
namespace {
    class SidebarButton : public Fl_Button {
        std::string full_text;
    public:
        SidebarButton(const char* txt, void* payload, Fl_Callback* callback)
            : Fl_Button(0, 0, 0, 0, ""), full_text(txt)
        {
            box(FL_FLAT_BOX);
            color(fl_rgb_color(30, 31, 34));
            labelcolor(FL_WHITE);
            clear_visible_focus();

            user_data(payload);
            this->callback(callback);
        }

        void set_text_visible(bool visible) {
            label(visible ? full_text.c_str() : "");
        }
    };

    /**
     * SidebarAnimator
     */
    class SidebarAnimator {
        Fl_Flex* parent;
        Fl_Widget* target;

        static constexpr double MIN_WIDTH = 15.0;
        static constexpr double MAX_WIDTH = 150.0;
        static constexpr double TEXT_THRESHOLD = MIN_WIDTH + (MAX_WIDTH - MIN_WIDTH) * 0.6;

        double current_width = MIN_WIDTH;
        double target_width = MIN_WIDTH;
        bool running = false;

        constexpr static double animation_fps = 1.0/120.0;
        constexpr static double ease_in_out_speed = 0.3; // [0,1], can go higher but useless

        std::function<void(bool)> on_text_reveal;

        /*
         * Sidebar ease in and out animation callback
         * Runs a callback to to show labels since during animation they might be squished
         */
        static void timer_cb(void* data) {
            auto* anim = static_cast<SidebarAnimator*>(data);
            anim->current_width += (anim->target_width - anim->current_width) * ease_in_out_speed;

            if (std::abs(anim->target_width - anim->current_width) < 1.0) {
                anim->current_width = anim->target_width;
                anim->running = false;
            } else {
                Fl::repeat_timeout(animation_fps, timer_cb, anim);
            }

            anim->parent->fixed(anim->target, (int)anim->current_width);
            anim->parent->layout();
            anim->parent->redraw();

            if (anim->on_text_reveal) {
                bool show = anim->current_width > TEXT_THRESHOLD;
                anim->on_text_reveal(show);
            }
        }

    public:
        SidebarAnimator(Fl_Widget* t, Fl_Flex* p, std::function<void(bool)> reveal_callback)
        : target(t), parent(p), on_text_reveal(reveal_callback) {}

        void set_expanded(bool expand) {
            target_width = expand ? MAX_WIDTH : MIN_WIDTH;
            if (!running) {
                running = true;
                Fl::add_timeout(animation_fps, timer_cb, this);
            }
        }

        bool is_expanded() const { return target_width == MAX_WIDTH; }
    };
}

/**
 * Sidebar::Impl
 * Contains the essentials of a sidebar along with the current preset in terms of
 * Themes, Animator and current look (in the constructor)
 */
struct Sidebar::Impl {
    Sidebar* self;

    std::vector<SidebarButton*> buttons;
    std::function<void(int)> on_click;
    std::optional<int> active_index = std::nullopt;

    struct Theme {
        const Fl_Color active = fl_rgb_color(88, 101, 242);
        const Fl_Color idle = fl_rgb_color(30, 31, 34);
    } theme;

    SidebarAnimator animator;

    Impl(Sidebar* self_ptr, Fl_Flex* parent, const std::vector<std::string>& tab_names)
        : self(self_ptr),
          animator(self_ptr, parent, [this](bool show_text) {
              for (auto* btn : buttons) btn->set_text_visible(show_text);
        })
    {
        self->type(Fl_Flex::COLUMN);
        self->box(FL_FLAT_BOX);
        self->color(theme.idle);

        for (const auto& name : tab_names) {
            auto button = new SidebarButton(name.c_str(), this, Impl::button_callback);
            buttons.push_back(button);
            self->fixed(button, 40);
        }
        self->end();
    }

    static void button_callback(Fl_Widget* widget, void* data) {
        auto pimpl = static_cast<Sidebar::Impl*>(data);
        auto button_count = static_cast<int>(pimpl->buttons.size());
        for (int i = 0; i < button_count; i++) {
            if (pimpl->buttons[i] == widget) {
                if (pimpl->on_click) pimpl->on_click(i);
                break;
            }
        }
    }
};

Sidebar::Sidebar(Fl_Flex* parent, const std::vector<std::string>& tab_names)
    : Fl_Flex(0,0,0,0), s_impl(std::make_unique<Impl>(this, parent, tab_names)) {
    if (!tab_names.empty()) set_active(0);
}

Sidebar::~Sidebar() = default;

void Sidebar::set_callback(std::function<void(int)> callback) {
    s_impl->on_click = callback;
}

/**
 * Sidebar::set_active
 * Sets the current active index in the sidebar menu AND deactivates the last one
 */
void Sidebar::set_active(int index) {
    if (s_impl->active_index == index) return;

    if (s_impl->active_index.has_value())
        s_impl->buttons[s_impl->active_index.value()]->color(s_impl->theme.idle);

    s_impl->active_index = index;

    if (s_impl->animator.is_expanded())
        s_impl->buttons[index]->color(s_impl->theme.active);

    redraw();
}
/**
 * Sidebar::handle
 * Called when widget receives an event, here is where the custom animation logic gets hooked in
 */
int Sidebar::handle(int event) {
    int ret = Fl_Flex::handle(event);

    if (event == FL_ENTER || event == FL_LEAVE) {
        bool inside = Fl::event_inside(this);

        s_impl->animator.set_expanded(inside);

        if (s_impl->active_index.has_value()) {
            auto color = inside ? s_impl->theme.active : s_impl->theme.idle;
            s_impl->buttons[s_impl->active_index.value()]->color(color);
            redraw();
        }
    }
    return ret;
}
