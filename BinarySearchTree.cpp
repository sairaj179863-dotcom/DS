#include <iostream>
#include <string>
using namespace std;

struct File
{
    string name;
    File *left, *right;
};

File* insert(File* root, string name)
{
    if (root == NULL)
    {
        File* temp = new File;
        temp->name = name;
        temp->left = temp->right = NULL;
        return temp;
    }

    if (name < root->name)
        root->left = insert(root->left, name);
    else if (name > root->name)
        root->right = insert(root->right, name);

    return root;
}

void display(File* root)
{
    if (root == NULL)
        return;

    display(root->left);
    cout << root->name << " ";
    display(root->right);
}

void search(File* root, string key)
{
    if (root == NULL)
    {
        cout << "File not found!";
        return;
    }

    if (root->name == key)
        cout << "File found!";
    else if (key < root->name)
        search(root->left, key);
    else
        search(root->right, key);
}

int main()
{
    File* root = NULL;

    root = insert(root, "Report");
    root = insert(root, "Assignment");
    root = insert(root, "Project");
    root = insert(root, "Notes");

    cout << "Files in Alphabetical Order: ";
    display(root);

    cout << "\n\nSearching for Project: ";
    search(root, "Project");

    return 0;
}
