#include <iostream>

#define MAXSIZE 10

//顺序栈的定义
struct SequenceStack {
    int* base;
    int* top;
    int size;
};

//顺序栈的初始化
void InitializeSequenceStack(SequenceStack& stack) {
    stack.base = new int[MAXSIZE]();
    stack.top = stack.base;
    stack.size = MAXSIZE;
} 

//顺序栈的压栈
bool PushElementsInSequenceStack(SequenceStack& stack, int elem) {
    if ((stack.top - stack.base) == stack.size) {
        std::cerr << "Have no space to push elements." << '\n';
        return false;
    }
    *stack.top++ = elem;
    return true;
}

//顺序栈的创建
bool CreateSequenceStack(SequenceStack& stack, int wanted_size) {
    if (wanted_size <= stack.size) {
        int elem;
        for (int idx = 0; idx < wanted_size; ++idx) {
            std::cin >> elem;
            PushElementsInSequenceStack(stack, elem);
        }
        return true;
    } else {
        std::cerr << "The size of datas you want to enter is bigger than maxsize." << '\n';
        return false;
    }
}

//顺序栈的弹栈
bool PopElementsInSequenceStack(SequenceStack& stack, int& elem) {
    if (stack.base == stack.top) {
        std::cerr << "The stack is empty." << '\n';
        return false;
    }
    elem = *--stack.top;
    return true;
}

//顺序栈的容量获取
int GetSizeOfSequenceStack(const SequenceStack& stack) {
    return (stack.top - stack.base);
}

//判断顺序栈是否为空
bool JudgeIsSequenceStackEmpty(const SequenceStack& stack) {
    return static_cast<bool>(!GetSizeOfSequenceStack(stack));
}

//链栈的定义
struct LinkStackNode {
    int data;
    LinkStackNode* next; 
};
typedef LinkStackNode* LinkStack;

//链栈的初始化
void InitializeLinkStack(LinkStack& stack) {
    stack = new LinkStackNode;
    stack->next = nullptr;
}

//链栈的压栈
void PushElementsInLinkStack(LinkStack& stack, int elem) {
    LinkStackNode* new_node = new LinkStackNode;
    new_node->data = elem;
    new_node->next = stack;
    stack = new_node;
}

//链栈的弹栈
bool PopElementsInLinkStack(LinkStack& stack, int& elem) {
    if (!stack->next) {
        std::cerr << "The stack is empty." << '\n';
        return false;
    }
    LinkStackNode* remove_node = stack;
    elem = remove_node->data;
    stack = stack->next;
    delete remove_node;
    remove_node = nullptr;
    return true;
}

//链栈的创建
void CreateLinkStack(LinkStack& stack, int wanted_size) {
    int elem;
    for (int idx = 0; idx < wanted_size; ++idx) {
        std::cin >> elem;
        PushElementsInLinkStack(stack, elem);
    }
}