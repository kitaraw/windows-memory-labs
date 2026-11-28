#include "win_memory_lab/heap.hpp"

#include <algorithm>
#include <iostream>
#include <random>
#include <string_view>

namespace {

constexpr SIZE_T kProcessHeapBytes = 16 * 1024 * 1024;
constexpr SIZE_T kPrivateHeapBytes = 512 * 1024;

void fill_with_random_ints(
    win_memory_lab::heap_block& block,
    int upper_bound,
    std::mt19937& generator
) {
    auto* values = static_cast<int*>(block.data());
    const SIZE_T count = win_memory_lab::int_count(block.size());
    std::uniform_int_distribution<int> distribution(0, upper_bound);

    for (SIZE_T index = 0; index < count; ++index) {
        values[index] = distribution(generator);
    }
}

void print_samples(
    std::string_view name,
    const win_memory_lab::heap_block& block
) {
    const auto* values = static_cast<const int*>(block.data());
    const SIZE_T count = win_memory_lab::int_count(block.size());
    const SIZE_T sample_count = std::min<SIZE_T>(count, 8);

    std::cout << name << " samples:";
    for (SIZE_T index = 0; index < sample_count; ++index) {
        std::cout << ' ' << values[index];
    }
    std::cout << "\n";
}

}  // namespace

int main() {
    try {
        std::mt19937 generator(std::random_device{}());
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

        fill_with_random_ints(process_block, 500, generator);
        fill_with_random_ints(private_block, 5000, generator);

        std::cout << "Process heap vs private heap\n"
                  << "============================\n\n"
                  << "Process heap block: " << process_block.size()
                  << " bytes (" << win_memory_lab::int_count(process_block.size())
                  << " ints)\n"
                  << "Private heap block: " << private_block.size()
                  << " bytes (" << win_memory_lab::int_count(private_block.size())
                  << " ints)\n\n";

        print_samples("Process heap", process_block);
        print_samples("Private heap", private_block);
        std::cout << "\nBoth blocks are released by RAII wrappers.\n";
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
