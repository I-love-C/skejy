#pragma once
#include <FL/Fl_Flex.H>
#include <memory>

class VoiceNotesView : public Fl_Flex {
public:
    VoiceNotesView(int x, int y, int w, int h);
    ~VoiceNotesView() override;

    void append_text(const char* text);
    int handle(int event) override; // spacebar toggling

private:
    struct Impl;
    std::unique_ptr<Impl> pimpl;
};
