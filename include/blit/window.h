#pragma once

#include <cstdint>
#include <memory>
#include "blit/event.h"

namespace blit
{
    class Window
    {
    public:
        virtual ~Window() = default;

        virtual void blit(const uint32_t* pixels, int w, int h) = 0;
        virtual bool poll_events(EventSink& sink) = 0;
        virtual int width() const = 0;
        virtual int height() const = 0;

        static std::unique_ptr<Window> create(int w, int h, const char* title);
    };
} // namespace blit
