#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>

#include <stdexcept>
#include <string>
#include <string_view>

namespace win_memory_lab {

inline std::string win32_error_message(DWORD error_code) {
    char* buffer = nullptr;
    const DWORD length = FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM
            | FORMAT_MESSAGE_IGNORE_INSERTS,
        nullptr,
        error_code,
        0,
        reinterpret_cast<LPSTR>(&buffer),
        0,
        nullptr
    );

    if (length == 0 || buffer == nullptr) {
        return "unknown Win32 error (" + std::to_string(error_code) + ")";
    }

    std::string message(buffer, length);
    LocalFree(buffer);

    while (!message.empty()
           && (message.back() == '\r' || message.back() == '\n')) {
        message.pop_back();
    }
    return message;
}

class windows_error final : public std::runtime_error {
public:
    windows_error(std::string_view operation, DWORD error_code)
        : std::runtime_error(
              std::string(operation) + " failed: "
              + win32_error_message(error_code)
              + " (code " + std::to_string(error_code) + ")"
          ) {
    }
};

[[noreturn]] inline void throw_last_error(std::string_view operation) {
    throw windows_error(operation, GetLastError());
}

class process_heap final {
public:
    process_heap() : handle_(GetProcessHeap()) {
        if (handle_ == nullptr) {
            throw_last_error("GetProcessHeap");
        }
    }

    [[nodiscard]] HANDLE get() const noexcept {
        return handle_;
    }

private:
    HANDLE handle_;
};

class private_heap final {
public:
    explicit private_heap(DWORD options = 0)
        : handle_(HeapCreate(options, 0, 0)) {
        if (handle_ == nullptr) {
            throw_last_error("HeapCreate");
        }
    }

    private_heap(const private_heap&) = delete;
    private_heap& operator=(const private_heap&) = delete;

    private_heap(private_heap&& other) noexcept
        : handle_(other.handle_) {
        other.handle_ = nullptr;
    }

    private_heap& operator=(private_heap&& other) noexcept {
        if (this != &other) {
            reset();
            handle_ = other.handle_;
            other.handle_ = nullptr;
        }
        return *this;
    }

    ~private_heap() {
        reset();
    }

    [[nodiscard]] HANDLE get() const noexcept {
        return handle_;
    }

private:
    void reset() noexcept {
        if (handle_ != nullptr) {
            HeapDestroy(handle_);
            handle_ = nullptr;
        }
    }

    HANDLE handle_;
};

class heap_block final {
public:
    heap_block(HANDLE heap, SIZE_T bytes, DWORD flags = 0)
        : heap_(heap),
          pointer_(HeapAlloc(heap, flags, bytes)) {
        if (pointer_ == nullptr) {
            throw_last_error("HeapAlloc");
        }
    }

    heap_block(const heap_block&) = delete;
    heap_block& operator=(const heap_block&) = delete;

    heap_block(heap_block&& other) noexcept
        : heap_(other.heap_), pointer_(other.pointer_) {
        other.heap_ = nullptr;
        other.pointer_ = nullptr;
    }

    heap_block& operator=(heap_block&& other) noexcept {
        if (this != &other) {
            reset();
            heap_ = other.heap_;
            pointer_ = other.pointer_;
            other.heap_ = nullptr;
            other.pointer_ = nullptr;
        }
        return *this;
    }

    ~heap_block() {
        reset();
    }

    [[nodiscard]] void* data() noexcept {
        return pointer_;
    }

    [[nodiscard]] const void* data() const noexcept {
        return pointer_;
    }

    [[nodiscard]] SIZE_T size() const {
        const SIZE_T result = HeapSize(heap_, 0, pointer_);
        if (result == static_cast<SIZE_T>(-1)) {
            throw_last_error("HeapSize");
        }
        return result;
    }

private:
    void reset() noexcept {
        if (heap_ != nullptr && pointer_ != nullptr) {
            HeapFree(heap_, 0, pointer_);
            pointer_ = nullptr;
        }
    }

    HANDLE heap_;
    void* pointer_;
};

[[nodiscard]] inline SIZE_T int_count(SIZE_T bytes) noexcept {
    return bytes / sizeof(int);
}

}  // namespace win_memory_lab
