#pragma once

#include <memory>
#include "blit/event.h"
#include "blit/window.h"
#include "blit/framebuffer.h"

namespace blit
{
    class App : public EventSink
    {
    private:
        std::unique_ptr<Window> window_;
        Framebuffer fb_;
        bool running_ = true;
    public:
        App(int w, int h, const char* title);
        ~App() override;
        
        int run();

        void on_mouse_move(int x, int y) override;
        void on_mouse_down(int x, int y, int button) override;
        void on_mouse_up(int x, int y, int button) override;
        void on_key_down(int key) override;
        void on_key_up(int key) override;
        void on_close() override;
    };
} // namespace blit
