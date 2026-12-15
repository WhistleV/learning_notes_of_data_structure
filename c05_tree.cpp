#include <iostream>

struct SqStack{};
void InitSqStack(SqStack& stack) {}
void Push(SqStack& stack, auto elem) {}
void Pop(SqStack& stack, auto& elem) {}
bool IsEmptyStack(SqStack& stack) {}
struct SqQueue{};
void InitSqQueue(SqQueue& queue) {}
void EnQueue(SqQueue& queue, auto elem) {}
void DeQueue(SqQueue& queue, auto& elem) {}
bool IsEmptyQueue(SqQueue& queue) {}

//二叉树的定义
struct BinaryTreeNode{
    int data;
    BinaryTreeNode* lchild;
    BinaryTreeNode* rchild;
};
typedef BinaryTreeNode* BinaryTree;

//二叉树的先序遍历DLR
void PreOrderTraverse(const BinaryTree& tree) {
    if (tree) {
        std::cout << tree->data << ' ';
        PreOrderTraverse(tree->lchild);
        PreOrderTraverse(tree->rchild);
    }
}

//二叉树的中序遍历LDR
void InOrderTraverse(const BinaryTree& tree) {
    if (tree) {
        InOrderTraverse(tree->lchild);
        std::cout << tree->data << ' ';
        InOrderTraverse(tree->rchild);
    }
}

void InOrderTraverse(const BinaryTree& tree) {
    SqStack stack;
    InitSqStack(stack);
    BinaryTreeNode* now_node = tree;
    while (now_node || !IsEmptyStack(stack)) {
        if (now_node) {
            Push(stack, now_node);
            now_node = now_node->lchild;
        } else {
            Pop(stack, now_node);
            std::cout << now_node->data << ' ';
            now_node = now_node->rchild;
        }
    }
}

//二叉树的后序遍历LRD
void PostOrderTraverse(const BinaryTree& tree) {
    if (tree) {
        PostOrderTraverse(tree->lchild);
        PostOrderTraverse(tree->rchild);
        std::cout << tree->data << ' ';
    }
}

//二叉树的层次遍历
void LevelOrderTraverse(const BinaryTree& tree) {
    SqQueue queue;
    InitSqQueue(queue);
    BinaryTreeNode* now_node = tree;
    EnQueue(queue, now_node);
    while (!IsEmptyQueue(queue)) {
        DeQueue(queue, now_node);
        std::cout << now_node->data << ' ';
        if (now_node->lchild != nullptr) {
            EnQueue(queue, now_node->lchild);
        }
        if (now_node->rchild != nullptr) {
            EnQueue(queue, now_node->rchild);
        }
    }
}

//二叉树的建立
bool CreateBinaryTree(BinaryTree& tree) {
    int elem;
    std::cin >> elem;
    if (elem == -1) {
        return false;
    }
    tree = new BinaryTreeNode;
    tree->data = elem;
    CreateBinaryTree(tree->lchild);
    CreateBinaryTree(tree->rchild);
    return true;
}

//二叉树的复制
bool CopyBinaryTree(const BinaryTree& tree, BinaryTree& new_tree) {
    if (tree == nullptr) {
        return false;
    }
    new_tree = new BinaryTreeNode;
    new_tree->data = tree->data;
    CopyBinaryTree(tree->lchild, new_tree->lchild);
    CopyBinaryTree(tree->rchild, new_tree->rchild);
    return true;
}

//二叉树的深度获取
int GetDepthOfBinaryTree(const BinaryTree& tree) {
    if (tree == nullptr) {
        return 0;
    }
    int left_depth = GetDepthOfBinaryTree(tree->lchild);
    int right_depth = GetDepthOfBinaryTree(tree->rchild);
    if (left_depth > right_depth) {
        return left_depth + 1;
    } else {
        return right_depth + 1;
    }
}

//二叉树的节点数获取
int GetCountOfBinaryTree(const BinaryTree& tree) {
    if (tree == nullptr) {
        return 0;
    }
    return GetCountOfBinaryTree(tree->lchild) + GetCountOfBinaryTree(tree->rchild) + 1;
}

//二叉树的叶子节点数获取
int GetLeavesCountOfBinaryTree(const BinaryTree& tree) {
    if (tree == nullptr) {
        return 0;
    }
    if (tree->lchild == nullptr && tree->rchild == nullptr) {
        return 1;
    }
    return GetLeavesCountOfBinaryTree(tree->lchild) + GetLeavesCountOfBinaryTree(tree->rchild);
}

//中序线索二叉树的构建
struct InThreadingBinaryTreeNode{
    int data;
    InThreadingBinaryTreeNode* lchild;
    InThreadingBinaryTreeNode* rchild;
    int ltag, rtag;
};
typedef InThreadingBinaryTreeNode* InThreadingBinaryTree;

InThreadingBinaryTreeNode* pre_node = nullptr;

void CreateInThreadingBinaryTree(InThreadingBinaryTree& tree) {
    if (tree) {
        CreateInThreadingBinaryTree(tree->lchild);
        if (!tree->lchild) {
            tree->ltag = 1;
            tree->lchild = pre_node;
        } else {
            tree->ltag = 0;
        }
        if (pre_node != nullptr && !pre_node->rchild) {
            pre_node->rtag = 1;
            pre_node->rchild = tree;
        } else {
            pre_node->rtag = 0;
        }
        pre_node = tree;
        CreateInThreadingBinaryTree(tree->rchild);
    }
}