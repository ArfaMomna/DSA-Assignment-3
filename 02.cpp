
#include <iostream>
using namespace std;

class DNode {
    friend class CDLLD;
private:
    int data;
    DNode* next;
    DNode* prev;
};

class CDLLD {
private:
    DNode head; // dummy node

    // swapAdjacent (PRIVATE STATIC)
    static bool swapAdjacent(DNode* n1, DNode* n2) {
        if (n1->next != n2) return false;

        DNode* prev = n1->prev;
        DNode* next = n2->next;

        prev->next = n2;
        n2->prev = prev;

        n2->next = n1;
        n1->prev = n2;

        n1->next = next;
        next->prev = n1;

        return true;
    }

public:
    CDLLD() {
        head.next = &head;
        head.prev = &head;
    }

    ~CDLLD() {
        while (head.next != &head) {
            DNode* temp = head.next;
            head.next = temp->next;
            temp->next->prev = &head;
            delete temp;
        }
    }

    bool insertAtStart(int val) {
        DNode* newNode = new DNode;
        newNode->data = val;

        newNode->next = head.next;
        newNode->prev = &head;

        head.next->prev = newNode;
        head.next = newNode;

        return true;
    }

    bool insertAtEnd(int val) {
        DNode* newNode = new DNode;
        newNode->data = val;

        newNode->next = &head;
        newNode->prev = head.prev;

        head.prev->next = newNode;
        head.prev = newNode;

        return true;
    }

    void display() {
        if (head.next == &head) {
            cout << "Linked list is empty!" << endl;
            return;
        }

        DNode* temp = head.next;
        cout << "The list contains following ";

        int count = countNodes();
        cout << count << " elements: ";

        while (temp != &head) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    int countNodes() {
        int count = 0;
        DNode* temp = head.next;
        while (temp != &head) {
            count++;
            temp = temp->next;
        }
        return count;
    }

    bool search(int val) {
        DNode* temp = head.next;
        while (temp != &head) {
            if (temp->data == val)
                return true;
            temp = temp->next;
        }
        return false;
    }

    bool unsortedRemove(int val) {
        DNode* temp = head.next;

        while (temp != &head) {
            if (temp->data == val) {
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;
                delete temp;
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    void bubbleSort() {
        if (head.next == &head || head.next->next == &head) return;

        bool swapped;

        do {
            swapped = false;
            DNode* curr = head.next;

            while (curr->next != &head) {
                if (curr->data > curr->next->data) {
                    swapAdjacent(curr, curr->next);
                    swapped = true;
                } else {
                    curr = curr->next;
                }
            }

        } while (swapped);

        cout << "The list has been sorted!" << endl;
        display();
    }
};

int main() {
    CDLLD list;
    int choice, val;

    do {
        cout << "\n1. Insert at start\n";
        cout << "2. Insert at end\n";
        cout << "3. Remove a value\n";
        cout << "4. Search a value\n";
        cout << "5. Display the Linked List\n";
        cout << "6. Count nodes\n";
        cout << "7. Sort the Linked List (using Bubble sort)\n";
        cout << "8. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter value: ";
            cin >> val;
            list.insertAtStart(val);
            break;

        case 2:
            cout << "Enter value: ";
            cin >> val;
            list.insertAtEnd(val);
            break;

        case 3:
            cout << "Enter the value to be removed: ";
            cin >> val;
            if (list.unsortedRemove(val))
                cout << val << " has been removed from the list" << endl;
            else
                cout << "ERROR: " << val << " is not found in the linked list" << endl;
            break;

        case 4:
            cout << "Enter the value to be searched: ";
            cin >> val;
            if (list.search(val))
                cout << "The number " << val << " is present in the linked list!" << endl;
            else
                cout << "The number " << val << " is NOT present in the linked list!" << endl;
            break;

        case 5:
            list.display();
            break;

        case 6:
            cout << "Total nodes: " << list.countNodes() << endl;
            break;

        case 7:
            list.bubbleSort();
            break;

        case 8:
            cout << "Bye bye!!" << endl;
        }

    } while (choice != 8);

    return 0;
}