#pragma once
#include <memory>

namespace Engine
{
    struct WindowParameters
    {
        int width = 720;
        int height = 720;
        const char* title = "Game";
        bool vsync = true;
        bool resizable = true;
    };

    class Window
    {
    public:
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        Window(Window&&) = delete;
        Window& operator=(Window&&) = delete;

        // Safe, read-only
        bool shouldClose() const;
        int width() const;
        int height() const;
        void setTitle(const char* title);

    private:
        // Only the Runtime can create and run the window
        friend class Runtime;

        explicit Window(const WindowParameters& desc);
        void pollEvents();
        void swapBuffers();

        struct Impl;
        std::unique_ptr<Impl> pimpl;
    };
}