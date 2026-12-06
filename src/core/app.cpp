#include "blit/app.h"

namespace blit
{
    App::App(int w, int h, const char* title) : window_(Window::create(w, h, title)), fb_(w, h) {}
    App::~App() = default;

    int App::run()
    {
        while (running_)
        {
            if (!window_->poll_events(*this)) break;
            fb_.clear(Color::rgb(40, 40, 60));
            window_->blit(fb_.data(), fb_.width(), fb_.height());
        }
        return 0;
    }

    void App::on_mouse_move(int, int) {}
    void App::on_mouse_down(int, int, int) {}
    void App::on_mouse_up(int, int, int) {}
    void App::on_key_down(int) {}
    void App::on_key_up(int) {}
    void App::on_close() { running_ = false; }
} // namespace blit
