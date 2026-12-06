# blit dev log

## 2026-12-06 - v0.0.1 - WINDOWS!
- A window opens (with #28283C background)
- Ends the GUI upon closing the window
- Changed Files:
    - app.h
    - blit.h
    - color.h
    - event.h
    - framebuffer.h
    - window.h
    - app.cpp
    - win32.cpp
    - .gitignore
    - CMakeLists.txt
    - (Minor changes to all the header files [added #pragma once to all])
- Build: cmake -B build -G [any generator here] && cmake --build build (makes a demo executable)

# Rule to self
don't put OS stuff in anything other than platform/