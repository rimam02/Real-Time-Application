#include <iostream>
#include <string>
using namespace std;

struct Node {
    string productName;
    int price;
    Node* next;

    Node(string name, int p) {
        productName = name;
        price = p;
        next = NULL;
    }
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList() {
        head = NULL;
    }

    // Insert Product
    void insert(string name, int price) {

        Node* newNode = new Node(name, price);

        if (head == NULL) {
            head = newNode;
            return;
        }

        Node* temp = head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    // Display Products
    void display() {

        Node* temp = head;

        while (temp != NULL) {

            cout << temp->productName
                 << " - Rs." << temp->price << endl;

            temp = temp->next;
        }
    }

    // Find Middle
    Node* getMiddle(Node* start) {

        if (start == NULL)
            return start;

        Node* slow = start;
        Node* fast = start->next;

        while (fast != NULL && fast->next != NULL) {
            slow = slow->next;
            fast = fast->next->next;
        }

        return slow;
    }

    // Merge Two Lists
    Node* merge(Node* left, Node* right) {

        if (left == NULL)
            return right;

        if (right == NULL)
            return left;

        Node* result = NULL;

        // Sorting according to Product Name
        if (left->productName <= right->productName) {

            result = left;
            result->next = merge(left->next, right);
        }

        else {

            result = right;
            result->next = merge(left, right->next);
        }

        return result;
    }

    // Merge Sort
    Node* mergeSort(Node* start) {

        if (start == NULL || start->next == NULL)
            return start;

        Node* middle = getMiddle(start);
        Node* nextToMiddle = middle->next;

        middle->next = NULL;

        Node* left = mergeSort(start);
        Node* right = mergeSort(nextToMiddle);

        return merge(left, right);
    }

    void sortList() {
        head = mergeSort(head);
    }

    // Length
    int getLength() {

        int count = 0;
        Node* temp = head;

        while (temp != NULL) {
            count++;
            temp = temp->next;
        }

        return count;
    }

    // Get Node at Index
    Node* getNodeAtIndex(int index) {

        Node* temp = head;

        for (int i = 0; i < index; i++) {
            temp = temp->next;
        }

        return temp;
    }

    // Binary Search using Product Name
    void binarySearch(string key) {

        int low = 0;
        int high = getLength() - 1;

        bool found = false;

        while (low <= high) {

            int mid = (low + high) / 2;

            Node* midNode = getNodeAtIndex(mid);

            if (midNode->productName == key) {

                cout << "\nProduct Found!" << endl;

                cout << "Product Name : "
                     << midNode->productName << endl;

                cout << "Price : Rs."
                     << midNode->price << endl;

                found = true;
                break;
            }

            else if (midNode->productName < key) {
                low = mid + 1;
            }

            else {
                high = mid - 1;
            }
        }

        if (!found) {
            cout << "\nProduct not found!" << endl;
        }
    }
};

int main() {

    LinkedList products;

    // Insert Products
    products.insert("Laptop", 49999);
    products.insert("Phone", 19999);
    products.insert("Headphones", 2999);
    products.insert("SmartWatch", 9999);
    products.insert("Keyboard", 1499);

    cout << "Original Product List:\n\n";
    products.display();

    // Merge Sort
    products.sortList();

    cout << "\n\nSorted Product List using Merge Sort:\n\n";
    products.display();

    // Binary Search
    string searchProduct;

    cout << "\n\nEnter product name to search: ";
    cin >> searchProduct;

    products.binarySearch(searchProduct);

    return 0;
}