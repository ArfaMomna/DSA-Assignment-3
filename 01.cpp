#include <iostream>
using namespace std;

class Node {
    friend class LinkedList;
private:
    int data;
    Node* next;
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList() {
        head = NULL;
    }

    ~LinkedList() {
        Node* temp;
        while (head != NULL) {
            temp = head;
            head = head->next;
            delete temp;
        }
    }

    bool insert(int val) {
        Node* newNode = new Node;
        newNode->data = val;
        newNode->next = head;
        head = newNode;
        return true;
    }

    void display() {
        if (head == NULL) {
            cout << "Linked list is empty!" << endl;
            return;
        }

        Node* temp = head;
        int count = 0;

        cout << "The list contains following ";
        while (temp != NULL) {
            count++;
            temp = temp->next;
        }
        cout << count << " elements: ";

        temp = head;
        while (temp != NULL) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    bool search(int val) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->data == val)
                return true;
            temp = temp->next;
        }
        return false;
    }

    bool unsortedRemove(int val) {
        Node* temp = head;
        Node* prev = NULL;

        while (temp != NULL) {
            if (temp->data == val) {
                if (prev == NULL)
                    head = temp->next;
                else
                    prev->next = temp->next;

                delete temp;
                return true;
            }
            prev = temp;
            temp = temp->next;
        }
        return false;
    }

    void selectionSort() {
        if (!head || !head->next) return;

        Node* sorted = NULL;

        while (head != NULL) {
            Node* min = head;
            Node* minPrev = NULL;

            Node* curr = head;
            Node* prev = NULL;

            while (curr != NULL) {
                if (curr->data < min->data) {
                    min = curr;
                    minPrev = prev;
                }
                prev = curr;
                curr = curr->next;
            }

            if (minPrev != NULL)
                minPrev->next = min->next;
            else
                head = head->next;

            min->next = sorted;
            sorted = min;
        }

        Node* prev = NULL;
        Node* curr = sorted;
        Node* next;

        while (curr != NULL) {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        head = prev;
    }

    void reverse() {
        Node* prev = NULL;
        Node* curr = head;
        Node* next;

        while (curr != NULL) {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        head = prev;
    }

    void clear() {
        Node* temp;
        while (head != NULL) {
            temp = head;
            head = head->next;
            delete temp;
        }
        cout << "All the values have been removed from the linked list!" << endl;
    }
};

int main() {
    LinkedList list;
    int choice, val;

    do {
        cout << "\n1. Insert values\n";
        cout << "2. Remove a value\n";
        cout << "3. Search a value\n";
        cout << "4. Display the Linked List\n";
        cout << "5. Sort the Linked List (using Selection sort)\n";
        cout << "6. Reverse the Linked List\n";
        cout << "7. Empty the Linked List\n";
        cout << "8. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter the values to be inserted: ";
            while (cin >> val) {
                if (cin.peek() == '\n') {
                    list.insert(val);
                    break;
                }
                list.insert(val);
            }
            break;

        case 2:
            cout << "Enter the value to be removed: ";
            cin >> val;
            if (list.unsortedRemove(val))
                cout << val << " has been removed from the list" << endl;
            else
                cout << "ERROR: " << val << " is not found in the linked list" << endl;
            break;

        case 3:
            cout << "Enter the value to be searched: ";
            cin >> val;
            if (list.search(val))
                cout << "The number " << val << " is present in the linked list!" << endl;
            else
                cout << "The number " << val << " is NOT present in the linked list!" << endl;
            break;

        case 4:
            list.display();
            break;

        case 5:
            list.selectionSort();
            cout << "The list has been sorted!" << endl;
            list.display();
            break;

        case 6:
            list.reverse();
            cout << "The list has been reversed!" << endl;
            list.display();
            break;

        case 7:
            list.clear();
            break;

        case 8:
            cout << "Bye bye!!" << endl;
        }

    } while (choice != 8);

    return 0;
}