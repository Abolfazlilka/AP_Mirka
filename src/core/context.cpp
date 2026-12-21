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

const std::vector<std::string>& Context::getHistory() const {
    return this->history;
}

void Context::addHistory(const std::string &line) {
    this->history.push_back(line);
}

bool Context::isBannerEnabled() const {
    return bannerEnabled;
}
void Context::setBannerEnabled(bool enabled) {
    bannerEnabled = enabled;
}
bool Context::isColorEnabled() const {
    return colorEnabled;
}
void Context::setColorEnabled(bool enabled) {
    colorEnabled = enabled;
}
const char* Context::color(const char* code) const {
    return colorEnabled ? code : "";
}

