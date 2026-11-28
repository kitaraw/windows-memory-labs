#include "win_memory_lab/heap.hpp"

#include <iostream>
#include <random>

namespace {

constexpr SIZE_T kVirtualAllocationBytes = 8 * 1024;

class virtual_buffer final {
public:
    virtual_buffer() = default;
    virtual_buffer(const virtual_buffer&) = delete;
    virtual_buffer& operator=(const virtual_buffer&) = delete;

    ~virtual_buffer() {
        release_noexcept();
    }

    void allocate() {
        if (data_ != nullptr) {
            std::cout << "Memory is already allocated.\n";
            return;
        }

        data_ = static_cast<int*>(VirtualAlloc(
            nullptr,
            kVirtualAllocationBytes,
            MEM_RESERVE | MEM_COMMIT,
            PAGE_READWRITE
        ));
        if (data_ == nullptr) {
            win_memory_lab::throw_last_error("VirtualAlloc");
        }

        protection_ = PAGE_READWRITE;
        fill();
        std::cout << "Allocated " << kVirtualAllocationBytes
                  << " bytes at " << static_cast<void*>(data_) << ".\n";
    }

    void set_protection(DWORD protection) {
        if (data_ == nullptr) {
            std::cout << "Allocate memory first.\n";
            return;
        }

        DWORD previous_protection = 0;
        if (!VirtualProtect(
                data_,
                kVirtualAllocationBytes,
                protection,
                &previous_protection
            )) {
            win_memory_lab::throw_last_error("VirtualProtect");
        }
        protection_ = protection;
        std::cout << "Protection changed from " << previous_protection
                  << " to " << protection_ << ".\n";
    }

    void print_samples() const {
        if (data_ == nullptr) {
            std::cout << "Allocate memory first.\n";
            return;
        }
        if (protection_ == PAGE_NOACCESS) {
            std::cout << "The region is PAGE_NOACCESS. Restore read/write "
                         "protection before reading it.\n";
            return;
        }

        const SIZE_T count = kVirtualAllocationBytes / sizeof(int);
        std::cout << "First values:";
        for (SIZE_T index = 0; index < 8 && index < count; ++index) {
            std::cout << ' ' << data_[index];
        }
        std::cout << "\n";
    }

    void release() {
        if (data_ == nullptr) {
            std::cout << "Memory is not allocated.\n";
            return;
        }

        if (!VirtualFree(data_, 0, MEM_RELEASE)) {
            win_memory_lab::throw_last_error("VirtualFree");
        }
        data_ = nullptr;
        protection_ = PAGE_NOACCESS;
        std::cout << "Memory released.\n";
    }

private:
    void fill() {
        std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<int> distribution(0, 99);
        const SIZE_T count = kVirtualAllocationBytes / sizeof(int);

        for (SIZE_T index = 0; index < count; ++index) {
            data_[index] = distribution(generator);
        }
    }

    void release_noexcept() noexcept {
        if (data_ != nullptr) {
            VirtualFree(data_, 0, MEM_RELEASE);
            data_ = nullptr;
        }
    }

    int* data_ = nullptr;
    DWORD protection_ = PAGE_NOACCESS;
};

void print_menu() {
    std::cout << "\n1. Allocate and initialize memory\n"
              << "2. Set PAGE_NOACCESS\n"
              << "3. Restore PAGE_READWRITE\n"
              << "4. Read sample values\n"
              << "5. Release memory\n"
              << "0. Exit\n"
              << "> ";
}

}  // namespace

int main() {
    try {
        virtual_buffer buffer;
        int command = -1;

        std::cout << "Windows virtual memory demo\n"
                  << "===========================\n";
        while (command != 0 && std::cin) {
            print_menu();
            if (!(std::cin >> command)) {
                break;
            }

            switch (command) {
            case 1:
                buffer.allocate();
                break;
            case 2:
                buffer.set_protection(PAGE_NOACCESS);
                break;
            case 3:
                buffer.set_protection(PAGE_READWRITE);
                break;
            case 4:
                buffer.print_samples();
                break;
            case 5:
                buffer.release();
                break;
            case 0:
                break;
            default:
                std::cout << "Unknown command.\n";
                break;
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
