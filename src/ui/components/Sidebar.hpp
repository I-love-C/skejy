#pragma once
#include <FL/Fl_Flex.H>
#include <vector>
#include <string>
#include <functional>
#include <memory>

class Sidebar : public Fl_Flex {
public:
    Sidebar(Fl_Flex* parent, const std::vector<std::string>& tab_names);
    ~Sidebar() override;

    void set_active(int index);
    void set_callback(std::function<void(int)> callback);

private:
    int handle(int event) override;

    struct Impl; // UI changes
    std::unique_ptr<Impl> s_impl; // get it?
};
