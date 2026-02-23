#include <iostream>
#include <cstdlib>
#include <cstring>
#include <string>
#include <ctime>
using namespace std;

class Student {
public:
    int id;
    string name;
    int age;
    Student(int id = 0, string name = "", int age = 0) : id(id), name(name), age(age) {}
};

class Node {
public:
    Student data;
    Node** ptrary;
    Node(int key, string name, int age, int level) {
        data = Student(key, name, age);
        ptrary = new Node*[level + 1];
        for (int i = 0; i <= level; i++) {
            ptrary[i] = NULL;
        }
    }
};

int maxLevel = 6;
float probability = 0.5;
int currentLevel = 0;
Node* nodptr;

int randomLevel() {
    int lvl = 0;
    while (((float)rand() / RAND_MAX) < probability && lvl < maxLevel)
        lvl++;
    return lvl;
}

Node* createNode(int key, string name, int age, int level) {
    Node* newNode = new Node(key, name, age, level);
    newNode->data.id = key;
    newNode->data.name = name;
    newNode->data.age = age;
    newNode->ptrary = new Node*[level + 1];
    for (int i = 0; i <= level; i++) {
        newNode->ptrary[i] = NULL;
    }
    return newNode;
}

void insert(Node* nodptr, int key, string name, int age) {
    Node* current = nodptr;
    Node* update[maxLevel + 1];
    for (int i = 0; i <= maxLevel; i++) {
        update[i] = NULL;
    }

    for (int i = currentLevel; i >= 0; i--) {
        while (current->ptrary[i] != NULL && current->ptrary[i]->data.id < key) {
            current = current->ptrary[i];
        }
        update[i] = current;
    }

    current = current->ptrary[0];
    if (current == NULL || current->data.id != key) {
        int r = randomLevel();
        if (r > currentLevel) {
            for (int i = currentLevel + 1; i < r + 1; i++) {
                update[i] = nodptr;
            }
            currentLevel = r;
        }

        Node* n = createNode(key, name, age, r);
        for (int i = 0; i <= r; i++) {
            n->ptrary[i] = update[i]->ptrary[i];
            update[i]->ptrary[i] = n;
        }
    }
}

void search(Node* nodptr, int key) {
    Node* current = nodptr;
    for (int i = currentLevel; i >= 0; i--) {
        while (current->ptrary[i] && current->ptrary[i]->data.id < key) {
            current = current->ptrary[i];
        }
    }
    current = current->ptrary[0];
    if (current && current->data.id == key) {
        cout << "Found Student: { ID: " << current->data.id << ", Name: " << current->data.name << ", Age: " << current->data.age << " }\n";
    } else {
        cout << "Student with ID " << key << " not found.\n";
    }
}

void display(Node* nodptr) {
    cout << "\nSkip List Contents:\n";
    for (int i = 0; i <= currentLevel; i++) {
        Node* node = nodptr->ptrary[i];
        cout << "Level " << i << ": ";
        while (node != NULL) {
            cout << "{ ID: " << node->data.id << ", Name: " << node->data.name << ", Age: " << node->data.age << " } -> ";
            node = node->ptrary[i];
        }
        cout << "NULL\n";
    }
}

int main() {
    srand((unsigned)time(0));
    nodptr = new Node(-1, "", -1, maxLevel);

    int id;
    string name;
    int age;
    cout << "Enter student details (ID, Name, Age). Enter -1 for ID to stop:\n";
    while (true) {
        cout << "ID    : ";
        cin >> id;
        if (id == -1) break;
        cout << "Name  : ";
        cin >> name;
        cout << "Age   : ";
        cin >> age;
        insert(nodptr, id, name, age);
    }

    display(nodptr);

    int search_id;
    cout << "Enter the Student ID to search: ";
    cin >> search_id;
    search(nodptr, search_id);

    return 0;
}

