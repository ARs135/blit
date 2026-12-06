#pragma once

namespace blit
{

struct Event
{
    enum class Type
    {
        MouseMove,
        MouseDown,
        MouseUp,
        KeyDown,
        KeyUp,
        Close
    };
    Type type{};
    int x{}, y{};
    int button{}; // left - 0, right - 1, middle - 2
    int key{};
};

struct EventSink
{
    virtual ~EventSink() = default;
    virtual void on_mouse_move(int x, int y) {}
    virtual void on_mouse_down(int x, int y, int button) {}
    virtual void on_mouse_up(int x, int y, int button) {}
    virtual void on_key_down(int key) {}
    virtual void on_key_up(int key) {}
    virtual void on_close() {}
};

} // namespace blit
