#pragma once
#include <stdexcept>

struct DocError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct IndexError      : DocError { using DocError::DocError; };
struct PathError       : DocError { using DocError::DocError; };
struct FileError       : DocError { using DocError::DocError; };
struct FileSysError    : DocError { using DocError::DocError; };
struct InvalidName     : DocError { using DocError::DocError; };
struct TimeError     : DocError { using DocError::DocError; };

