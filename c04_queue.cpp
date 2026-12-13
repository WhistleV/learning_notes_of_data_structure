#include <iostream>

#define MAXSIZE 10

//顺序队列的定义
struct SequenceQueue{
    int* element;
    int front;
    int rear;
};

//顺序队列的初始化
void InitializeSequenceQueue(SequenceQueue& queue) {
    queue.element = new int[MAXSIZE]();
    queue.front = queue.rear = 0;
}

//判断顺序队列是否为空
bool JudgeIsSequenceQueueEmpty(SequenceQueue& queue) {
    return (queue.front == queue.rear);
}

//判断顺序队列是否已满
bool JudgeIsSequenceQueueFull(SequenceQueue& queue) {
    return (queue.front == (queue.rear + 1) % MAXSIZE);
}

//顺序队列的入队
bool InsertElementsInSequenceQueue(SequenceQueue& queue, int elem) {
    if (JudgeIsSequenceQueueFull(queue)) {
        std::cerr << "Have no space to insert elements." << '\n';
        return false;
    }
    queue.element[queue.rear] = elem;
    queue.rear = (queue.rear + 1) % MAXSIZE;
    return true;
}

//顺序队列的出队
bool DeleteElementsInSequenceQueue(SequenceQueue& queue, int& elem) {
    if (JudgeIsSequenceQueueEmpty(queue)) {
        std::cerr << "The queue is empty." << '\n';
        return false;        
    }
    elem = queue.element[queue.front];
    queue.front = (queue.front + 1) % MAXSIZE;
    return true;
}

//顺序队列的长度获取
int GetLengthOfSequenceQueue(SequenceQueue& queue) {
    return (queue.rear - queue.front + MAXSIZE) % MAXSIZE;
}

//链队的定义
struct LinkQueueNode{
    int data;
    LinkQueueNode* next;
};

struct LinkQueue{
    LinkQueueNode* front;
    LinkQueueNode* rear;
};

//链队的初始化
void InitializeLinkQueue(LinkQueue& queue) {
    queue.front = queue.rear = new LinkQueueNode;
    queue.front->next = nullptr;
}

//链队的入队
void InsertElementsInLinkQueue(LinkQueue& queue, int elem) {
    LinkQueueNode* new_node = new LinkQueueNode;
    new_node->data = elem;
    new_node->next = nullptr;
    queue.rear->next = new_node;
    queue.rear = new_node;
}

//链队的出队
bool DeleteElementsInLinkQueue(LinkQueue& queue, int& elem) {
    if (queue.front->next == nullptr) {
        std::cerr << "The queue is empty." << '\n';
        return false;
    }
    LinkQueueNode* remove_node = queue.front->next;
    elem = remove_node->data;
    queue.front->next = remove_node->next;
    if (queue.rear == remove_node) {
        queue.rear = queue.front;
    }
    delete remove_node;
    remove_node = nullptr;
    return true;
}