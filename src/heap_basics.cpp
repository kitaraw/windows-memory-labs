#include "win_memory_lab/heap.hpp"

#include <iomanip>
#include <iostream>
#include <string_view>

namespace {

constexpr SIZE_T kProcessHeapBytes = 16 * 1024 * 1024;
constexpr SIZE_T kPrivateHeapBytes = 512 * 1024;

void print_block_info(
    std::string_view name,
    HANDLE heap,
    const win_memory_lab::heap_block& block
) {
    std::cout << name << '\n'
              << "  heap handle: " << heap << '\n'
              << "  block address: " << block.data() << '\n'
              << "  allocated bytes: " << std::dec
              << block.size() << "\n\n";
}

}  // namespace

int main() {
    try {
        win_memory_lab::process_heap process_heap;
        win_memory_lab::heap_block process_block(
            process_heap.get(),
            kProcessHeapBytes,
            HEAP_ZERO_MEMORY
        );

        win_memory_lab::private_heap private_heap;
        win_memory_lab::heap_block private_block(
            private_heap.get(),
            kPrivateHeapBytes,
            HEAP_ZERO_MEMORY
        );

        std::cout << "Windows heap allocation demo\n"
                  << "===========================\n\n";
        print_block_info("Process heap", process_heap.get(), process_block);
        print_block_info("Private heap", private_heap.get(), private_block);
        std::cout << "All allocations are released automatically.\n";
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
