#include <iostream>
using namespace std;
class Node {
private:
    int value;
    Node* next_node;
    Node* prev_node;
public:
    Node(int v = 0, Node* n = nullptr, Node* p = nullptr)
        : value(v), next_node(n), prev_node(p) {
    }

    int retrieve() const { return value; }
    Node* next() const { return next_node; }
    Node* prev() const { return prev_node; }

    void set_next(Node* n) { next_node = n; }
    void set_prev(Node* p) { prev_node = p; }

    friend class List;
};
class List {
private:
    Node* list_head;
    Node* list_tail;

public:
    List() : list_head(nullptr), list_tail(nullptr) {}

    ~List() {
        while (!empty()) {
            pop_front();
        }
    }

    bool empty() const {
        return list_head == nullptr;
    }

    Node* head() const { return list_head; }
    Node* tail() const { return list_tail; }

    int size() const {
        int count = 0;
        for (Node* ptr = head(); ptr != nullptr; ptr = ptr->next())
            ++count;
        return count;
    }

    int front() const {
        if (empty()) {
            cout << "list is empty.";
            return -1;
        }
        return list_head->retrieve();
    }

    int end() const {
        if (empty()) {
            cout << "empty list";
            return -1;
        }
        return list_tail->retrieve();
    }

    int count(int n) const {
        int node_count = 0;
        for (Node* ptr = head(); ptr != nullptr; ptr = ptr->next()) {
            if (ptr->retrieve() == n)
                ++node_count;
        }
        return node_count;
    }

    void push_front(int n) {
        Node* new_node = new Node(n, list_head, nullptr);
        if (empty()) {
            list_head = list_tail = new_node;
        }
        else {
            list_head->set_prev(new_node);
            list_head = new_node;
        }
    }

    void push_end(int n) {
        Node* new_node = new Node(n, nullptr, list_tail);
        if (empty()) {
            list_head = list_tail = new_node;
        }
        else {
            list_tail->set_next(new_node);
            list_tail = new_node;
        }
    }

    int pop_front() {
        if (empty()) {
            cout << "list is empty";
            return -1;
        }
        Node* temp = list_head;
        int v = temp->retrieve();

        list_head = list_head->next();
        if (list_head != nullptr)
            list_head->set_prev(nullptr);
        else
            list_tail = nullptr;

        delete temp;
        return v;
    }

    int pop_end() {
        if (empty()) {
            cout << "empty list";
            return -1;
        }
        Node* temp = list_tail;
        int v = temp->retrieve();

        list_tail = list_tail->prev();
        if (list_tail != nullptr)
            list_tail->set_next(nullptr);
        else
            list_head = nullptr;

        delete temp;
        return v;
    }
    int erase(int n) {
        int removed = 0;
        Node* curr = list_head;

        while (curr != nullptr) {
            if (curr->retrieve() == n) {
                Node* to_delete = curr;

                if (curr->prev() != nullptr)
                    curr->prev()->set_next(curr->next());
                else
                    list_head = curr->next();

                if (curr->next() != nullptr)
                    curr->next()->set_prev(curr->prev());
                else
                    list_tail = curr->prev();

                curr = curr->next();
                delete to_delete;
                ++removed;
            }
            else {
                curr = curr->next();
            }
        }
        return removed;
    }


    void display() const {
        if (empty()) {
            cout << "empty list";
            return;
        }
        for (Node* ptr = head(); ptr != nullptr; ptr = ptr->next()) {
            cout << ptr->retrieve();
        }
        cout << "null";
    }
};

int main() {
    List lst;
    cout << "doubly linked list";
    lst.push_front(70);
    lst.push_front(60);
    lst.push_end(80);
    lst.push_end(90);
    cout << "current List ";
    lst.display();

    cout << "front element: " << lst.front() << endl;
    cout << "last element: " << lst.end() << endl;
    cout << "size: " << lst.size() << endl;
    cout << "count: " << lst.count(70) << endl;

    cout << "Pop front: " << lst.pop_front() << endl;
    cout << "Pop end: " << lst.pop_end() << endl;

    cout << "after list ";
    lst.display();
    lst.push_end(70);
    lst.push_end(70);
    lst.display();

    cout << "pop items";
    int removed = lst.erase(70);
    cout << "removed " << removed << " nodes";

    cout << "list: ";
    lst.display();
    cout << "size: " << lst.size() << endl;
}