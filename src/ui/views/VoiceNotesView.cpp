#include "VoiceNotesView.hpp"
#include "../../core/audio/Microphone.hpp"
#include "../../core/ai/Transcriber.hpp"
#include "../../core/audio/AudioBuffer.hpp"

#include <FL/Fl_Text_Editor.H>
#include <FL/Fl_Text_Buffer.H>
#include <FL/Fl_Button.H>
#include <FL/fl_ask.H>

// local components
namespace {
    Fl_Text_Editor* create_text_editor(Fl_Text_Buffer* buffer) {
        auto* editor = new Fl_Text_Editor(0, 0, 0, 0);
        editor->buffer(buffer);
        editor->color(fl_rgb_color(30, 31, 34));
        editor->textcolor(FL_WHITE);
        editor->box(FL_FLAT_BOX);
        editor->wrap_mode(Fl_Text_Display::WRAP_AT_BOUNDS, 0);
        return editor;
    }

    const char * record_button_idle_label = "Record (Space to start)";
    const char * record_button_active_label = "Recording (Space to end)";
    Fl_Button* create_record_button(Fl_Callback* cb, void* user_data) {
        auto* btn = new Fl_Button(0, 0, 0, 0, "Record (Space to start)");
        btn->box(FL_FLAT_BOX);
        btn->color(fl_rgb_color(43, 45, 49));
        btn->labelcolor(FL_WHITE);
        btn->callback(cb, user_data);
        return btn;
    }
}


struct VoiceNotesView::Impl {
    VoiceNotesView* self;

    struct TranscriptionPayload {
        VoiceNotesView::Impl* pimpl;
        std::string text;
        bool partial;
    };

    struct ErrorPayload {
        VoiceNotesView::Impl* pimpl;
        std::string err;
    };

    Microphone mic;
    Transcriber transcriber;
    std::shared_ptr<AudioBuffer> shared_buffer;

    Fl_Text_Buffer* text_buffer;
    Fl_Text_Editor* text_editor;
    Fl_Button* record_btn;

    int staging_start_pos = 0;
    const int all_around_margin = 20;
    const int recording_button_size = 50;

    Impl(VoiceNotesView* self_ptr) : self(self_ptr) {
        shared_buffer = std::make_shared<AudioBuffer>();

        self->type(Fl_Flex::COLUMN);
        self->gap();
        self->margin(all_around_margin);

        text_buffer = new Fl_Text_Buffer();
        text_editor = create_text_editor(text_buffer);
        record_btn = create_record_button(btn_cb, this);

        self->fixed(record_btn, recording_button_size);
        text_buffer->unselect();
        record_btn->take_focus();
        self->end();
    }

    ~Impl() {
        delete text_buffer;
    }

   /**
    * Receives incoming text from transcriber.
    * Replaces the unfinalized words at the end of the buffer with the newest
    * prediction. Once the chunk is finalized, it locks the text in by advancing
    * the staging index.
    */
    void handle_transcription(std::string new_text, bool is_partial) {
        if (staging_start_pos > text_buffer->length()) staging_start_pos = text_buffer->length();

        text_buffer->replace(staging_start_pos, text_buffer->length(), new_text.c_str());

        text_editor->insert_position(text_buffer->length());
        text_editor->show_insert_position();

        if (!is_partial) staging_start_pos = text_buffer->length();
    }

    void handle_error(std::string error_msg) {
        fl_alert("%s", error_msg.c_str());
        mic.stop();
        record_btn->label(record_button_idle_label);
        record_btn->color(fl_rgb_color(43, 45, 49));
    }

    static void ui_transcription_cb(void* userdata) {
        auto* payload = static_cast<TranscriptionPayload*>(userdata);
        payload->pimpl->handle_transcription(payload->text, payload->partial);
        delete payload;
    }

    static void ui_error_cb(void* userdata) {
        auto* payload = static_cast<ErrorPayload*>(userdata);
        payload->pimpl->handle_error(payload->err);
        delete payload;
    }

    static void btn_cb(Fl_Widget* w, void* data) {
        auto* pimpl = static_cast<VoiceNotesView::Impl*>(data);

        if (pimpl->mic.is_recording()) {
            pimpl->mic.stop();
            pimpl->transcriber.stop_processing();

            pimpl->record_btn->label(record_button_idle_label);
            pimpl->record_btn->color(fl_rgb_color(43, 45, 49));
        } else {
            pimpl->record_btn->label(record_button_active_label);
            pimpl->record_btn->color(fl_rgb_color(237, 66, 69));

            pimpl->staging_start_pos = pimpl->text_buffer->length();

            pimpl->transcriber.start_processing(pimpl->shared_buffer,
                [pimpl](std::string text, bool partial) {
                    auto* payload = new TranscriptionPayload{pimpl, text, partial};
                    Fl::awake(ui_transcription_cb, payload);
                },
                [pimpl](std::string err) {
                    auto* payload = new ErrorPayload{pimpl, err};
                    Fl::awake(ui_error_cb, payload);
                }
            );

            pimpl->mic.start(pimpl->shared_buffer);
        }
        w->redraw();
    }
};

VoiceNotesView::VoiceNotesView(int x, int y, int w, int h)
    : Fl_Flex(x, y, w, h), pimpl(std::make_unique<Impl>(this)) {}

VoiceNotesView::~VoiceNotesView() = default;

void VoiceNotesView::append_text(const char* text) {
    pimpl->text_buffer->append(text);
    pimpl->text_buffer->unselect();
}

/**
 * VoiceNotesView::handle
 * Prevents double-firing if the button already has focus, while ensuring
 * the spacebar works normally in text editor.
 */
int VoiceNotesView::handle(int event) {
    if (event == FL_SHORTCUT) {
        if (Fl::event_key() == ' ') {
            if (Fl::focus() != pimpl->text_editor) {
                pimpl->record_btn->do_callback();
                return 1;
            }
        }
    }
    return Fl_Flex::handle(event);
}
