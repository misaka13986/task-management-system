#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
using namespace std;

class Task {
public:
    int id;
    string title;
    string description;
    int priority;
    bool completed;
    
    Task(int i, string t, string d, int p) {
        id = i;
        title = t;
        description = d;
        priority = p;
        completed = false;
    }
};

vector<Task> tasks;
int nextId = 1;

void addTask() {
    string title, description;
    int priority;
    cout << "Enter task title: ";
    cin.ignore();
    getline(cin, title);
    cout << "Enter description: ";
    getline(cin, description);
    cout << "Enter priority (1-5, 1=highest): ";
    cin >> priority;
    if (priority < 1) priority = 1;
    if (priority > 5) priority = 5;
    tasks.push_back(Task(nextId++, title, description, priority));
    cout << "Task added successfully!" << endl;
}

void viewTasks() {
    if (tasks.empty()) {
        cout << "No tasks available." << endl;
        return;
    }
    cout << "\n========================================" << endl;
    cout << setw(4) << "ID" << setw(25) << "Title" << setw(10) << "Priority" << setw(12) << "Status" << endl;
    cout << "========================================" << endl;
    for (auto& t : tasks) {
        cout << setw(4) << t.id << setw(25) << t.title.substr(0, 20) << setw(10) << t.priority;
        if (t.completed) {
            cout << setw(12) << "Done" << endl;
        } else {
            cout << setw(12) << "Pending" << endl;
        }
    }
    cout << "========================================" << endl;
}

void viewTasksByPriority() {
    vector<Task*> sorted;
    for (auto& t : tasks) {
        sorted.push_back(&t);
    }
    sort(sorted.begin(), sorted.end(), [](Task* a, Task* b) {
        if (a->completed != b->completed) return a->completed < b->completed;
        return a->priority < b->priority;
    });
    cout << "\nSorted by priority (highest first):" << endl;
    cout << "========================================" << endl;
    for (auto& t : sorted) {
        cout << "ID:" << t->id << " | " << t->title << " | Priority:" << t->priority;
        if (t->completed) cout << " | DONE";
        cout << endl;
    }
    cout << "========================================" << endl;
}

void completeTask() {
    int id;
    cout << "Enter task ID to mark as completed: ";
    cin >> id;
    for (auto& t : tasks) {
        if (t.id == id) {
            t.completed = true;
            cout << "Task completed!" << endl;
            return;
        }
    }
    cout << "Task not found!" << endl;
}

void deleteTask() {
    int id;
    cout << "Enter task ID to delete: ";
    cin >> id;
    for (auto i = tasks.begin(); i != tasks.end(); i++) {
        if (i->id == id) {
            tasks.erase(i);
            cout << "Task deleted!" << endl;
            return;
        }
    }
    cout << "Task not found!" << endl;
}

void editTask() {
    int id;
    cout << "Enter task ID to edit: ";
    cin >> id;
    for (auto& t : tasks) {
        if (t.id == id) {
            string title, description;
            int priority;
            cout << "Enter new title (current: " << t.title << "): ";
            cin.ignore();
            getline(cin, title);
            if (!title.empty()) t.title = title;
            cout << "Enter new description (current: " << t.description << "): ";
            getline(cin, description);
            if (!description.empty()) t.description = description;
            cout << "Enter new priority (1-5, current: " << t.priority << "): ";
            cin >> priority;
            if (priority >= 1 && priority <= 5) t.priority = priority;
            cout << "Task updated!" << endl;
            return;
        }
    }
    cout << "Task not found!" << endl;
}

void showStatistics() {
    int total = tasks.size();
    int completed = 0;
    int pending = 0;
    for (auto& t : tasks) {
        if (t.completed) completed++;
        else pending++;
    }
    cout << "\n========== STATISTICS ==========" << endl;
    cout << "Total tasks: " << total << endl;
    cout << "Completed: " << completed << endl;
    cout << "Pending: " << pending << endl;
    if (total > 0) {
        cout << "Completion rate: " << (completed * 100 / total) << "%" << endl;
    }
    cout << "=================================" << endl;
}

void saveData() {
    ofstream file("tasks.txt");
    file << nextId << endl;
    file << tasks.size() << endl;
    for (auto& t : tasks) {
        file << t.id << endl;
        file << t.title << endl;
        file << t.description << endl;
        file << t.priority << endl;
        file << t.completed << endl;
    }
    file.close();
    cout << "Data saved!" << endl;
}

void loadData() {
    ifstream file("tasks.txt");
    if (!file) {
        cout << "No saved data found." << endl;
        return;
    }
    tasks.clear();
    file >> nextId;
    int n;
    file >> n;
    for (int i = 0; i < n; i++) {
        int id, priority;
        bool completed;
        string title, description;
        file >> id;
        file.ignore();
        getline(file, title);
        getline(file, description);
        file >> priority >> completed;
        Task t(id, title, description, priority);
        t.completed = completed;
        tasks.push_back(t);
    }
    file.close();
    cout << "Data loaded! " << tasks.size() << " tasks found." << endl;
}

int main() {
    loadData();
    int choice;
    while (true) {
        cout << "\n========== TASK MANAGER ==========" << endl;
        cout << "1. Add Task" << endl;
        cout << "2. View All Tasks" << endl;
        cout << "3. View by Priority" << endl;
        cout << "4. Complete Task" << endl;
        cout << "5. Delete Task" << endl;
        cout << "6. Edit Task" << endl;
        cout << "7. Statistics" << endl;
        cout << "8. Save Data" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;
        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: viewTasksByPriority(); break;
            case 4: completeTask(); break;
            case 5: deleteTask(); break;
            case 6: editTask(); break;
            case 7: showStatistics(); break;
            case 8: saveData(); break;
            case 0:
                saveData();
                cout << "Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice!" << endl;
        }
    }
}