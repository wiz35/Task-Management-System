#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;


struct Task {
    int id;
    string title;
    string description;
    int priority;
};


struct Node {
    Task data;
    Node* next;

    Node(Task t) : data(t), next(nullptr) {}
};

class TaskStack {
private:
    Node* top;

public:
    TaskStack() : top(nullptr) {}

    ~TaskStack() {
        while (top != nullptr) {
            pop();
        }
    }

    void push(Task t) {
        Node* newNode = new Node(t);
        newNode->next = top;
        top = newNode;
    }

    void pop() {
        if (top == nullptr) return;
        Node* temp = top;
        top = top->next;
        delete temp;
    }

    Task peek() {
        if (top != nullptr) return top->data;
        return {-1, "", "", -1};
    }

    bool isEmpty() {
        return top == nullptr;
    }

    void display() {
        if (isEmpty()) {
            cout << "No completed tasks yet.\n";
            return;
        }
        cout << "\n--- Completed Tasks History (Most Recent First) ---\n";
        Node* current = top;
        while (current != nullptr) {
            cout << "[ID: " << current->data.id << "] " << current->data.title 
                 << " (Priority: " << current->data.priority << ")\n";
            current = current->next;
        }
        cout << "-----------------------------------------------\n";
    }

    Node* getTop() { return top; }
};


class PriorityQueue {
private:
    Node* front;

public:
    PriorityQueue() : front(nullptr) {}

    ~PriorityQueue() {
        while (front != nullptr) {
            dequeue();
        }
    }

    
    void enqueue(Task t) {
        Node* newNode = new Node(t);
        
    
        if (front == nullptr || t.priority < front->data.priority) {
            newNode->next = front;
            front = newNode;
        } else {
          
            Node* current = front;
            while (current->next != nullptr && current->next->data.priority <= t.priority) {
                current = current->next;
            }
            newNode->next = current->next;
            current->next = newNode;
        }
    }

    Task dequeue() {
        if (front == nullptr) return {-1, "", "", -1};
        
        Node* temp = front;
        Task data = temp->data;
        front = front->next;
        delete temp;
        return data;
    }

    bool isEmpty() {
        return front == nullptr;
    }

    void display() {
        if (isEmpty()) {
            cout << "No pending tasks.\n";
            return;
        }
        cout << "\n--- Pending Tasks (Sorted by Priority) ---\n";
        Node* current = front;
        while (current != nullptr) {
            string pStr = (current->data.priority == 1) ? "HIGH" : (current->data.priority == 2) ? "MEDIUM" : "LOW";
            cout << "[PRIORITY: " << pStr << "] " << current->data.title 
                 << " - " << current->data.description << " (ID: " << current->data.id << ")\n";
            current = current->next;
        }
        cout << "------------------------------------------\n";
    }

    Node* getFront() { return front; }
};


void saveData(PriorityQueue& pq, TaskStack& stack) {
    ofstream outFile("tasks_data.txt");
    if (!outFile) {
        cout << "Error saving data!\n";
        return;
    }

    Node* curr = pq.getFront();
    while (curr != nullptr) {
        outFile << "P|" << curr->data.id << "|" << curr->data.priority << "|" 
                << curr->data.title << "|" << curr->data.description << endl;
        curr = curr->next;
    }

    curr = stack.getTop();
    while (curr != nullptr) {
        outFile << "C|" << curr->data.id << "|" << curr->data.priority << "|" 
                << curr->data.title << "|" << curr->data.description << endl;
        curr = curr->next;
    }

    outFile.close();
    cout << "Data saved successfully.\n";
}

void loadData(PriorityQueue& pq, TaskStack& stack) {
    ifstream inFile("tasks_data.txt");
    if (!inFile) {
        
        cout << "No save file found. Loading sample data...\n";
        pq.enqueue({1, "Fix Critical Bug", "Resolve login crash", 1});
        pq.enqueue({2, "Write Report", "Weekly status update", 2});
        pq.enqueue({3, "Clean Desk", "Organize workspace", 3});
        stack.push({4, "Morning Meeting", "Daily standup", 2});
        return;
    }

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        
        char type;
        Task t;
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);
        size_t pos4 = line.find('|', pos3 + 1);

        type = line[0];
        try {
            t.id = stoi(line.substr(pos1 + 1, pos2 - pos1 - 1));
            t.priority = stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
            t.title = line.substr(pos3 + 1, pos4 - pos3 - 1);
            t.description = line.substr(pos4 + 1);

            if (type == 'P') {
                pq.enqueue(t);
            } else if (type == 'C') {
                stack.push(t);
            }
        } catch (...) {
            continue; 
        }
    }
    inFile.close();
    cout << "Data loaded successfully.\n";
}

int main() {
    PriorityQueue taskQueue;
    TaskStack completedStack;
    int choice;
    int nextId = 5;
    loadData(taskQueue, completedStack);

    do {
        cout << "\n=================================\n";
        cout << "   TASK MANAGEMENT SYSTEM   \n";
        cout << "=================================\n";
        cout << "1. Add New Task\n";
        cout << "2. View Pending Tasks (Priority Order)\n";
        cout << "3. Complete Highest Priority Task\n";
        cout << "4. View History (Completed Tasks)\n";
        cout << "5. Save & Exit\n";
        cout << "Enter Choice: ";
        
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter number: ";
        }
        cin.ignore(); 

        switch (choice) {
            case 1: {
                Task t;
                t.id = nextId++;
                cout << "Enter Title: ";
                getline(cin, t.title);
                cout << "Enter Description: ";
                getline(cin, t.description);
                cout << "Enter Priority (1=High, 2=Med, 3=Low): ";
                cin >> t.priority;
                if (t.priority < 1) t.priority = 1;
                if (t.priority > 3) t.priority = 3;
                
                taskQueue.enqueue(t);
                cout << "Task Added!\n";
                break;
            }
            case 2:
                taskQueue.display();
                break;
            case 3:
                if (taskQueue.isEmpty()) {
                    cout << "No tasks to complete.\n";
                } else {
                    Task done = taskQueue.dequeue();
                    completedStack.push(done);
                    cout << "Completed: " << done.title << endl;
                }
                break;
            case 4:
                completedStack.display();
                break;
            case 5:
                saveData(taskQueue, completedStack);
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}
