#include <windows.h>
#include <windowsx.h>
#include "blit/window.h"

namespace blit
{
    namespace
    {
        class Win32Window : public Window
        {
            private:
                HWND hwnd_ = nullptr;
                int w_;
                int h_;
                bool running_ = true;
                EventSink* sink_ = nullptr;

                static LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
                {
                    Win32Window* self = nullptr;
                    if (msg == WM_NCCREATE)
                    {
                        auto cs = reinterpret_cast<CREATESTRUCTA*>(lp);
                        self = static_cast<Win32Window*>(cs->lpCreateParams);
                        SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
                    }
                    else
                    {
                        self = reinterpret_cast<Win32Window*>(GetWindowLongPtrA(hwnd, GWLP_USERDATA));
                    }

                    if (self && self->sink_)
                    {
                        switch (msg)
                        {
                            case WM_MOUSEMOVE:
                                self->sink_->on_mouse_move(GET_X_LPARAM(lp), GET_Y_LPARAM(lp));
                                return 0;
                            case WM_LBUTTONDOWN:
                                self->sink_->on_mouse_down(GET_X_LPARAM(lp), GET_Y_LPARAM(lp), 0);
                                return 0;
                            case WM_LBUTTONUP:
                                self->sink_->on_mouse_up(GET_X_LPARAM(lp), GET_Y_LPARAM(lp), 0);
                                return 0;
                            case WM_RBUTTONDOWN:
                                self->sink_->on_mouse_down(GET_X_LPARAM(lp), GET_Y_LPARAM(lp), 1);
                                return 0;
                            case WM_RBUTTONUP:
                                self->sink_->on_mouse_up(GET_X_LPARAM(lp), GET_Y_LPARAM(lp), 1);
                                return 0;
                            case WM_MBUTTONDOWN:
                                self->sink_->on_mouse_down(GET_X_LPARAM(lp), GET_Y_LPARAM(lp), 2);
                                return 0;
                            case WM_MBUTTONUP:
                                self->sink_->on_mouse_up(GET_X_LPARAM(lp), GET_Y_LPARAM(lp), 2);
                                return 0;
                            case WM_KEYDOWN:
                                self->sink_->on_key_down(int(wp));
                                return 0;
                            case WM_KEYUP:
                                self->sink_->on_key_up(int(wp));
                                return 0;
                            case WM_CLOSE:
                                self->sink_->on_close();
                                self->running_ = false;
                                return 0;
                            case WM_DESTROY:
                                PostQuitMessage(0);
                                return 0;
                        }
                    }

                    return DefWindowProcA(hwnd, msg, wp, lp);
                }
            public:
                Win32Window(int w, int h, const char* title) : w_(w), h_(h), running_(true)
                {
                    HINSTANCE inst = GetModuleHandle(nullptr);
                    WNDCLASSA wc = {};
                    wc.lpfnWndProc = &Win32Window::wnd_proc;
                    wc.hInstance = inst;
                    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
                    wc.lpszClassName = "blit_window";
                    wc.style = CS_VREDRAW;
                    RegisterClassA(&wc);

                    hwnd_ = CreateWindowExA(
                        0,
                        "blit_window",
                        title,
                        WS_OVERLAPPEDWINDOW,
                        CW_USEDEFAULT, CW_USEDEFAULT,
                        w, h,
                        nullptr, nullptr,
                        inst,
                        this
                    );

                    ShowWindow(hwnd_, SW_SHOW);
                }
                ~Win32Window() override
                {
                    if (hwnd_) DestroyWindow(hwnd_);
                }

                void blit(const uint32_t* pixels, int w, int h) override 
                {
                    HDC dc = GetDC(hwnd_);
                    BITMAPINFO bmi = {};
                    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                    bmi.bmiHeader.biWidth = w;
                    bmi.bmiHeader.biHeight = -h;
                    bmi.bmiHeader.biPlanes = 1;
                    bmi.bmiHeader.biBitCount = 32;
                    bmi.bmiHeader.biCompression = BI_RGB;
                    StretchDIBits(dc, 0, 0, w, h, 0, 0, w, h, pixels, &bmi, DIB_RGB_COLORS, SRCCOPY);
                    ReleaseDC(hwnd_, dc);
                }
                bool poll_events(EventSink& sink) override 
                {
                    sink_ = &sink;
                    MSG msg;
                    while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE))
                    {
                        if (msg.message == WM_QUIT) running_ = false;
                        TranslateMessage(&msg);
                        DispatchMessageA(&msg);
                    }
                    return running_;
                }
                int width() const override { return w_; }
                int height() const override { return h_; }
        };
    } // anonymous namespace 

    std::unique_ptr<Window> Window::create(int w, int h, const char* title)
    {
        return std::make_unique<Win32Window>(w, h, title);
    }
} // namespace blit
