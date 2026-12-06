#pragma once

#include <cstdint>
#include <vector>
#include "blit/color.h"

namespace blit
{
    class Framebuffer
    {
    private:
        int w_, h_;
        std::vector<uint32_t> pixels_;
    public:
        Framebuffer(int w, int h) : w_(w), h_(h), pixels_(size_t(w) * h, 0){}

        int width() const
        {
            return w_;
        }
        int height() const
        {
            return h_;
        }
        const uint32_t* data() const
        {
            return pixels_.data();
        }
        void clear(Color c)
        {
            for (auto& px : pixels_) px = c.packed();
        }
    };
} // namespace blit
