#include <iostream>
using namespace std;

class TreeNode {
public:
    int data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int val) {
        data = val;
        left = NULL;
        right = NULL;
    }
};


class QueueNode {
public:
    TreeNode* treeNode;
    QueueNode* next;

    QueueNode(TreeNode* tNode) {
        treeNode = tNode;
        next = NULL;
    }
};

class NodeQueue {
private:
    QueueNode* frontPtr;
    QueueNode* rearPtr;
    int count;

public:
    NodeQueue() {
        frontPtr = NULL;
        rearPtr = NULL;
        count = 0;
    }

    ~NodeQueue() {
        while (!empty()) {
            dequeue();
        }
    }

    bool empty() {
        return frontPtr == NULL;
    }

    int size() {
        return count;
    }

    void enqueue(TreeNode* tNode) {
        QueueNode* newNode = new QueueNode(tNode);
        if (empty()) {
            frontPtr = rearPtr = newNode;
        } else {
            rearPtr->next = newNode;
            rearPtr = newNode;
        }
        count++;
    }

    TreeNode* dequeue() {
        if (empty()) {
            return NULL;
        }
        QueueNode* temp = frontPtr;
        TreeNode* result = temp->treeNode;
        frontPtr = frontPtr->next;
        if (frontPtr == NULL) {
            rearPtr = NULL;
        }
        delete temp;
        count--;
        return result;
    }
};

// Approach 1 (Recursive - DFS)
int maxDepthDFS(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }

    int leftHeight = maxDepthDFS(root->left);
    int rightHeight = maxDepthDFS(root->right);

    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

//Approach 2 (Iterative - BFS)
int maxDepthBFS(TreeNode* root) {
    if (root == NULL) {
        return 0;
    }

    NodeQueue q;
    q.enqueue(root);
    int depth = 0;

    while (!q.empty()) {
        int levelSize = q.size();

        for (int i = 0; i < levelSize; i++) {
            TreeNode* current = q.dequeue();

            if (current->left != NULL) {
                q.enqueue(current->left);
            }
            if (current->right != NULL) {
                q.enqueue(current->right);
            }
        }
        depth++;
    }

    return depth;
}

void deleteTree(TreeNode* root) {
    if (root == NULL) {
        return;
    }
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {

    TreeNode* root = new TreeNode(10);
    root->left = new TreeNode(20);
    root->right = new TreeNode(30);
    root->left->left = new TreeNode(40);
    root->left->right = new TreeNode(50);
    root->left->left->left = new TreeNode(60);

    cout << "Max Depth (Recursive DFS): " << maxDepthDFS(root) << endl;
    cout << "Max Depth (Iterative BFS): " << maxDepthBFS(root) << endl;

    deleteTree(root);
    return 0;
}
