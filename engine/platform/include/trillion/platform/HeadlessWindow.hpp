#pragma once

#include "trillion/platform/Window.hpp"

namespace trillion::platform {

class HeadlessWindow final : public Window {
public:
    explicit HeadlessWindow(WindowDesc desc);

    void open() override;
    void close() noexcept override;
    void pollEvents() override;

    [[nodiscard]] bool isOpen() const noexcept override;
    [[nodiscard]] std::uint32_t width() const noexcept override;
    [[nodiscard]] std::uint32_t height() const noexcept override;

private:
    WindowDesc desc_;
    bool open_{false};
};

} // namespace trillion::platform
