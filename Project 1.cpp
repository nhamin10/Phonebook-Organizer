#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

const int SIZE = 10;
struct HashNode{
    string name;
    string phone;
    HashNode* next;
};

struct TreeNode{
    string name;
    string phone;
    TreeNode* left;
    TreeNode* right;
};

HashNode* table[SIZE] = {NULL};
TreeNode* root = NULL;

// Hash Function
int hashFunction(string name){
    int sum=0;
    for (int i=0; i<name.length(); i++){
        sum = sum+name[i];
    }
    return sum % SIZE;
}

// Search in Hash Table
HashNode* searchHash(string name){
    int index = hashFunction(name);
    HashNode* current = table[index];
    while (current!=NULL){
        if (current->name == name){
            return current;
        }
        current=current->next;
    }
    return NULL;
}

// Insert into Hash Table
void insertHash(string name, string phone){
    int index=hashFunction(name);
    HashNode* newNode = new HashNode;

    newNode->name = name;
    newNode->phone = phone;
    newNode->next = table[index];
    table[index] = newNode;
}

//  Delete from Hash Table
void deleteHash(string name){
    int index = hashFunction(name);

    HashNode* current = table[index];
    HashNode* previous = NULL;

    while (current != NULL){
        if (current->name == name){
            if (previous == NULL){
                table[index] = current->next;
            }
            else
                {previous->next = current->next;
            }
            delete current;
            return;
        }
        previous = current;
        current = current->next;
    }
}

// Insert into BST
TreeNode* insertBST(TreeNode* node, string name, string phone){
    if (node == NULL){
        TreeNode* newNode = new TreeNode;

        newNode->name = name;
        newNode->phone = phone;
        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    if (name < node->name){
        node->left = insertBST(node->left, name, phone);
    }
    else if (name > node->name){
        node->right = insertBST(node->right, name, phone);
    }
    return node;
}

// Minimum Node in BST
TreeNode* findMinimum(TreeNode* node){
    while (node->left != NULL){
        node = node->left;
    }
    return node;
}


// Delete
TreeNode* deleteBST(TreeNode* node, string name){
    if (node == NULL){
        return NULL;
    }

    if (name < node->name){
        node->left = deleteBST(node->left, name);
    }
    else if (name > node->name){
        node->right = deleteBST(node->right, name);
    }
    else
    {if (node->left == NULL){
            TreeNode* temp = node->right;
            delete node;
            return temp;
        }
        else if (node->right == NULL){
            TreeNode* temp = node->left;
            delete node;
            return temp;
        }

        TreeNode* temp = findMinimum(node->right);

        node->name = temp->name;
        node->phone = temp->phone;

        node->right = deleteBST(node->right, temp->name);
    }
    return node;
}


//Display BST using Inorder Traversal
void displayBST(TreeNode* node){
    if (node == NULL){
        return;
    }

    displayBST(node->left);

    cout << "Name: " << node->name;
    cout << " | Phone: " << node->phone << endl;

    displayBST(node->right);
}


// Save Contacts
void saveToFile(){
    ofstream file("contacts.txt");
    for (int i = 0; i < SIZE; i++){
        HashNode* current = table[i];

        while (current!=NULL){
            file << current->name << "|";
            file << current->phone << endl;

            current = current->next;
        }
    }
    file.close();
}

// Load Contacts from File
void loadFromFile(){
    ifstream file("contacts.txt");
    string line;

    while (getline(file, line)){
        stringstream ss(line);
        string name;
        string phone;

        getline(ss, name, '|');
        getline(ss, phone);

        if (name !="" && searchHash(name)==NULL){
            insertHash(name, phone);
            root = insertBST(root, name, phone);
        }
    }
    file.close();
}


// Add Contact
void addContact(){
    string name, phone;
    cout << "Enter Name: ";
    getline(cin, name);

    if (name == ""){
        cout << "Name cannot be empty!\n";
        return;
    }

    if (searchHash(name) != NULL){
        cout << "Contact already exists!\n";
        return;
    }
    cout << "Enter Phone Number: ";
    getline(cin, phone);

    insertHash(name, phone);
    root = insertBST(root, name, phone);

    saveToFile();

    cout << "Contact Added Successfully!\n";
}

// Search Contact
void searchContact(){
    string name;
    cout << "Enter Name to Search: ";
    getline(cin, name);

    HashNode* result = searchHash(name);
    if (result==NULL){
        cout << "Contact Not Found!\n";
    }
    else
    {
        cout << "Contact Found!\n";
        cout << "Name: " << result->name << endl;
        cout << "Phone: " << result->phone << endl;
    }
}


// Edit Contact
void editContact(){
    string oldName, newName, newPhone;

    cout << "Enter Current Name: ";
    getline(cin, oldName);

    HashNode* result = searchHash(oldName);

    if(result==NULL){
        cout << "Contact Not Found!\n";
        return;
    }

    cout << "Enter New Name: ";
    getline(cin, newName);

    cout << "Enter New Phone: ";
    getline(cin, newPhone);

    if (newName== ""){
        cout << "Name cannot be empty!\n";
        return;
    }

    if(newName!= oldName && searchHash(newName)!= NULL){
        cout << "This Name Already Exists!\n";
        return;
    }

    deleteHash(oldName);
    root=deleteBST(root, oldName);

    insertHash(newName, newPhone);
    root = insertBST(root, newName, newPhone);

    saveToFile();

    cout << "Contact Updated Successfully!\n";
}


//  Delete Contact
void deleteContact(){
    string name;

    cout << "Enter Name to Delete: ";
    getline(cin, name);

    if (searchHash(name)== NULL){
        cout << "Contact Not Found!\n";
        return;
    }

    deleteHash(name);
    root = deleteBST(root, name);

    saveToFile();

    cout << "Contact Deleted Successfully!\n";
}


//  Main Function
int main(){
    loadFromFile();
    int choice;

    while (true){
        cout << "\nPHONEBOOK ORGANIZER\n";

        cout << "1. Add Contact\n";
        cout << "2. Search Contact\n";
        cout << "3. Edit Contact\n";
        cout << "4. Delete Contact\n";
        cout << "5. Display All Contacts\n";
        cout << "6. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        cin.ignore();

        switch (choice){
            case 1:
                addContact();
                break;

            case 2:
                searchContact();
                break;

            case 3:
                editContact();
                break;

            case 4:
                deleteContact();
                break;

            case 5:
                if (root==NULL){
                    cout << "Phonebook is Empty!\n";
                }
                else
                {
                    cout << "\nAll Contacts\n";
                    displayBST(root);
                }
                break;

            case 6:
                saveToFile();
                cout << "Program Closed!\n";
                return 0;

            default:
                cout << "Invalid Choice!\n";
        }
    }

    return 0;
}
