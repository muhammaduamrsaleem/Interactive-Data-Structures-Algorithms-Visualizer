#include <iostream>
#include <fstream>
#include <cstring>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <list>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

namespace pointers_arrays
{

    void dynamic2DSinglePointer()
    {
        int m = 3, n = 4, c = 0;
        int *arr = new int[m * n];
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                *(arr + i * n + j) = ++c;
        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
                cout << *(arr + i * n + j) << " ";
            cout << endl;
        }
        delete[] arr;
    }

    void dynamic2DArrayOfPointers()
    {
        int m = 3, n = 4, c = 0;
        int **a = new int *[m];
        for (int i = 0; i < m; i++)
            a[i] = new int[n];
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                a[i][j] = ++c;
        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
                cout << a[i][j] << " ";
            cout << endl;
        }
        for (int i = 0; i < m; i++)
            delete[] a[i];
        delete[] a;
    }

    
    void run()
    {
        cout << "\n== Dynamic 2D Arrays ==\n1.Dynamic 2D (single ptr) 2.Dynamic 2D (array of ptr)\nChoice: ";
        int c;
        cin >> c;
        switch (c)
        {
        case 1:
            dynamic2DSinglePointer();
            break;
        case 2:
            dynamic2DArrayOfPointers();
            break;
        }
    }
} 
namespace singly_list
{

    struct Node
    {
        int data;
        Node *next;
        Node() : data(0), next(nullptr) {}
        Node(int x) : data(x), next(nullptr) {}
        Node(int x, Node *next) : data(x), next(next) {}
    };

    class LinkedList
    {
    public:
        Node *head;
        LinkedList() { head = nullptr; }

        void traversal()
        {
            Node *itr = head;
            while (itr != nullptr)
            {
                cout << itr->data << endl;
                itr = itr->next;
            }
        }
       
        void insertion(Node *prevNode, Node *newNode)
        {
            newNode->next = prevNode->next;
            prevNode->next = newNode;
        }
        
        void deletion(Node *prevNode, Node *targetNode)
        {
            prevNode->next = targetNode->next;
            targetNode->next = nullptr;
        }
        bool search(int key)
        { 
            Node *itr = head;
            while (itr != nullptr)
            {
                if (itr->data == key)
                    return true;
                itr = itr->next;
            }
            return false; 
        }
       
        int front() { return head->data; }
        int back()
        {
            Node *t = head;
            while (t->next)
                t = t->next;
            return t->data;
        }
        void push_front(int val)
        {
            Node *n = new Node(val);
            n->next = head;
            head = n;
        }
        void push_back(int val)
        {
            Node *n = new Node(val);
            if (!head)
            {
                head = n;
                return;
            }
            Node *t = head;
            while (t->next)
                t = t->next;
            t->next = n;
        }
        void pop_front()
        {
            if (!head)
                return;
            Node *t = head;
            head = head->next;
            delete t;
        }
        void pop_back()
        {
            if (!head)
                return;
            if (!head->next)
            {
                delete head;
                head = nullptr;
                return;
            }
            Node *t = head;
            while (t->next->next)
                t = t->next;
            delete t->next;
            t->next = nullptr;
        }
        bool empty() { return head == nullptr; }
        int size()
        {
            int c = 0;
            for (Node *t = head; t; t = t->next)
                c++;
            return c;
        }
      
        Node *findNode(int key)
        { // first node holding 'key' (or nullptr)
            Node *t = head;
            while (t != nullptr && t->data != key)
                t = t->next;
            return t;
        }
        bool removeValue(int value)
        {
            if (head == nullptr)
                return false;
            if (head->data == value)
            {
                pop_front();
                return true;
            }
            Node *prev = head;
            while (prev->next != nullptr && prev->next->data != value)
                prev = prev->next;
            if (prev->next == nullptr)
                return false;
            Node *target = prev->next;
            deletion(prev, target);
            delete target;
            return true;
        }
        void clear()
        {
            while (head)
                pop_front();
        }
    };

    void run()
    {
        LinkedList l;
        int choice, value, after;
        do
        {
            cout << "\n1.INSERT AT FRONT 2.INSERT AT END 3.INSERT AFTER A VALUE 4.DELETE A VALUE\n"
                 << "5.POP FRONT 6.POP BACK 7.SEARCH 8.DISPLAY 0.EXIT\nChoice: ";
            cin >> choice;
            switch (choice)
            {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                l.push_front(value);
                break;
            case 2:
                cout << "Enter value: ";
                cin >> value;
                l.push_back(value);
                break;
            case 3:
            {
                cout << "Insert after which value? ";
                cin >> after;
                Node *prev = l.head;
                while (prev != NULL && prev->data != after)
                    prev = prev->next;
                if (prev == NULL)
                    cout << "Value " << after << " not found\n";
                else
                {
                    cout << "Enter new value: ";
                    cin >> value;
                    Node *nn = new Node(value);
                    l.insertion(prev, nn);
                }
                break;
            }
            case 4:
            {
                cout << "Enter value to delete: ";
                cin >> value;
                if (l.head == NULL)
                    cout << "List is empty\n";
                else if (l.head->data == value)
                    l.pop_front();
                else
                {
                    Node *prev = l.head;
                    while (prev->next != NULL && prev->next->data != value)
                        prev = prev->next;
                    if (prev->next == NULL)
                        cout << "Value " << value << " not found\n";
                    else
                    {
                        Node *target = prev->next;
                        l.deletion(prev, target);
                        delete target;
                    }
                }
                break;
            }
            case 5:
                l.pop_front();
                break;
            case 6:
                l.pop_back();
                break;
            case 7:
                cout << "Enter value to search: ";
                cin >> value;
                cout << (l.search(value) ? "found" : "not found") << endl;
                break;
            case 8:
                if (l.empty())
                    cout << "List is empty\n";
                else
                {
                    cout << "List: ";
                    for (Node *t = l.head; t; t = t->next)
                        cout << t->data << " ";
                    cout << "\nfront=" << l.front() << " back=" << l.back() << " size=" << l.size() << endl;
                }
                break;
            }
        } while (choice != 0);
    }
}


namespace doubly_list
{

    struct Node
    {
        int data;
        struct Node *next;
        struct Node *prev;
    };

    void insertFront(struct Node **head, int data)
    {
        struct Node *newNode = new Node;
        newNode->data = data;
        newNode->next = (*head);
        newNode->prev = NULL;
        if ((*head) != NULL)
            (*head)->prev = newNode;
        (*head) = newNode;
    }
    void insertAfter(struct Node *prev_node, int data)
    {
        if (prev_node == NULL)
        {
            cout << "previous node cannot be null";
            return;
        }
        struct Node *newNode = new Node;
        newNode->data = data;
        newNode->next = prev_node->next;
        prev_node->next = newNode;
        newNode->prev = prev_node;
        if (newNode->next != NULL)
            newNode->next->prev = newNode;
    }
    void insertEnd(struct Node **head, int data)
    {
        struct Node *newNode = new Node;
        newNode->data = data;
        newNode->next = NULL;
        struct Node *temp = *head;
        if (*head == NULL)
        {
            newNode->prev = NULL;
            *head = newNode;
            return;
        }
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
        newNode->prev = temp;
    }
    void deleteNode(struct Node **head, struct Node *del_node)
    {
        if (*head == NULL || del_node == NULL)
            return;
        if (*head == del_node)
            *head = del_node->next;
        if (del_node->next != NULL)
            del_node->next->prev = del_node->prev;
        if (del_node->prev != NULL)
            del_node->prev->next = del_node->next;
        delete del_node; 
    }
    void displayList(struct Node *node)
    {
        while (node != NULL)
        {
            cout << node->data << "->";
            node = node->next;
        }
        cout << "NULL\n";
    }
    struct Node *findNode(struct Node *head, int key)
    { 
        struct Node *t = head;
        while (t != NULL && t->data != key)
            t = t->next;
        return t;
    }

    void run()
    {
        struct Node *head = NULL;
        int choice, value, after;
        do
        {
            cout << "\n1.INSERT AT FRONT 2.INSERT AT END 3.INSERT AFTER A VALUE 4.DELETE A VALUE 5.SEARCH 6.DISPLAY 0.EXIT\nChoice: ";
            cin >> choice;
            switch (choice)
            {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                insertFront(&head, value);
                break;
            case 2:
                cout << "Enter value: ";
                cin >> value;
                insertEnd(&head, value);
                break;
            case 3:
            {
                cout << "Insert after which value? ";
                cin >> after;
                struct Node *t = head;
                while (t != NULL && t->data != after)
                    t = t->next;
                if (t == NULL)
                    cout << "Value " << after << " not found\n";
                else
                {
                    cout << "Enter new value: ";
                    cin >> value;
                    insertAfter(t, value);
                }
                break;
            }
            case 4:
            {
                cout << "Enter value to delete: ";
                cin >> value;
                struct Node *t = head;
                while (t != NULL && t->data != value)
                    t = t->next;
                if (t == NULL)
                    cout << "Value " << value << " not found\n";
                else
                    deleteNode(&head, t);
                break;
            }
            case 5:
            {
                cout << "Enter value to search: ";
                cin >> value;
                struct Node *t = head;
                while (t != NULL && t->data != value)
                    t = t->next;
                cout << (t != NULL ? "found" : "not found") << endl;
                break;
            }
            case 6:
                displayList(head);
                break;
            }
        } while (choice != 0);
    }
} // namespace doubly_list

namespace stack_ds
{

    namespace arr
    {
       
        int capacity;
        int *A;
        int top = -1;

        bool isempty()
        {
            if (top == -1)
                return true;
            else
                return false;
        }
        void push(int value)
        {
            if (top == capacity - 1)
                cout << "Stack Overflow! Stack is full\n";
            else
            {
                top++;
                A[top] = value;
            }
        }
        void pop()
        {
            if (isempty())
                cout << "Stack is empty!\n";
            else
                top--;
        }
        void show_top()
        {
            if (isempty())
                cout << "Stack is empty!\n";
            else
                cout << "Element at top is: " << A[top] << "\n";
        }
        void displayStack()
        {
            if (isempty())
            {
                cout << "Stack is empty!\n";
            }
            else
            {
                for (int i = 0; i <= top; i++)
                    cout << A[i] << " ";
                cout << "\n";
            }
        }
        void clear() { top = -1; }
        void menu()
        {
            int choice, flag = 1, value;
            cout << "Enter size of stack: ";
            cin >> capacity;
            A = new int[capacity];
            top = -1;
            while (flag == 1)
            {
                cout << "\n1.PUSH 2.PUSH MANY 3.POP 4.SHOW_TOP 5.DISPLAY_STACK 6.EXIT\n";
                cin >> choice;
                switch (choice)
                {
                case 1:
                    cout << "Enter Value:\n";
                    cin >> value;
                    push(value);
                    break;
                case 2:
                    cout << "Enter values (-1 to stop):\n";
                    cin >> value;
                    while (value != -1)
                    {
                        push(value);
                        cin >> value;
                    }
                    break;
                case 3:
                    pop();
                    break;
                case 4:
                    show_top();
                    break;
                case 5:
                    displayStack();
                    break;
                case 6:
                    flag = 0;
                    break;
                }
            }
        }
    } 

    namespace ll
    {
        struct Node
        {
            int data;
            struct Node *next;
        };
        struct Node *top = NULL;
        int size, count = 0;

        void push(int val)
        {
            if (count == size)
                cout << "Stack Overflow! Stack is full" << endl;
            else
            {
                struct Node *newnode = new Node;
                newnode->data = val;
                newnode->next = top;
                top = newnode;
                count++;
            }
        }
        void pop()
        {
            if (top == NULL)
                cout << "Stack Underflow" << endl;
            else
            {
                cout << "The popped element is " << top->data << endl;
                struct Node *t = top;
                top = top->next;
                delete t;
                count--;
            }
        }
        void display()
        {
            struct Node *ptr;
            if (top == NULL)
                cout << "stack is empty";
            else
            {
                ptr = top;
                cout << "Stack elements are:";
                while (ptr != NULL)
                {
                    cout << ptr->data << " ";
                    ptr = ptr->next;
                }
            }
            cout << endl;
        }
        void show_top()
        {
            if (top == NULL)
                cout << "Stack is empty!" << endl;
            else
                cout << "Element at top is: " << top->data << endl;
        }
        void clear()
        {
            while (top != NULL)
            {
                struct Node *t = top;
                top = top->next;
                delete t;
            }
            count = 0;
        }
        void menu()
        {
            int ch, val;
            cout << "Enter size of stack: "; 
            cin >> size;
            count = 0;
            top = NULL;
            cout << "1) Push in stack" << endl;
            cout << "2) Pop from stack" << endl;
            cout << "3) Display stack" << endl;
            cout << "4) Exit" << endl;
            do
            {
                cout << "Enter choice:" << endl;
                cin >> ch;
                switch (ch)
                {
                case 1:
                {
                    cout << "Enter value to be pushed:" << endl;
                    cin >> val;
                    push(val);
                    break;
                }
                case 2:
                {
                    pop();
                    break;
                }
                case 3:
                {
                    display();
                    break;
                }
                case 4:
                {
                    cout << "Exit" << endl;
                    break;
                }
                default:
                {
                    cout << "Invalid Choice" << endl;
                }
                }
            } while (ch != 4);
        }
    } 

    void run()
    {
        cout << "\n== Stack ==\n1.Array stack 2.Linked-list stack\nChoice: ";
        int c;
        cin >> c;
        if (c == 1)
            arr::menu();
        else
            ll::menu();
    }
}
namespace queue_ds
{

    class Queue
    {
    private:
        int *myqueue; 
        int capacity, front, rear;

    public:
        Queue()
        {
            cout << "Enter size of queue: "; 
            cin >> capacity;
            myqueue = new int[capacity];
            front = -1;
            rear = -1;
        }
        Queue(int cap)
        { 
            capacity = cap;
            myqueue = new int[capacity];
            front = -1;
            rear = -1;
        }
        void clear()
        {
            front = -1;
            rear = -1;
        }
        bool isFull()
        {
            if (rear == capacity - 1)
                return true;
            return false;
        }
        bool isEmpty()
        {
            if (front == -1)
                return true;
            else
                return false;
        }
        void enQueue(int value)
        {
            if (isFull())
                cout << "Queue Overflow! Queue is full" << endl;
            else
            {
                if (front == -1)
                    front = 0;
                rear++;
                myqueue[rear] = value;
                cout << value << " ";
            }
        }
        int deQueue()
        {
            int value;
            if (isEmpty())
            {
                cout << "Queue is empty!!" << endl;
                return (-1);
            }
            else
            {
                value = myqueue[front];
                if (front >= rear)
                { // only one element in queue
                    front = -1;
                    rear = -1;
                }
                else
                {
                    front++;
                }
                cout << endl
                     << "Deleted => " << value << " from myqueue";
                return (value);
            }
        }
        void displayQueue()
        {
            int i;
            if (isEmpty())
            {
                cout << endl
                     << "Queue is Empty!!" << endl;
            }
            else
            {
                cout << endl
                     << "Front = " << front;
                cout << endl
                     << "Queue elements : ";
                for (i = front; i <= rear; i++)
                    cout << myqueue[i] << "\t";
                cout << endl
                     << "Rear = " << rear << endl;
            }
        }
        void menu()
        {
            int choice, value;
            do
            {
                cout << "\n1.ENQUEUE 2.ENQUEUE MANY 3.DEQUEUE 4.DISPLAY 5.EXIT\n";
                cin >> choice;
                switch (choice)
                {
                case 1:
                    cout << "Enter Value:\n";
                    cin >> value;
                    enQueue(value);
                    break;
                case 2:
                    cout << "Enter values (-1 to stop):\n";
                    cin >> value;
                    while (value != -1)
                    {
                        enQueue(value);
                        cin >> value;
                    }
                    break;
                case 3:
                    deQueue();
                    break;
                case 4:
                    displayQueue();
                    break;
                }
            } while (choice != 5);
        }
    };

    namespace ll
    {
        struct node
        {
            int data;
            struct node *next;
        };
        struct node *front = NULL;
        struct node *rear = NULL;
        struct node *temp;
        int size, count = 0;

        void Insert(int val)
        {
            if (count == size)
            {
                cout << "Queue Overflow! Queue is full" << endl;
                return;
            }
            if (rear == NULL)
            {
                rear = new node;
                rear->next = NULL;
                rear->data = val;
                front = rear;
            }
            else
            {
                temp = new node;
                rear->next = temp;
                temp->data = val;
                temp->next = NULL;
                rear = temp;
            }
            count++;
        }
        void Delete()
        {
            temp = front;
            if (front == NULL)
            {
                cout << "Queue is empty!!" << endl;
            }
            else if (temp->next != NULL)
            {
                temp = temp->next;
                cout << "Element deleted from queue is : " << front->data << endl;
                delete front;
                front = temp;
                count--;
            }
            else
            {
                cout << "Element deleted from queue is : " << front->data << endl;
                delete front;
                front = NULL;
                rear = NULL;
                count--;
            }
        }
        void Display()
        {
            temp = front;
            if ((front == NULL) && (rear == NULL))
            {
                cout << "Queue is empty" << endl;
                return;
            }
            while (temp != NULL)
            {
                cout << temp->data << " ";
                temp = temp->next;
            }
            cout << endl;
        }
        void menu()
        { 
            int choice, value;
            cout << "Enter size of queue: ";
            cin >> size;
            front = NULL;
            rear = NULL;
            count = 0;
            do
            {
                cout << "\n1.INSERT 2.INSERT MANY 3.DELETE 4.DISPLAY 5.EXIT\n";
                cin >> choice;
                switch (choice)
                {
                case 1:
                    cout << "Enter Value:\n";
                    cin >> value;
                    Insert(value);
                    break;
                case 2:
                    cout << "Enter values (-1 to stop):\n";
                    cin >> value;
                    while (value != -1)
                    {
                        Insert(value);
                        cin >> value;
                    }
                    break;
                case 3:
                    Delete();
                    break;
                case 4:
                    Display();
                    break;
                }
            } while (choice != 5);
        }
    }

    void run()
    {
        cout << "\n== Queue ==\n1.Array queue 2.Linked-list queue\nChoice: ";
        int c;
        cin >> c;
        if (c == 1)
        {
            Queue myq;
            myq.menu();
        }
        else
        {
            ll::menu();
        }
    }
} 

typedef void (*SortTraceFn)(const int *array, int i, int j);
SortTraceFn sortTrace = nullptr;
#define SORT_TRACE(a, i, j)         \
    do                              \
    {                               \
        if (sortTrace)              \
            sortTrace((a), (i), (j)); \
    } while (0)

namespace sorting_basic
{

    void printArray(int array[], int size)
    {
        for (int i = 0; i < size; ++i)
            cout << " " << array[i];
        cout << "\n";
    }
    void bubbleSort(int array[], int size)
    {
        for (int step = 0; step < size - 1; ++step)
        { 
            for (int i = 0; i < size - step - 1; ++i)
            {
                SORT_TRACE(array, i, i + 1);
                if (array[i] > array[i + 1])
                { // change > to < for descending
                    int temp = array[i];
                    array[i] = array[i + 1];
                    array[i + 1] = temp;
                    SORT_TRACE(array, i, i + 1);
                }
            }
        }
    }
    void insertionSort(int array[], int size)
    {
        for (int step = 1; step < size; step++)
        {
            int key = array[step];
            int j = step - 1;
            SORT_TRACE(array, step, j);
            while (j >= 0 && key < array[j])
            { 
                array[j + 1] = array[j];
                --j;
                SORT_TRACE(array, j + 1, j);
            }
            array[j + 1] = key;
            SORT_TRACE(array, j + 1, -1);
        }
    }
    void swapInts(int *a, int *b)
    {
        int temp = *a;
        *a = *b;
        *b = temp;
    }
    void selectionSort(int array[], int size)
    {
        for (int step = 0; step < size - 1; step++)
        {
            int min_idx = step;
            for (int i = step + 1; i < size; i++)
            {
                SORT_TRACE(array, i, min_idx);
                if (array[i] < array[min_idx])
                    min_idx = i;
            }
            swapInts(&array[min_idx], &array[step]);
            SORT_TRACE(array, step, min_idx);
        }
    }

    void run()
    {
        int n, choice;
        cout << "Enter size of array: "; 
        cin >> n;
        int *arr = new int[n];
        cout << "Enter " << n << " values:\n"; 
        for (int i = 0; i < n; i++)
            cin >> arr[i];
        cout << "Array before sorting:";
        printArray(arr, n);
        cout << "1.Bubble sort 2.Insertion sort 3.Selection sort\nChoice: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            bubbleSort(arr, n);
            cout << "Bubble sort    (ascending):";
            printArray(arr, n);
            break;
        case 2:
            insertionSort(arr, n);
            cout << "Insertion sort (ascending):";
            printArray(arr, n);
            break;
        case 3:
            selectionSort(arr, n);
            cout << "Selection sort (ascending):";
            printArray(arr, n);
            break;
        default:
            cout << "Invalid choice\n";
        }
        delete[] arr;
    }
} 

namespace sorting_advanced
{

    void merge(int array[], int left, int mid, int right)
    {
        int *temp = new int[right - left + 1];
        int i = left;   
        int j = mid + 1; 
        int k = 0;     
        while (i <= mid && j <= right)
        {
            if (array[i] <= array[j])
            {
                temp[k] = array[i];
                i++;
            }
            else
            {
                temp[k] = array[j];
                j++;
            }
            k++;
        }
        while (i <= mid) // left half still has elements
        {
            temp[k] = array[i];
            i++;
            k++;
        }
        while (j <= right) 
        {
            temp[k] = array[j];
            j++;
            k++;
        }
        for (k = 0; k < right - left + 1; k++) 
        {
            array[left + k] = temp[k];
            SORT_TRACE(array, left + k, -1);
        }
        delete[] temp;
    }
    void mergeSort(int array[], int begin, int end)
    {
        if (begin >= end)
            return;
        int mid = (begin + end) / 2;
        mergeSort(array, begin, mid);
        mergeSort(array, mid + 1, end);
        merge(array, begin, mid, end);
    }
    void printArray(int A[], int size)
    {
        for (int i = 0; i < size; i++)
            cout << A[i] << " ";
        cout << endl;
    }

    int partition(int arr[], int low, int high)
    {
        int pivot = arr[high]; 
        int i = (low - 1);
        for (int j = low; j <= high - 1; j++)
        {
            SORT_TRACE(arr, j, high);
            if (arr[j] < pivot)
            {
                i++;
                swap(arr[i], arr[j]);
                SORT_TRACE(arr, i, j);
            }
        }
        swap(arr[i + 1], arr[high]);
        SORT_TRACE(arr, i + 1, high);
        return (i + 1);
    }
    void quickSort(int arr[], int low, int high)
    {
        if (low < high)
        {
            int pi = partition(arr, low, high);
            quickSort(arr, low, pi - 1);
            quickSort(arr, pi + 1, high);
        }
    }

    void run()
    {
        int n, choice;
        cout << "Enter size of array: "; 
        cin >> n;
        int *arr = new int[n];
        cout << "Enter " << n << " values:\n"; 
        for (int i = 0; i < n; i++)
            cin >> arr[i];
        cout << "Given array is \n";
        printArray(arr, n);
        cout << "1.Merge sort 2.Quick sort\nChoice: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            mergeSort(arr, 0, n - 1);
            cout << "Sorted array (merge sort) is \n";
            printArray(arr, n);
            break;
        case 2:
            quickSort(arr, 0, n - 1);
            cout << "Sorted array (quick sort): ";
            printArray(arr, n);
            break;
        default:
            cout << "Invalid choice\n";
        }
        delete[] arr;
    }
}

namespace bst
{

    struct node
    {
        int key;
        struct node *left, *right;
    };
    struct node *newNode(int item)
    {
        struct node *temp = (struct node *)malloc(sizeof(struct node));
        temp->key = item;
        temp->left = temp->right = NULL;
        return temp;
    }
    void inorder(struct node *root)
    {
        if (root != NULL)
        {
            inorder(root->left);
            cout << root->key << " -> ";
            inorder(root->right);
        }
    }
    void preorder(struct node *root)
    { 
        if (root != NULL)
        {
            cout << root->key << " -> ";
            preorder(root->left);
            preorder(root->right);
        }
    }
    void postorder(struct node *root)
    { 
        if (root != NULL)
        {
            postorder(root->left);
            postorder(root->right);
            cout << root->key << " -> ";
        }
    }
    struct node *insert(struct node *node, int key)
    {
        if (node == NULL)
            return newNode(key);
        if (key < node->key)
            node->left = insert(node->left, key);
        else
            node->right = insert(node->right, key);
        return node;
    }
    struct node *search(struct node *root, int number)
    {
        if (root == NULL)
            return NULL;
        if (number == root->key)
            return root;
        if (number < root->key)
            return search(root->left, number);
        return search(root->right, number);
    }
    struct node *minValueNode(struct node *node)
    {
        struct node *current = node;
        while (current && current->left != NULL)
            current = current->left;
        return current;
    }
    struct node *deleteNode(struct node *root, int key)
    {
        if (root == NULL)
            return root;
        if (key < root->key)
            root->left = deleteNode(root->left, key);
        else if (key > root->key)
            root->right = deleteNode(root->right, key);
        else
        {
            if (root->left == NULL)
            {
                struct node *temp = root->right;
                free(root);
                return temp;
            }
            else if (root->right == NULL)
            {
                struct node *temp = root->left;
                free(root);
                return temp;
            }
            struct node *temp = minValueNode(root->right);
            root->key = temp->key;
            root->right = deleteNode(root->right, temp->key);
        }
        return root;
    }

    void run()
    {
        struct node *root = NULL;
        int choice, value;
        do
        {
            cout << "\n1.INSERT 2.INSERT MANY 3.DELETE 4.SEARCH 5.INORDER 6.PREORDER 7.POSTORDER\n"
                 << "8.LOAD MANUAL EXAMPLE 0.EXIT\nChoice: ";
            cin >> choice;
            switch (choice)
            {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                root = insert(root, value);
                break;
            case 2:
                cout << "Enter values (-1 to stop): ";
                cin >> value;
                while (value != -1)
                {
                    root = insert(root, value);
                    cin >> value;
                }
                break;
            case 3:
                cout << "Enter value to delete: ";
                cin >> value;
                root = deleteNode(root, value);
                break;
            case 4:
                cout << "Enter value to search: ";
                cin >> value;
                cout << (search(root, value) ? "found" : "not found") << endl;
                break;
            case 5:
                cout << "Inorder traversal: ";
                inorder(root);
                cout << endl;
                break;
            case 6:
                cout << "Preorder traversal: ";
                preorder(root);
                cout << endl;
                break;
            case 7:
                cout << "Postorder traversal: ";
                postorder(root);
                cout << endl;
                break;
            case 8:
            {
                int ex[] = {8, 3, 1, 6, 7, 10, 14, 4}; // tree of the manual
                for (int i = 0; i < 8; i++)
                    root = insert(root, ex[i]);
                cout << "Manual example inserted.\n";
                break;
            }
            }
        } while (choice != 0);
    }
} 
namespace avl
{

    class Node
    {
    public:
        int key;
        Node *left;
        Node *right;
        int height;
    };
    int max(int a, int b);
    int height(Node *N)
    {
        if (N == NULL)
            return 0;
        return N->height;
    }
    int max(int a, int b) { return (a > b) ? a : b; }
    Node *newNode(int key)
    {
        Node *node = new Node();
        node->key = key;
        node->left = NULL;
        node->right = NULL;
        node->height = 1;
        return (node);
    }
    Node *rightRotate(Node *y)
    {
        Node *x = y->left;
        Node *T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        return x;
    }
    Node *leftRotate(Node *x)
    {
        Node *y = x->right;
        Node *T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;
        return y;
    }
    int getBalanceFactor(Node *N)
    {
        if (N == NULL)
            return 0;
        return height(N->left) - height(N->right);
    }
    Node *insertNode(Node *node, int key)
    {
        if (node == NULL)
            return (newNode(key));
        if (key < node->key)
            node->left = insertNode(node->left, key);
        else if (key > node->key)
            node->right = insertNode(node->right, key);
        else
            return node;
        node->height = 1 + max(height(node->left), height(node->right));
        int balanceFactor = getBalanceFactor(node);
        if (balanceFactor > 1)
        {
            if (key < node->left->key)
            {
                return rightRotate(node);
            }
            else if (key > node->left->key)
            {
                node->left = leftRotate(node->left);
                return rightRotate(node);
            }
        }
        if (balanceFactor < -1)
        {
            if (key > node->right->key)
            {
                return leftRotate(node);
            }
            else if (key < node->right->key)
            {
                node->right = rightRotate(node->right);
                return leftRotate(node);
            }
        }
        return node;
    }
    Node *nodeWithMimumValue(Node *node)
    {
        Node *current = node;
        while (current->left != NULL)
            current = current->left;
        return current;
    }
    Node *deleteNode(Node *root, int key)
    {
        if (root == NULL)
            return root;
        if (key < root->key)
            root->left = deleteNode(root->left, key);
        else if (key > root->key)
            root->right = deleteNode(root->right, key);
        else
        {
            if ((root->left == NULL) || (root->right == NULL))
            {
                Node *temp = root->left ? root->left : root->right;
                if (temp == NULL)
                {
                    temp = root;
                    root = NULL;
                }
                else
                    *root = *temp;
                delete temp;
            }
            else
            {
                Node *temp = nodeWithMimumValue(root->right);
                root->key = temp->key;
                root->right = deleteNode(root->right, temp->key);
            }
        }
        if (root == NULL)
            return root;
        root->height = 1 + max(height(root->left), height(root->right));
        int balanceFactor = getBalanceFactor(root);
        if (balanceFactor > 1)
        {
            if (getBalanceFactor(root->left) >= 0)
            {
                return rightRotate(root);
            }
            else
            {
                root->left = leftRotate(root->left);
                return rightRotate(root);
            }
        }
        if (balanceFactor < -1)
        {
            if (getBalanceFactor(root->right) <= 0)
            {
                return leftRotate(root);
            }
            else
            {
                root->right = rightRotate(root->right);
                return leftRotate(root);
            }
        }
        return root;
    }
    void printTree(Node *root, string indent, bool last)
    {
        if (root != nullptr)
        {
            cout << indent;
            if (last)
            {
                cout << "R----";
                indent += "   ";
            }
            else
            {
                cout << "L----";
                indent += "|  ";
            }
            cout << root->key << endl;
            printTree(root->left, indent, false);
            printTree(root->right, indent, true);
        }
    }

    void updateHeights(Node *n)
    {
        if (n == NULL)
            return;
        updateHeights(n->left);
        updateHeights(n->right);
        n->height = 1 + max(height(n->left), height(n->right));
    }

    Node *search(Node *root, int key)
    { 
        Node *cur = root;
        while (cur != NULL && cur->key != key)
        {
            if (key < cur->key)
                cur = cur->left;
            else
                cur = cur->right;
        }
        return cur;
    }

    Node *rotateAbout(Node *root, int key, bool left, int &status)
    {
        Node *parent = NULL;
        Node *cur = root;
        while (cur != NULL && cur->key != key)
        {
            parent = cur;
            if (key < cur->key)
                cur = cur->left;
            else
                cur = cur->right;
        }
        if (cur == NULL)
        {
            status = 1;
            return root;
        }
        if ((left && cur->right == NULL) || (!left && cur->left == NULL))
        {
            status = 2;
            return root;
        }
        Node *newSub = left ? leftRotate(cur) : rightRotate(cur);
        if (parent == NULL)
            root = newSub;
        else if (parent->left == cur)
            parent->left = newSub;
        else
            parent->right = newSub;
        updateHeights(root);
        status = 0;
        return root;
    }

    void run()
    {
        Node *root = NULL;
        int choice, value;
        do
        {
            cout << "\n1.INSERT 2.INSERT MANY 3.DELETE 4.SEARCH 5.ROTATE LEFT 6.ROTATE RIGHT\n"
                 << "7.BALANCE FACTOR 8.PRINT TREE 0.EXIT\nChoice: ";
            cin >> choice;
            switch (choice)
            {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                root = insertNode(root, value);
                printTree(root, "", true);
                break;
            case 2:
                cout << "Enter values (-1 to stop): ";
                cin >> value;
                while (value != -1)
                {
                    root = insertNode(root, value);
                    cin >> value;
                }
                printTree(root, "", true);
                break;
            case 3:
                cout << "Enter value to delete: ";
                cin >> value;
                root = deleteNode(root, value);
                cout << "After deleting " << value << endl;
                printTree(root, "", true);
                break;
            case 4:
            {
                cout << "Enter value to search: ";
                cin >> value;
                cout << (search(root, value) != NULL ? "found" : "not found") << endl;
                break;
            }
            case 5:
            case 6:
            {
                
                cout << "Enter the node to rotate about: ";
                cin >> value;
                int status;
                root = rotateAbout(root, value, choice == 5, status);
                if (status == 1)
                    cout << "Node " << value << " not found\n";
                else if (status == 2)
                    cout << (choice == 5 ? "Cannot rotate left: node has no right child\n"
                                         : "Cannot rotate right: node has no left child\n");
                else
                {
                    cout << (choice == 5 ? "After left rotation about " : "After right rotation about ") << value << endl;
                    printTree(root, "", true);
                }
                break;
            }
            case 7:
            {
                cout << "Enter node: ";
                cin >> value;
                Node *cur = root;
                while (cur != NULL && cur->key != value)
                {
                    if (value < cur->key)
                        cur = cur->left;
                    else
                        cur = cur->right;
                }
                if (cur == NULL)
                    cout << "Node " << value << " not found\n";
                else
                    cout << "Height = " << cur->height << "  Balance factor = " << getBalanceFactor(cur) << endl;
                break;
            }
            case 8:
                if (root == NULL)
                    cout << "Tree is empty\n";
                else
                    printTree(root, "", true);
                break;
            }
        } while (choice != 0);
    }
} 
namespace graph_algo
{
    class graph
    {
    public:
        list<int> *adjlist;
        int n;
        graph(int v)
        {
            adjlist = new list<int>[v];
            n = v;
        }
        void addedge(int u, int v, bool bi)
        {
            adjlist[u].push_back(v);
            if (bi)
                adjlist[v].push_back(u);
        }
        void print()
        {
            for (int i = 0; i < n; i++)
            {
                cout << i << "-->";
                for (auto it : adjlist[i])
                    cout << it << " ";
                cout << endl;
            }
        }
    };

    class GraphBFS
    {
        int V;
        list<int> *adj;

    public:
        GraphBFS(int V)
        {
            this->V = V;
            adj = new list<int>[V];
        }
        void addEdge(int v, int w) { adj[v].push_back(w); }
        void BFS(int s)
        {
            bool *visited = new bool[V];
            for (int i = 0; i < V; i++)
                visited[i] = false;
            list<int> queue;
            visited[s] = true;
            queue.push_back(s);
            list<int>::iterator i;
            while (!queue.empty())
            {
                s = queue.front();
                cout << s << " ";
                queue.pop_front();
                for (i = adj[s].begin(); i != adj[s].end(); ++i)
                {
                    if (!visited[*i])
                    {
                        visited[*i] = true;
                        queue.push_back(*i);
                    }
                }
            }
            delete[] visited;
        }
    };

    // ---- DFS (adjacency list) ----
    class GraphDFS
    {
        int v;
        vector<int> *adj;

    public:
        GraphDFS(int v)
        {
            this->v = v;
            adj = new vector<int>[v];
        }
        void add_edge(int u, int w)
        {
            adj[u].push_back(w);
            adj[w].push_back(u); 
        }
        void dfs()
        {
            vector<bool> visited(v, false);
            for (int i = 0; i < v; i++)
                if (!visited[i])
                    dfs_util(i, visited);
        }
        void dfs_util(int s, vector<bool> &visited)
        {
            visited[s] = true;
            cout << s << " ";
            for (vector<int>::iterator itr = adj[s].begin(); itr != adj[s].end(); itr++)
                if (!visited[*itr])
                    dfs_util(*itr, visited);
        }
    };
    struct GraphM
    {
        int v;
        bool **adj;
        GraphM(int vcount)
        {
            this->v = vcount;
            this->adj = new bool *[vcount];
            for (int i = 0; i < vcount; i++)
                this->adj[i] = new bool[vcount];
            for (int i = 0; i < vcount; i++)
                for (int j = 0; j < vcount; j++)
                    adj[i][j] = false;
        }
        void addEdge(int u, int w)
        {
            this->adj[u][w] = true;
            this->adj[w][u] = true;
        }
        void deleteEdge(int u, int w)
        {
            this->adj[u][w] = false;
            this->adj[w][u] = false;
        }
        void DFSUtil(int s, vector<int> &dfs, vector<bool> &visited)
        {
            visited[s] = true;
            dfs.push_back(s);
            for (int i = 0; i < this->v; i++)
                if (this->adj[s][i] == true && visited[i] == false)
                    DFSUtil(i, dfs, visited);
        }
        vector<int> DFS(int s)
        {
            vector<bool> visited(this->v);
            vector<int> dfs;
            DFSUtil(s, dfs, visited);
            return dfs;
        }
    };

    void run()
    {
        int V, E, u, w, s, choice;
        cout << "Enter number of vertices (numbered 0 to V-1): ";
        cin >> V;
        graph g(V);
        GraphBFS gb(V);
        GraphDFS gd(V);
        GraphM gm(V);
        cout << "Enter number of edges: ";
        cin >> E;
        for (int i = 0; i < E; i++)
        {
            cout << "Edge " << i + 1 << " (u v): ";
            cin >> u >> w;
            if (u < 0 || u >= V || w < 0 || w >= V)
            {
                cout << "Invalid vertex, enter this edge again\n";
                i--;
            }
            else
            {
                g.addedge(u, w, true);
                gb.addEdge(u, w);
                gb.addEdge(w, u);
                gd.add_edge(u, w);
                gm.addEdge(u, w);
            }
        }
        do
        {
            cout << "\n1.ADD EDGE 2.ADJACENCY LIST 3.BFS 4.DFS (list) 5.DFS (matrix) 0.EXIT\nChoice: ";
            cin >> choice;
            switch (choice)
            {
            case 1:
                cout << "Enter edge (u v): ";
                cin >> u >> w;
                if (u < 0 || u >= V || w < 0 || w >= V)
                    cout << "Invalid vertex\n";
                else
                {
                    g.addedge(u, w, true);
                    gb.addEdge(u, w);
                    gb.addEdge(w, u);
                    gd.add_edge(u, w);
                    gm.addEdge(u, w);
                }
                break;
            case 2:
                g.print();
                break;
            case 3:
                cout << "Enter start vertex: ";
                cin >> s;
                if (s < 0 || s >= V)
                    cout << "Invalid vertex\n";
                else
                {
                    cout << "BFS: ";
                    gb.BFS(s);
                    cout << endl;
                }
                break;
            case 4:
                cout << "Enter start vertex: ";
                cin >> s;
                if (s < 0 || s >= V)
                    cout << "Invalid vertex\n";
                else
                {
                    vector<bool> visited(V, false);
                    cout << "DFS: ";
                    gd.dfs_util(s, visited);
                    cout << endl;
                }
                break;
            case 5:
                cout << "Enter start vertex: ";
                cin >> s;
                if (s < 0 || s >= V)
                    cout << "Invalid vertex\n";
                else
                {
                    vector<int> r = gm.DFS(s);
                    cout << "DFS using adjacency matrix: ";
                    for (size_t i = 0; i < r.size(); i++)
                        cout << r[i] << " ";
                    cout << endl;
                }
                break;
            }
        } while (choice != 0);
    }
}
namespace hashing
{

    class HashMapTable
    {
        int table_size;
        list<int> *table;

    public:
        HashMapTable(int ts)
        {
            this->table_size = ts;
            table = new list<int>[table_size];
        }
        int hashFunction(int key) { return (key % table_size); }
        void insertElement(int key)
        {
            int index = hashFunction(key);
            table[index].push_back(key);
        }
        void deleteElement(int key)
        {
            int index = hashFunction(key);
            list<int>::iterator i;
            for (i = table[index].begin(); i != table[index].end(); i++)
                if (*i == key)
                    break;
            if (i != table[index].end())
                table[index].erase(i);
        }
        bool searchElement(int key)
        {
            int index = hashFunction(key);
            for (auto j : table[index])
                if (j == key)
                    return true;
            return false;
        }
        void clear()
        {
            for (int i = 0; i < table_size; i++)
                table[i].clear();
        }
        void displayHashTable()
        {
            for (int i = 0; i < table_size; i++)
            {
                cout << i;
                for (auto j : table[i])
                    cout << " ==> " << j;
                cout << endl;
            }
        }
    };


    class OpenHash
    {
        int n;
        int *t; // -1 = empty
    public:
        OpenHash(int size)
        {
            n = size;
            t = new int[n];
            for (int i = 0; i < n; i++)
                t[i] = -1;
        }
        void linearInsert(int data)
        { // key = (key+1) % size
            int key = data % n;
            for (int i = 0; i < n; i++)
            {
                if (t[key] == -1)
                {
                    t[key] = data;
                    return;
                }
                key = (key + 1) % n;
            }
            cout << "Table full\n";
        }
        void quadraticInsert(int data)
        { // (hash(x) + i^2) % n
            int h = data % n;
            for (int i = 0; i < n; i++)
            {
                int idx = (h + i * i) % n;
                if (t[idx] == -1)
                {
                    t[idx] = data;
                    return;
                }
            }
            cout << "No slot found for " << data << endl;
        }
        void doubleInsert(int k)
        { // h(k,i) = (h1(k) + i*h2(k)) % n
            int h1 = k % n, h2 = 1 + (k % 5);
            for (int i = 0; i < n; i++)
            {
                int idx = (h1 + i * h2) % n;
                if (t[idx] == -1)
                {
                    t[idx] = k;
                    return;
                }
            }
            cout << "No slot found for " << k << endl;
        }
    
        int linearSearch(int data)
        {
            int key = data % n;
            for (int i = 0; i < n; i++)
            {
                if (t[key] == data)
                    return key;
                if (t[key] == -1)
                    return -1;
                key = (key + 1) % n;
            }
            return -1;
        }
        int quadraticSearch(int data)
        {
            int h = data % n;
            for (int i = 0; i < n; i++)
            {
                int idx = (h + i * i) % n;
                if (t[idx] == data)
                    return idx;
                if (t[idx] == -1)
                    return -1;
            }
            return -1;
        }
        int doubleSearch(int k)
        {
            int h1 = k % n, h2 = 1 + (k % 5);
            for (int i = 0; i < n; i++)
            {
                int idx = (h1 + i * h2) % n;
                if (t[idx] == k)
                    return idx;
                if (t[idx] == -1)
                    return -1;
            }
            return -1;
        }
        void clear()
        {
            for (int i = 0; i < n; i++)
                t[i] = -1;
        }
        void display()
        {
            for (int i = 0; i < n; i++)
            {
                cout << i << " : ";
                if (t[i] == -1)
                    cout << "-";
                else
                    cout << t[i];
                cout << endl;
            }
        }
    };

    void run()
    {
        int method, size, choice, key;
        cout << "\n== Hashing ==\n1.Separate chaining 2.Linear probing 3.Quadratic probing 4.Double hashing\nChoice: ";
        cin >> method;
        cout << "Enter size of hash table: ";
        cin >> size;
        HashMapTable ht(size);
        OpenHash oh(size);
        do
        {
            cout << "\n1.INSERT KEYS 2.DELETE (chaining only) 3.DISPLAY 0.EXIT\nChoice: ";
            cin >> choice;
            switch (choice)
            {
            case 1:
                cout << "Enter keys (-1 to stop): ";
                cin >> key;
                while (key != -1)
                {
                    if (key < 0)
                        cout << "Enter a non-negative key\n";
                    else if (method == 1)
                        ht.insertElement(key);
                    else if (method == 2)
                        oh.linearInsert(key);
                    else if (method == 3)
                        oh.quadraticInsert(key);
                    else
                        oh.doubleInsert(key);
                    cin >> key;
                }
                break;
            case 2:
                if (method == 1)
                {
                    cout << "Enter key to delete: ";
                    cin >> key;
                    ht.deleteElement(key);
                }
                else
                    cout << "Delete is only available for separate chaining\n";
                break;
            case 3:
                if (method == 1)
                    ht.displayHashTable();
                else
                    oh.display();
                break;
            }
        } while (choice != 0);
    }
} 

namespace file_handling
{

    
    bool saveInts(const string &path, const vector<int> &v)
    {
        ofstream out(path.c_str());
        if (!out)
            return false;
        out << v.size() << "\n";
        for (size_t i = 0; i < v.size(); i++)
            out << v[i] << " ";
        out << "\n";
        return true;
    }
   
    bool loadInts(const string &path, vector<int> &v)
    {
        ifstream in(path.c_str());
        if (!in)
            return false;
        int n;
        if (!(in >> n) || n < 0)
            return false;
        vector<int> tmp;
        for (int i = 0; i < n; i++)
        {
            int x;
            if (!(in >> x))
                return false;
            tmp.push_back(x);
        }
        v = tmp;
        return true;
    }

   
    bool saveList(singly_list::LinkedList &l, const string &path)
    {
        vector<int> v;
        for (singly_list::Node *t = l.head; t; t = t->next)
            v.push_back(t->data);
        return saveInts(path, v);
    }
    bool loadList(singly_list::LinkedList &l, const string &path)
    {
        vector<int> v;
        if (!loadInts(path, v))
            return false;
        l.clear();
        for (size_t i = 0; i < v.size(); i++)
            l.push_back(v[i]);
        return true;
    }

    void run()
    {
        singly_list::LinkedList l;
        string path;
        int choice, n, value;
        do
        {
            cout << "\n== File Handling ==\n1.SAVE A LIST TO FILE 2.LOAD A LIST FROM FILE\n"
                 << "3.SORT AN ARRAY STORED IN A FILE 0.EXIT\nChoice: ";
            cin >> choice;
            if (choice == 1)
            {
                cout << "How many values? ";
                cin >> n;
                l.clear();
                for (int i = 0; i < n; i++)
                {
                    cout << "Value " << i + 1 << ": ";
                    cin >> value;
                    l.push_back(value);
                }
                cout << "File name: ";
                cin >> path;
                cout << (saveList(l, path) ? "Saved to " + path : "Could not write the file") << endl;
            }
            else if (choice == 2)
            {
                cout << "File name: ";
                cin >> path;
                if (loadList(l, path))
                {
                    cout << "Loaded list: ";
                    for (singly_list::Node *t = l.head; t; t = t->next)
                        cout << t->data << " ";
                    cout << endl;
                }
                else
                    cout << "Could not read the file\n";
            }
            else if (choice == 3)
            {
                vector<int> a;
                cout << "File name of the array: ";
                cin >> path;
                if (!loadInts(path, a))
                {
                    cout << "Could not read the file\n";
                    continue;
                }
                sorting_basic::bubbleSort(a.data(), (int)a.size());
                cout << "Sorted:";
                sorting_basic::printArray(a.data(), (int)a.size());
                cout << (saveInts("sorted_" + path, a) ? "Sorted array saved to sorted_" + path : "Could not write the file") << endl;
            }
        } while (choice != 0);
    }
} // namespace file_handling

int main()
{
    int choice;
    do
    {
        cout << "\nDATA STRUCTURES & ALGORITHMS \n"
             << " What do you want to start?\n"
             << " 1.  Dynamic 2D Arrays\n"
             << " 2.  Abstract Data Types & Singly Linked List\n"
             << " 3.  Doubly Linked List\n"
             << " 4.  Stack\n"
             << " 5.  Queue\n"
             << " 6.  Sorting I  (Bubble, Insertion, Selection)\n"
             << " 7.  Sorting II (Merge, Quick)\n"
             << " 8.  Binary Search Tree\n"
             << " 9.  AVL Tree\n"
             << " 10. Graph Algorithms (BFS / DFS)\n"
             << " 11. Hash Table & Hash Functions\n"
             << " 12. File Handling (save / load)\n"
             << " 0.  Exit\nChoice: ";
        if (!(cin >> choice))
            break;
        switch (choice)
        {
        case 1:
            pointers_arrays::run();
            break;
        case 2:
            singly_list::run();
            break;
        case 3:
            doubly_list::run();
            break;
        case 4:
            stack_ds::run();
            break;
        case 5:
            queue_ds::run();
            break;
        case 6:
            sorting_basic::run();
            break;
        case 7:
            sorting_advanced::run();
            break;
        case 8:
            bst::run();
            break;
        case 9:
            avl::run();
            break;
        case 10:
            graph_algo::run();
            break;
        case 11:
            hashing::run();
            break;
        case 12:
            file_handling::run();
            break;
        }
    } while (choice != 0);
    return 0;
}