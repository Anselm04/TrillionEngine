#pragma once

#include <cstdint>
#include <string>

namespace trillion::platform {

enum class WindowMode {
    Windowed,
    Borderless,
    Fullscreen,
    Headless
};

struct WindowDesc {
    std::string title{"TrillionEngine"};
    std::uint32_t width{1280};
    std::uint32_t height{720};
    WindowMode mode{WindowMode::Windowed};
};

class Window {
public:
    virtual ~Window() = default;

    virtual void open() = 0;
    virtual void close() noexcept = 0;
    virtual void pollEvents() = 0;

    [[nodiscard]] virtual bool isOpen() const noexcept = 0;
    [[nodiscard]] virtual std::uint32_t width() const noexcept = 0;
    [[nodiscard]] virtual std::uint32_t height() const noexcept = 0;
};

} // namespace trillion::platform
