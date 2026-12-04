#include <iostream>
#include <queue>
using namespace std;

struct Product {
    int id;
    string name;
    int quantity;
    int price;
};

struct Node {
    Product data;
    Node *left, *right;
};

Node* createNode(Product p) {
    Node* temp = new Node;
    temp->data = p;
    temp->left = NULL;
    temp->right = NULL;
    return temp;
}

Node* insert(Node* root, Product p) {
    if (root == NULL)
        return createNode(p);

    if (p.id < root->data.id)
        root->left = insert(root->left, p);
    else if (p.id > root->data.id)
        root->right = insert(root->right, p);
    else
        cout << "Product ID already exists!\n";

    return root;
}

Node* search(Node* root, int id) {
    if (root == NULL || root->data.id == id)
        return root;

    if (id < root->data.id)
        return search(root->left, id);

    return search(root->right, id);
}

Node* findMin(Node* root) {
    while (root->left != NULL)
        root = root->left;

    return root;
}

Node* deleteProduct(Node* root, int id) {
    if (root == NULL)
        return NULL;

    if (id < root->data.id)
        root->left = deleteProduct(root->left, id);
    else if (id > root->data.id)
        root->right = deleteProduct(root->right, id);
    else {
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteProduct(root->right, temp->data.id);
    }

    return root;
}

void display(Product p) {
    cout << "\nProduct ID: " << p.id;
    cout << "\nProduct Name: " << p.name;
    cout << "\nQuantity: " << p.quantity;
    cout << "\nPrice: " << p.price << "\n";
}

void preorder(Node* root) {
    if (root != NULL) {
        display(root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        display(root->data);
        inorder(root->right);
    }
}

void postorder(Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        display(root->data);
    }
}

void levelOrder(Node* root) {
    if (root == NULL) {
        cout << "No products available!\n";
        return;
    }

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();

        display(temp->data);

        if (temp->left != NULL)
            q.push(temp->left);

        if (temp->right != NULL)
            q.push(temp->right);
    }
}

void updateProduct(Node* root, int id) {
    Node* temp = search(root, id);

    if (temp == NULL) {
        cout << "Product not found!\n";
        return;
    }

    cout << "Enter new product name: ";
    cin >> ws;
    getline(cin, temp->data.name);

    cout << "Enter new quantity: ";
    cin >> temp->data.quantity;

    cout << "Enter new price: ";
    cin >> temp->data.price;

    cout << "Product updated successfully!\n";
}

void insertHeap(Product heap[], int &n, Product p) {
    n++;
    int i = n;
    heap[i] = p;

    while (i > 1 && heap[i].quantity < heap[i/2].quantity) {
        swap(heap[i], heap[i/2]);
        i = i/2;
    }
}

Product deleteHeap(Product heap[], int &n) {
    Product p = heap[1];
    heap[1] = heap[n];
    n--;

    int i = 1;

    while (2*i <= n) {
        int child = 2*i;

        if (child+1 <= n &&
            heap[child+1].quantity < heap[child].quantity)
            child++;

        if (heap[i].quantity <= heap[child].quantity)
            break;

        swap(heap[i], heap[child]);
        i = child;
    }

    return p;
}

void collectProducts(Node* root, Product heap[], int &n) {
    if (root == NULL)
        return;

    if (root->data.quantity <= 10)
        insertHeap(heap, n, root->data);

    collectProducts(root->left, heap, n);
    collectProducts(root->right, heap, n);
}

void restocking(Node* root) {
    Product heap[100];
    int n = 0;

    collectProducts(root, heap, n);

    if (n == 0) {
        cout << "No urgent restocking required!\n";
        return;
    }

    cout << "\nUrgent Restocking Requests:\n";

    while (n > 0) {
        Product p = deleteHeap(heap, n);
        display(p);
    }
}

int main() {
    Node* root = NULL;
    Product p;
    int choice, id;

    do {
        cout << "\n===== SMART WAREHOUSE INVENTORY SYSTEM =====\n";
        cout << "1. Add Product\n";
        cout << "2. Update Product\n";
        cout << "3. Delete Product\n";
        cout << "4. Search Product\n";
        cout << "5. Preorder Traversal\n";
        cout << "6. Inorder Traversal\n";
        cout << "7. Postorder Traversal\n";
        cout << "8. Level Order Traversal\n";
        cout << "9. Urgent Restocking Requests\n";
        cout << "10. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Product ID: ";
            cin >> p.id;

            cout << "Enter Product Name: ";
            cin >> ws;
            getline(cin, p.name);

            cout << "Enter Quantity: ";
            cin >> p.quantity;

            cout << "Enter Price: ";
            cin >> p.price;

            if (p.quantity < 0 || p.price < 0) {
                cout << "Invalid quantity or price!\n";
                break;
            }

            root = insert(root, p);
            break;

        case 2:
            cout << "Enter Product ID to update: ";
            cin >> id;
            updateProduct(root, id);
            break;

        case 3:
            cout << "Enter Product ID to delete: ";
            cin >> id;

            if (search(root, id) == NULL)
                cout << "Product not found!\n";
            else {
                root = deleteProduct(root, id);
                cout << "Product deleted successfully!\n";
            }
            break;

        case 4:
            cout << "Enter Product ID to search: ";
            cin >> id;

            if (search(root, id) == NULL)
                cout << "Product not found!\n";
            else
                display(search(root, id)->data);
            break;

        case 5:
            cout << "\nPreorder Traversal:\n";
            preorder(root);
            break;

        case 6:
            cout << "\nInorder Traversal:\n";
            inorder(root);
            break;

        case 7:
            cout << "\nPostorder Traversal:\n";
            postorder(root);
            break;

        case 8:
            cout << "\nLevel Order Traversal:\n";
            levelOrder(root);
            break;

        case 9:
            restocking(root);
            break;

        case 10:
            cout << "Thank you!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 10);

    return 0;
}
