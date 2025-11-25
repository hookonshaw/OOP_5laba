#include <gtest/gtest.h>
#include "stack.h"
#include "fixed_block.h"
#include <iostream>

class StackFixedBlockTest : public ::testing::Test {
protected:
    void SetUp() override {
        resource = new fixed_block_resource(sizeof(int), 20);
    }

    void TearDown() override {
        delete resource;
    }

    fixed_block_resource* resource;
};

TEST_F(StackFixedBlockTest, CreateStack) {
    std::cout << "Testing stack creation..." << std::endl;
    Stack<int> stack(5, resource);
    EXPECT_TRUE(stack.empty());
    EXPECT_EQ(stack.size(), 0);
    EXPECT_EQ(stack.capacity(), 5);
    std::cout << "Stack created successfully" << std::endl;
}

TEST_F(StackFixedBlockTest, SinglePushPop) {
    std::cout << "Testing single push/pop..." << std::endl;
    Stack<int> stack(5, resource);
    
    stack.push(42);
    EXPECT_FALSE(stack.empty());
    EXPECT_EQ(stack.size(), 1);
    EXPECT_EQ(stack.top(), 42);
    
    stack.pop();
    EXPECT_TRUE(stack.empty());
    std::cout << "Single push/pop works" << std::endl;
}

TEST_F(StackFixedBlockTest, MemoryTracking) {
    std::cout << "Testing memory tracking..." << std::endl;
    Stack<int> stack(3, resource);
    
    EXPECT_EQ(resource->allocated_count(), 0);
    
    stack.push(1);
    EXPECT_EQ(resource->allocated_count(), 1);
    
    stack.push(2);
    EXPECT_EQ(resource->allocated_count(), 2);
    
    stack.pop();
    EXPECT_EQ(resource->allocated_count(), 1);
    
    stack.clear();
    EXPECT_EQ(resource->allocated_count(), 0);
    
    std::cout << "Memory tracking works" << std::endl;
}

TEST_F(StackFixedBlockTest, MultiplePushPop) {
    std::cout << "Testing multiple push/pop..." << std::endl;
    Stack<int> stack(3, resource);
    
    stack.push(1);
    stack.push(2);
    stack.push(3);
    
    EXPECT_EQ(stack.top(), 3);
    stack.pop();
    EXPECT_EQ(stack.top(), 2);
    stack.pop();
    EXPECT_EQ(stack.top(), 1);
    stack.pop();
    
    EXPECT_TRUE(stack.empty());
    std::cout << "Multiple push/pop works" << std::endl;
}

TEST_F(StackFixedBlockTest, StackOverflow) {
    std::cout << "Testing stack overflow..." << std::endl;
    Stack<int> stack(2, resource);
    
    stack.push(1);
    stack.push(2);
    
    try {
        stack.push(3);
        FAIL() << "Expected std::runtime_error";
    } catch (const std::runtime_error& e) {
        EXPECT_STREQ(e.what(), "Stack capacity exceeded");
    } catch (...) {
        FAIL() << "Expected std::runtime_error";
    }
    std::cout << "Stack overflow handled correctly" << std::endl;
}

TEST_F(StackFixedBlockTest, EmptyStackErrors) {
    std::cout << "Testing empty stack errors..." << std::endl;
    Stack<int> stack(2, resource);
    
    try {
        stack.pop();
        FAIL() << "Expected std::runtime_error on pop";
    } catch (const std::runtime_error& e) {
        EXPECT_STREQ(e.what(), "Stack is empty");
    }
    
    try {
        stack.top();
        FAIL() << "Expected std::runtime_error on top";
    } catch (const std::runtime_error& e) {
        EXPECT_STREQ(e.what(), "Stack is empty");
    }
    std::cout << "Empty stack errors handled correctly" << std::endl;
}

int main(int argc, char **argv) {
    std::cout << "🚀 Starting Stack Tests..." << std::endl;
    ::testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();
    std::cout << "✅ Tests completed with result: " << result << std::endl;
    return result;
}