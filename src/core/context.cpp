#include "core/context.hpp"

Context::Context(
    FileSystem &fs,
    std::istream &input,
    std::ostream &output
)
    : fs(fs), input(input), output(output) {
}
FileSystem &Context::getFileSystem() {
    return fs;
}
std::istream &Context::getInput() {
    return input;
}
std::ostream &Context::getOutput() {
    return output;
}   
bool Context::isRunning() const {
    return running;
}
void Context::stop() {
    running = false;
}
bool Context::isBannerEnabled() const {
    return bannerEnabled;
}
void Context::setBannerEnabled(bool enabled) {
    bannerEnabled = enabled;
}