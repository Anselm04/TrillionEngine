#include "trillion/platform/HeadlessWindow.hpp"

#include <stdexcept>
#include <utility>

namespace trillion::platform {

HeadlessWindow::HeadlessWindow(WindowDesc desc) : desc_(std::move(desc)) {
    if (desc_.width == 0 || desc_.height == 0) {
        throw std::invalid_argument("Window dimensions must be greater than zero");
    }
    desc_.mode = WindowMode::Headless;
}

void HeadlessWindow::open() {
    open_ = true;
}

void HeadlessWindow::close() noexcept {
    open_ = false;
}

void HeadlessWindow::pollEvents() {
    // Intentionally empty: dedicated servers and tests have no native event queue.
}

bool HeadlessWindow::isOpen() const noexcept {
    return open_;
}

std::uint32_t HeadlessWindow::width() const noexcept {
    return desc_.width;
}

std::uint32_t HeadlessWindow::height() const noexcept {
    return desc_.height;
}

} // namespace trillion::platform
