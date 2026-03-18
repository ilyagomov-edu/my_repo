#pragma once

#include <stdexcept>
#include <string>

class AppException : public std::runtime_error {
public:
    explicit AppException(const std::string& what) : std::runtime_error(what) {
    }
};

class ParserException : public AppException {
public:
    explicit ParserException(const std::string& what) : AppException(what) {
    }
};

class BmpException : public AppException {
public:
    explicit BmpException(const std::string& what) : AppException(what) {
    }
};

class FilterException : public AppException {
public:
    explicit FilterException(const std::string& what) : AppException(what) {
    }
};