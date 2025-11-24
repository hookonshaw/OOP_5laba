#include <iostream>
#include <memory_resource>

#include "stack.h"
#include "fixed_block.h"

int main() {
    const size_t BLOCK_SIZE = sizeof(int);
    const size_t BLOCK_COUNT = 10;
    
    fixed_block_resource pool(BLOCK_SIZE, BLOCK_COUNT);
    
    std::cout << "Total blocks: " << pool.total_blocks() << std::endl;
    std::cout << "Free blocks: " << pool.free_count() << std::endl;
    
    Stack<int> stack(8, &pool);
    
    try {
        for (int i = 0; i < 8; ++i) {
            stack.push(i);
            std::cout << "Pushed: " << i << ", Free blocks: " << pool.free_count() << ", Allocated: " << pool.allocated_count() << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }
    
    std::cout << "Stack size: " << stack.size() << std::endl;
    
    if (!stack.empty()) {
        std::cout << "Top element: " << stack.top() << std::endl;
    }
    
    while (!stack.empty()) {
        std::cout << "Popped: " << stack.top() << ", Free blocks: " << pool.free_count() << std::endl;
        stack.pop();
    }
    
    std::cout << "Final free blocks: " << pool.free_count() << std::endl;
    std::cout << "Final allocated blocks: " << pool.allocated_count() << std::endl;
    
    return 0;
}