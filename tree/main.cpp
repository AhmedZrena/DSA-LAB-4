#include <iostream>

using namespace std;

class node
{
public:
    int data;
    node* left;
    node* right;

    node(int val)
    {
        data = val;
        left = NULL;
        right = NULL;
    }
};

class qNode
{
public:
    node* treeNode;
    qNode* next;

    qNode(node* n)
    {
        treeNode = n;
        next = NULL;
    }
};

class ptrQueue
{
public:
    ptrQueue()
    {
        front = NULL;
        rear = NULL;
    }

    ~ptrQueue()
    {
        while (!isEmpty())
        {
            dequeue();
        }
    }

    bool isEmpty()
    {
        return front == NULL;
    }

    int getSize()
    {
        int count = 0;
        qNode* curr = front;
        while (curr != NULL)
        {
            count++;
            curr = curr->next;
        }
        return count;
    }

    void enqueue(node* n)
    {
        qNode* temp = new qNode(n);
        if (rear == NULL)
        {
            front = rear = temp;
            return;
        }
        rear->next = temp;
        rear = temp;
    }

    node* dequeue()
    {
        if (isEmpty())
        {
            return NULL;
        }
        qNode* temp = front;
        node* val = temp->treeNode;
        front = front->next;

        if (front == NULL)
        {
            rear = NULL;
        }

        delete temp;
        return val;
    }

private:
    qNode* front;
    qNode* rear;
};

class tree
{
public:
    node* root;
    tree()
    {
        root = NULL;
    }

    void add(int val)
    {
        node* newNode = new node(val);
        if (root == NULL)
        {
            root = newNode;
            return;
        }

        node* curr = root;
        node* parent = NULL;
        while (curr != NULL)
        {
            parent = curr;
            if (val > curr->data)
            {
                curr = curr->right;
            }
            else
            {
                curr = curr->left;
            }
        }

        if (val > parent->data)
        {
            parent->right = newNode;
        }
        else
        {
            parent->left = newNode;
        }
    }

    bool findNodebyData(int val)
    {
        return getNodeByData(val) != NULL;
    }

    int getParent(int val)
    {
        node* p = getParentNode(val);
        if (p == NULL)
        {
            return -1;
        }
        return p->data;
    }

    // General DFT (loops over all nodes starting from root) left -> root -> right root will be passed form main
    void DFT(node* curr)
    {

        if (curr == NULL)
        {
            return;
        }
        DFT(curr->left);
        cout << curr->data << " ";
        DFT(curr->right);

    }

    // General BFT (loops over all nodes starting from root using ptrQueue)
    void BFT()
    {
        if (root == NULL)
        {
            return;
        }

        ptrQueue q;
        q.enqueue(root);

        while (!q.isEmpty())
        {
            node* curr = q.dequeue();
            cout << curr->data << " ";

            if (curr->left != NULL)
            {
                q.enqueue(curr->left);
            }
            if (curr->right != NULL)
            {
                q.enqueue(curr->right);
            }
        }
        cout << endl;
    }

    // 1.a. Max depth from root using DFS (recursive)
    int maxDepthDFS()
    {
        return dfsHeightHelper(root);
    }

    // 1.b. Max depth from root using BFS (iterative with ptrQueue)
    int maxDepthBFS()
    {
        if (root == NULL)
        {
            return 0;
        }

        ptrQueue q;
        q.enqueue(root);
        int depth = 0;

        while (!q.isEmpty())
        {
            int levelCount = q.getSize();
            depth++;

            for (int i = 0; i < levelCount; i++)
            {
                node* curr = q.dequeue();
                if (curr->left != NULL)
                {
                    q.enqueue(curr->left);
                }
                if (curr->right != NULL)
                {
                    q.enqueue(curr->right);
                }
            }
        }

        return depth;
    }

private:


    int dfsHeightHelper(node* curr)
    {
        if (curr == NULL)
        {
            return 0;
        }
        int leftH = dfsHeightHelper(curr->left);
        int rightH = dfsHeightHelper(curr->right);
        int maxChild = (leftH > rightH) ? leftH : rightH;
        return 1 + maxChild;
    }

    node* getNodeByData(int val)
    {
        node* curr = root;
        while (curr != NULL)
        {
            if (curr->data == val)
            {
                return curr;
            }
            else if (val > curr->data)
            {
                curr = curr->right;
            }
            else
            {
                curr = curr->left;
            }
        }
        return NULL;
    }

    node* getParentNode(int val)
    {
        node* child = getNodeByData(val);
        if (child == NULL || child == root)
        {
            return NULL;
        }

        node* parent = root;
        while (parent != NULL)
        {
            if (parent->left == child || parent->right == child)
            {
                return parent;
            }
            else if (val > parent->data)
            {
                parent = parent->right;
            }
            else
            {
                parent = parent->left;
            }
        }
        return NULL;
    }
};

int main()
{
    tree t;
    t.add(50);
    t.add(30);
    t.add(70);
    t.add(20);
    t.add(40);
    t.add(60);
    t.add(80);
    t.add(10);
    t.add(35);
    t.add(65);
    t.add(90);
    t.add(85);

    cout << "DFT: ";
    t.DFT(t.root);
    cout<<endl;

    cout << "BFT: ";
    t.BFT();

    cout << "Max Depth (DFS): " << t.maxDepthDFS() << endl;
    cout << "Max Depth (BFS): " << t.maxDepthBFS() << endl;

    cout << t.findNodebyData(40) << endl;
    cout << t.findNodebyData(100) << endl;
    cout << t.getParent(50) << endl;
    cout << t.getParent(85) << endl;
    cout << t.getParent(100) << endl;

    return 0;
}
