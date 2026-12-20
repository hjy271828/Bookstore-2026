#include "../include/Exception.hpp"

#include <utility>

Error::Error(std::string&& message)
    : std::runtime_error(message), message_(std::move(message)) {}

const std::string& Error::message() const noexcept { return message_; }