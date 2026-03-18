#pragma once

#include <stdexcept>
#include <string>

class AppException : public std::runtime_error {
public:
    AppException(const std::string& what) : std::runtime_error(what) {
    }
};

class ParserException : public AppException {
public:
    ParserException(const std::string& what) : AppException(what) {
    }
};

class BmpException : public AppException {
public:
    BmpException(const std::string& what) : AppException(what) {
    }
};

class FilterException : public AppException {
public:
    FilterException(const std::string& what) : AppException(what) {
    }
};