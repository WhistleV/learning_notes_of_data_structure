#include <iostream>

#define MAXSIZE 10

/**
 * 销毁和二次解引用需验空
 * 取值、插入和删除看范围
 * 查找报结果
 */


//顺序表的定义
struct SequentialList {
    int* element;
    int length;
};

//顺序表的初始化
void InitializeSequentialList(SequentialList& list) {
    list.element = new int[MAXSIZE]();
    list.length = 0;
}

//顺序表的销毁
bool DestroySequentialList(SequentialList& list) {
    if (list.element) {
        delete[] list.element;
        list.element = nullptr;
        list.length = 0;
        return true;
    } else {
        std::cerr << "Empty sequential list." << '\n';
        return false;
    }
}

//顺序表的创建
void CreateSequentialList(SequentialList& list) {
    for (int idx = 0; idx < list.length; ++idx) {
        int elem;
        std::cin >> elem;
        list.element[idx] = elem;
    }
}

//判断顺序表是否为空
bool JudgeSequentialListIsEmpty(const SequentialList& list) {
    return !static_cast<bool>(list.length);
}

//顺序表的取值
int GetElementsInSequentialList(const SequentialList& list, int pos, int& elem) {
    if (pos < 1 || pos > list.length) {
        std::cerr << "Out of range." << '\n';
        return false;
    }
    elem = list.element[pos - 1];
    return true;
}

//顺序表的查找
bool LocateElementsInSequentialList(const SequentialList& list, int elem, int& pos) {
    for (int idx = 0; idx < list.length; ++idx) {
        if (list.element[idx] == elem) {
            pos = idx + 1;
            return true;
        }
    }
    std::cerr << "Cant find." << '\n';
    return false;
}

//顺序表的插入
bool InsertElementsInSequentialList(SequentialList& list, int pos, int elem) {
    if (list.length >= MAXSIZE) {
        std::cerr << "Have no space to insert elements." << '\n';
        return false;
    }
    if (pos < 1 || pos > list.length + 1) {
        std::cerr << "Wrong insert position." << '\n';
        return false;
    }
    for (int idx = list.length; idx >= pos; --idx) {
        list.element[idx] = list.element[idx - 1];
    }
    list.element[pos - 1] = elem;
    list.length++;
    return true;
}

//顺序表的删除
bool RemoveElementsInSequentialList(SequentialList& list, int pos) {
    if (list.length == 0) {
        std::cerr << "Have no space to remove elements;" << '\n';
        return false;
    }
    if (pos < 1 || pos > list.length) {
        std::cerr << "Wrong remove position." << '\n';
        return false;
    }
    for (int idx = pos; idx < list.length; ++idx) {
        list.element[idx - 1] = list.element[idx];
    }
    list.length--;
    return true;
}

//单向链表的定义
struct SinglyLinkedListNode {
    int data;
    SinglyLinkedListNode* next;
};
typedef SinglyLinkedListNode* SinglyLinkedList;

//单向链表的初始化
void InitializeSinglyLinkedList(SinglyLinkedList& list) {
    list = new SinglyLinkedListNode;
    list->next = nullptr;
}

//头插法创建单向链表
void HeadCreateSinglyLinkedList(SinglyLinkedList& list, int length) {
    for (int idx = 0; idx < length; ++idx) {
        SinglyLinkedListNode* new_node = new SinglyLinkedListNode;
        std::cin >> new_node->data;
        new_node->next = list->next;
        list->next = new_node;
    } 
}

//尾插法创建单向链表
void TailCreateSinglyLinkedList(SinglyLinkedList& list, int length) {
    SinglyLinkedListNode* tail = list;
    for (int idx = 0; idx < length; ++idx) {
        SinglyLinkedListNode* new_node = new SinglyLinkedListNode;
        std::cin >> new_node->data;
        new_node->next = tail->next;
        tail->next = new_node;
        tail = tail->next;
    }
}

//判断单向链表是否为空
bool JudgeSinglyLinkedListIsEmpty(const SinglyLinkedList& list) {
    return (!list->next);
}

//单向链表的销毁
bool DestroySinglyLinkedList(SinglyLinkedList& list) {
    if (!list) {
        std::cerr << "Empty singly linked list." << '\n';
        return false;
    }
    while (list) {
        auto temp = list->next;
        delete list;
        list = temp;
    }
    return true;
}

//单向链表的长度获取
int GetLengthOfSinglyLinkedList(const SinglyLinkedList& list) {
    SinglyLinkedListNode* now_node = list->next;
    int length = 0;
    while (now_node) {
        length++;
        now_node = now_node->next;
    }
    return length;
}

//单向链表的取值
bool GetElementsInSinglyLinkedList(const SinglyLinkedList& list, int pos, int& elem) {
    SinglyLinkedListNode* now_node = list;
    if ((pos < 1) || (pos > GetLengthOfSinglyLinkedList(list))) {
        std::cerr << "Out of range." << '\n';
        return false;
    }
    for (int idx = 0; idx < pos; ++idx) {
        now_node = now_node->next;
    }
    elem = now_node->data;
    return true;
}

//单向链表的查找
bool LocateElementsInSinglyLinkedList(const SinglyLinkedList& list, int elem, int& pos) {
    SinglyLinkedListNode* now_node = list->next;
    int now_pos = 1;
    while (now_node) {
        if (now_node->data == elem) {
            pos = now_pos;
            return true;
        }
        now_node = now_node->next;
        now_pos++;
    }
    std::cerr << "Cant find." << '\n';
    return false;
}

//单向链表的插入
bool InsertElementsInSinglyLinkedList(SinglyLinkedList& list, int pos, int elem) {
    SinglyLinkedListNode* now_node = list;
    if (pos < 1) {
        std::cerr << "Wrong insert position." << '\n';
        return false;
    }
    for (int idx = 0; idx < pos - 1; ++idx) {
        now_node = now_node->next;
        if (!now_node) {
            std::cerr << "Wrong insert position." << '\n';
            return false;
        }
    }
    SinglyLinkedListNode* insert_node = new SinglyLinkedListNode;
    insert_node->data = elem;
    insert_node->next = now_node->next;
    now_node->next = insert_node;
    return true;
}

//单向链表的删除
bool RemoveElementsInSinglyLinkedList(SinglyLinkedList& list, int pos) {
    if (pos < 1) {
        std::cerr << "Wrong remove position." << '\n';
        return false;
    }
    SinglyLinkedListNode* now_node = list;
    for (int idx = 0; idx < pos - 1; ++idx) {
        now_node = now_node->next;
        if (!now_node) {
            std::cerr << "Wrong remove position." << '\n';
            return false;
        }
    }
    SinglyLinkedListNode* remove_node = now_node->next;
    if (remove_node == nullptr) {
        std::cerr << "Wrong remove position." << '\n';
        return false;
    }
    now_node->next = remove_node->next;
    delete remove_node;
    remove_node = nullptr;
    return true;
}

//两个单向有序链表的合并
void MergeTwoSinglyLinkedLists(SinglyLinkedList& list_a, SinglyLinkedList& list_b, SinglyLinkedList& list_c) {
    SinglyLinkedListNode* now_node_of_a = list_a->next;
    SinglyLinkedListNode* now_node_of_b = list_b->next;
    SinglyLinkedListNode* now_node_of_c = list_a;
    while (now_node_of_a && now_node_of_b) {
        if (now_node_of_a->data <= now_node_of_b->data) {
            now_node_of_c->next = now_node_of_a;
            now_node_of_a = now_node_of_a->next;
        } else {
            now_node_of_c->next = now_node_of_b;
            now_node_of_b = now_node_of_b->next;
        }
        now_node_of_c = now_node_of_c->next;
    }
    now_node_of_c->next = now_node_of_a ? now_node_of_a : now_node_of_b;
    delete list_b;
    list_b = nullptr;
    list_c = list_a;
}

//循环链表的定义
struct CircularSinglyLinkedListNode {
    int data;
    CircularSinglyLinkedListNode* next;
};
typedef CircularSinglyLinkedListNode* CircularSinglyLinkedList;

//循环链表的初始化
void InitializeCircularSinglyLinkedList(CircularSinglyLinkedList& list) {
    list = new CircularSinglyLinkedListNode;
    list->next = list;
}

//双向链表的定义
struct DoublyLinkedListNode {
    int data;
    DoublyLinkedListNode* prior;
    DoublyLinkedListNode* next;
};
typedef DoublyLinkedListNode* DoublyLinkedList;

//双向链表的初始化
void InitializeDoublyLinkedList(DoublyLinkedList& list) {
    list = new DoublyLinkedListNode;
    list->prior = nullptr;
    list->next = nullptr;
}

//头插法创建双向链表
void HeadCreateDoublyLinkedList(DoublyLinkedList& list, int length) {
    for (int idx = 0; idx < length; ++idx) {
        DoublyLinkedListNode* new_node = new DoublyLinkedListNode;
        std::cin >> new_node->data;
        new_node->prior = list;
        new_node->next = list->next;
        if (list->next) {
            list->next->prior = new_node;
        }
        list->next = new_node;
    }
}

//尾插法创建双向链表
void TailCreateDoublyLinkedList(DoublyLinkedList& list, int length) {
    DoublyLinkedListNode* tail = list;
    for (int idx = 0; idx < length; ++idx) {
        DoublyLinkedListNode* new_node = new DoublyLinkedListNode;
        std::cin >> new_node->data;
        new_node->prior = tail;
        new_node->next = tail->next;
        tail->next = new_node;
        tail = tail->next;
    }
}

//双向链表的插入
bool InsertElementsInDoublyLinkedList(DoublyLinkedList& list, int pos, int elem) {
    DoublyLinkedListNode* now_node = list;
    if (pos < 1) {
        std::cerr << "Wrong insert position." << '\n';
        return false;
    }
    for (int idx = 0; idx < pos - 1; ++idx) {
        now_node = now_node->next;
        if (!now_node) {
            std::cerr << "Wrong insert position." << '\n';
            return false;
        }
    }
    DoublyLinkedListNode* insert_node = new DoublyLinkedListNode;
    insert_node->data = elem;
    insert_node->prior = now_node;
    insert_node->next = now_node->next;
    now_node->next = insert_node;
    if (insert_node->next) {
        insert_node->next->prior = insert_node;
    }
    return true;
}

//双向链表的删除
bool RemoveElementsInDoublyLinkedList(DoublyLinkedList& list, int pos) {
    DoublyLinkedListNode* now_node = list;
    if (pos < 1) {
        std::cerr << "Wrong remove position." << '\n';
        return false;
    }
    for (int idx = 0; idx < pos - 1; ++idx) {
        now_node = now_node->next;
        if (!now_node) {
            std::cerr << "Wrong remove position." << '\n';
            return false;
        }
    }
    DoublyLinkedListNode* remove_node = now_node->next;
    if (remove_node == nullptr) {
        std::cerr << "Wrong remove position." << '\n';
        return false;
    }
    now_node->next = remove_node->next;
    if (remove_node->next) {
        remove_node->next->prior = now_node;
    }
    delete remove_node;
    remove_node = nullptr;
    return true;
}

int main() {
    return 0;
}