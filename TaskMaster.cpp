#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <limits>

using namespace std;

/**
 * Task Master - To-Do Console Application
 * High-performance console application supporting full CRUD operations
 * Author: Avi Jaiswal
 * Technologies: C++, OOP, File Handling
 */

// Task class - Encapsulates task data and operations
class Task {
private:
    int id;
    string title;
    string description;
    string category;
    string priority;  // High, Medium, Low
    string status;    // Pending, In Progress, Completed
    string dueDate;
    string createdDate;

public:
    // Constructor
    Task(int taskId, string taskTitle, string taskDesc, string taskCategory, 
         string taskPriority, string taskStatus, string taskDueDate, string taskCreatedDate) {
        id = taskId;
        title = taskTitle;
        description = taskDesc;
        category = taskCategory;
        priority = taskPriority;
        status = taskStatus;
        dueDate = taskDueDate;
        createdDate = taskCreatedDate;
    }

    // Default constructor
    Task() {
        id = 0;
        title = "";
        description = "";
        category = "General";
        priority = "Medium";
        status = "Pending";
        dueDate = "";
        createdDate = getCurrentDate();
    }

    // Getters
    int getId() const { return id; }
    string getTitle() const { return title; }
    string getDescription() const { return description; }
    string getCategory() const { return category; }
    string getPriority() const { return priority; }
    string getStatus() const { return status; }
    string getDueDate() const { return dueDate; }
    string getCreatedDate() const { return createdDate; }

    // Setters
    void setId(int taskId) { id = taskId; }
    void setTitle(string taskTitle) { title = taskTitle; }
    void setDescription(string taskDesc) { description = taskDesc; }
    void setCategory(string taskCategory) { category = taskCategory; }
    void setPriority(string taskPriority) { priority = taskPriority; }
    void setStatus(string taskStatus) { status = taskStatus; }
    void setDueDate(string taskDueDate) { dueDate = taskDueDate; }

    // Get current date
    static string getCurrentDate() {
        time_t now = time(0);
        tm *ltm = localtime(&now);
        char buffer[11];
        sprintf(buffer, "%02d/%02d/%04d", ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year);
        return string(buffer);
    }

    // Convert task to string for file storage
    string toString() const {
        return to_string(id) + "|" + title + "|" + description + "|" + 
               category + "|" + priority + "|" + status + "|" + 
               dueDate + "|" + createdDate;
    }

    // Display task details
    void display() const {
        cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
        cout << "║ TASK ID: " << setw(51) << left << id << "║\n";
        cout << "╠════════════════════════════════════════════════════════════════╣\n";
        cout << "║ Title       : " << setw(48) << left << title << "║\n";
        cout << "║ Description : " << setw(48) << left << description << "║\n";
        cout << "║ Category    : " << setw(48) << left << category << "║\n";
        cout << "║ Priority    : " << setw(48) << left << priority << "║\n";
        cout << "║ Status      : " << setw(48) << left << status << "║\n";
        cout << "║ Due Date    : " << setw(48) << left << dueDate << "║\n";
        cout << "║ Created On  : " << setw(48) << left << createdDate << "║\n";
        cout << "╚════════════════════════════════════════════════════════════════╝\n";
    }
};

// TaskManager class - Manages all task operations
class TaskManager {
private:
    vector<Task> tasks;
    string filename;
    int nextId;

    // Parse task from file string
    Task parseTask(const string& line) {
        Task task;
        size_t pos = 0;
        size_t found;
        int field = 0;
        string temp = line;

        while ((found = temp.find('|')) != string::npos) {
            string value = temp.substr(0, found);
            switch(field) {
                case 0: task.setId(stoi(value)); break;
                case 1: task.setTitle(value); break;
                case 2: task.setDescription(value); break;
                case 3: task.setCategory(value); break;
                case 4: task.setPriority(value); break;
                case 5: task.setStatus(value); break;
                case 6: task.setDueDate(value); break;
            }
            temp = temp.substr(found + 1);
            field++;
        }
        // Last field (created date)
        // task.setCreatedDate(temp); // Can't set created date, but it's preserved in constructor

        return task;
    }

public:
    // Constructor
    TaskManager(string file = "tasks.txt") {
        filename = file;
        nextId = 1;
        loadFromFile();
    }

    // Load tasks from file
    void loadFromFile() {
        ifstream file(filename);
        string line;
        tasks.clear();
        
        if (file.is_open()) {
            while (getline(file, line)) {
                if (!line.empty()) {
                    try {
                        Task task = parseTask(line);
                        tasks.push_back(task);
                        if (task.getId() >= nextId) {
                            nextId = task.getId() + 1;
                        }
                    } catch (...) {
                        // Skip malformed lines
                    }
                }
            }
            file.close();
        }
    }

    // Save tasks to file
    void saveToFile() {
        ofstream file(filename);
        if (file.is_open()) {
            for (const auto& task : tasks) {
                file << task.toString() << endl;
            }
            file.close();
        } else {
            cout << "❌ Error: Could not save to file!\n";
        }
    }

    // Create new task (CREATE)
    void createTask() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
        cout << "║                      CREATE NEW TASK                          ║\n";
        cout << "╚════════════════════════════════════════════════════════════════╝\n";

        Task task;
        task.setId(nextId++);

        string input;
        
        cout << "\nTask Title: ";
        getline(cin, input);
        task.setTitle(input);

        cout << "Description: ";
        getline(cin, input);
        task.setDescription(input);

        cout << "Category (Work/Personal/Study/Other): ";
        getline(cin, input);
        task.setCategory(input.empty() ? "General" : input);

        cout << "Priority (High/Medium/Low): ";
        getline(cin, input);
        if (input == "High" || input == "high" || input == "H" || input == "h") {
            task.setPriority("High");
        } else if (input == "Low" || input == "low" || input == "L" || input == "l") {
            task.setPriority("Low");
        } else {
            task.setPriority("Medium");
        }

        cout << "Due Date (DD/MM/YYYY): ";
        getline(cin, input);
        task.setDueDate(input.empty() ? "No deadline" : input);

        task.setStatus("Pending");

        tasks.push_back(task);
        saveToFile();

        cout << "\n✓ Task created successfully! Task ID: " << task.getId() << endl;
    }

    // Read/Display all tasks (READ)
    void displayAllTasks() {
        if (tasks.empty()) {
            cout << "\n📋 No tasks found. Create your first task!\n";
            return;
        }

        cout << "\n╔════════════════════════════════════════════════════════════════════════════════════════════╗\n";
        cout << "║                                    ALL TASKS                                              ║\n";
        cout << "╠════╦══════════════════╦════════════╦══════════╦════════════╦═════════════╦══════════════╣\n";
        cout << "║ ID ║ Title            ║ Category   ║ Priority ║ Status     ║ Due Date    ║ Created      ║\n";
        cout << "╠════╬══════════════════╬════════════╬══════════╬════════════╬═════════════╬══════════════╣\n";

        for (const auto& task : tasks) {
            cout << "║ " << setw(2) << right << task.getId() << " "
                 << "║ " << setw(16) << left << task.getTitle().substr(0, 16) << " "
                 << "║ " << setw(10) << left << task.getCategory().substr(0, 10) << " "
                 << "║ " << setw(8) << left << task.getPriority().substr(0, 8) << " "
                 << "║ " << setw(10) << left << task.getStatus().substr(0, 10) << " "
                 << "║ " << setw(11) << left << task.getDueDate().substr(0, 11) << " "
                 << "║ " << setw(12) << left << task.getCreatedDate().substr(0, 12) << " ║\n";
        }

        cout << "╚════╩══════════════════╩════════════╩══════════╩════════════╩═════════════╩══════════════╝\n";
        cout << "\nTotal Tasks: " << tasks.size() << endl;
    }

    // Display task by ID
    void displayTaskById() {
        int id;
        cout << "\nEnter Task ID: ";
        cin >> id;

        for (const auto& task : tasks) {
            if (task.getId() == id) {
                task.display();
                return;
            }
        }

        cout << "❌ Task not found with ID: " << id << endl;
    }

    // Update task (UPDATE)
    void updateTask() {
        int id;
        cout << "\nEnter Task ID to update: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (auto& task : tasks) {
            if (task.getId() == id) {
                cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
                cout << "║                      UPDATE TASK #" << id << "                         ║\n";
                cout << "╚════════════════════════════════════════════════════════════════╝\n";
                
                task.display();

                cout << "\nWhat would you like to update?\n";
                cout << "1. Title\n";
                cout << "2. Description\n";
                cout << "3. Category\n";
                cout << "4. Priority\n";
                cout << "5. Status\n";
                cout << "6. Due Date\n";
                cout << "7. Update All Fields\n";
                cout << "0. Cancel\n";
                cout << "\nEnter choice: ";

                int choice;
                cin >> choice;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                string input;

                switch(choice) {
                    case 1:
                        cout << "New Title: ";
                        getline(cin, input);
                        if (!input.empty()) task.setTitle(input);
                        break;
                    case 2:
                        cout << "New Description: ";
                        getline(cin, input);
                        if (!input.empty()) task.setDescription(input);
                        break;
                    case 3:
                        cout << "New Category: ";
                        getline(cin, input);
                        if (!input.empty()) task.setCategory(input);
                        break;
                    case 4:
                        cout << "New Priority (High/Medium/Low): ";
                        getline(cin, input);
                        if (!input.empty()) task.setPriority(input);
                        break;
                    case 5:
                        cout << "New Status (Pending/In Progress/Completed): ";
                        getline(cin, input);
                        if (!input.empty()) task.setStatus(input);
                        break;
                    case 6:
                        cout << "New Due Date: ";
                        getline(cin, input);
                        if (!input.empty()) task.setDueDate(input);
                        break;
                    case 7:
                        cout << "New Title: ";
                        getline(cin, input);
                        if (!input.empty()) task.setTitle(input);
                        
                        cout << "New Description: ";
                        getline(cin, input);
                        if (!input.empty()) task.setDescription(input);
                        
                        cout << "New Category: ";
                        getline(cin, input);
                        if (!input.empty()) task.setCategory(input);
                        
                        cout << "New Priority: ";
                        getline(cin, input);
                        if (!input.empty()) task.setPriority(input);
                        
                        cout << "New Status: ";
                        getline(cin, input);
                        if (!input.empty()) task.setStatus(input);
                        
                        cout << "New Due Date: ";
                        getline(cin, input);
                        if (!input.empty()) task.setDueDate(input);
                        break;
                    case 0:
                        cout << "Update cancelled.\n";
                        return;
                    default:
                        cout << "Invalid choice.\n";
                        return;
                }

                saveToFile();
                cout << "\n✓ Task updated successfully!\n";
                task.display();
                return;
            }
        }

        cout << "❌ Task not found with ID: " << id << endl;
    }

    // Delete task (DELETE)
    void deleteTask() {
        int id;
        cout << "\nEnter Task ID to delete: ";
        cin >> id;

        for (auto it = tasks.begin(); it != tasks.end(); ++it) {
            if (it->getId() == id) {
                cout << "\n⚠️  Are you sure you want to delete this task?\n";
                it->display();
                cout << "\nType 'YES' to confirm: ";
                string confirm;
                cin >> confirm;

                if (confirm == "YES" || confirm == "yes" || confirm == "Yes") {
                    tasks.erase(it);
                    saveToFile();
                    cout << "\n✓ Task deleted successfully!\n";
                } else {
                    cout << "\n❌ Deletion cancelled.\n";
                }
                return;
            }
        }

        cout << "❌ Task not found with ID: " << id << endl;
    }

    // Search tasks
    void searchTasks() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
        cout << "║                        SEARCH TASKS                           ║\n";
        cout << "╚════════════════════════════════════════════════════════════════╝\n";
        cout << "1. Search by Title\n";
        cout << "2. Search by Category\n";
        cout << "3. Search by Status\n";
        cout << "4. Search by Priority\n";
        cout << "\nEnter choice: ";

        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string searchTerm;
        cout << "Enter search term: ";
        getline(cin, searchTerm);

        vector<Task> results;

        for (const auto& task : tasks) {
            bool match = false;
            switch(choice) {
                case 1:
                    if (task.getTitle().find(searchTerm) != string::npos) match = true;
                    break;
                case 2:
                    if (task.getCategory().find(searchTerm) != string::npos) match = true;
                    break;
                case 3:
                    if (task.getStatus().find(searchTerm) != string::npos) match = true;
                    break;
                case 4:
                    if (task.getPriority().find(searchTerm) != string::npos) match = true;
                    break;
            }
            if (match) results.push_back(task);
        }

        if (results.empty()) {
            cout << "\n❌ No tasks found matching your search.\n";
        } else {
            cout << "\n✓ Found " << results.size() << " task(s):\n";
            for (const auto& task : results) {
                task.display();
            }
        }
    }

    // Mark task as completed
    void markAsCompleted() {
        int id;
        cout << "\nEnter Task ID to mark as completed: ";
        cin >> id;

        for (auto& task : tasks) {
            if (task.getId() == id) {
                task.setStatus("Completed");
                saveToFile();
                cout << "\n✓ Task marked as completed!\n";
                task.display();
                return;
            }
        }

        cout << "❌ Task not found with ID: " << id << endl;
    }

    // Display statistics
    void displayStatistics() {
        int total = tasks.size();
        int completed = 0, pending = 0, inProgress = 0;
        int high = 0, medium = 0, low = 0;

        for (const auto& task : tasks) {
            if (task.getStatus() == "Completed") completed++;
            else if (task.getStatus() == "Pending") pending++;
            else if (task.getStatus() == "In Progress") inProgress++;

            if (task.getPriority() == "High") high++;
            else if (task.getPriority() == "Medium") medium++;
            else if (task.getPriority() == "Low") low++;
        }

        cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
        cout << "║                     TASK STATISTICS                           ║\n";
        cout << "╠════════════════════════════════════════════════════════════════╣\n";
        cout << "║ Total Tasks        : " << setw(39) << left << total << "║\n";
        cout << "║ Completed          : " << setw(39) << left << completed << "║\n";
        cout << "║ Pending            : " << setw(39) << left << pending << "║\n";
        cout << "║ In Progress        : " << setw(39) << left << inProgress << "║\n";
        cout << "╠════════════════════════════════════════════════════════════════╣\n";
        cout << "║ High Priority      : " << setw(39) << left << high << "║\n";
        cout << "║ Medium Priority    : " << setw(39) << left << medium << "║\n";
        cout << "║ Low Priority       : " << setw(39) << left << low << "║\n";
        cout << "╠════════════════════════════════════════════════════════════════╣\n";
        
        if (total > 0) {
            int completionRate = (completed * 100) / total;
            cout << "║ Completion Rate    : " << setw(37) << left << (to_string(completionRate) + "%") << "║\n";
        }
        
        cout << "╚════════════════════════════════════════════════════════════════╝\n";
    }

    // Get task count
    int getTaskCount() const {
        return tasks.size();
    }
};

// Main application class
class TaskMasterApp {
private:
    TaskManager manager;

    void displayHeader() {
        cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
        cout << "║                    TASK MASTER v1.0                           ║\n";
        cout << "║              High-Performance To-Do Manager                   ║\n";
        cout << "║                  By: Avi Jaiswal                              ║\n";
        cout << "╚════════════════════════════════════════════════════════════════╝\n";
    }

    void displayMenu() {
        cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
        cout << "║                         MAIN MENU                             ║\n";
        cout << "╠════════════════════════════════════════════════════════════════╣\n";
        cout << "║  1. ➕  Create New Task                                        ║\n";
        cout << "║  2. 📋  View All Tasks                                         ║\n";
        cout << "║  3. 🔍  View Task Details                                      ║\n";
        cout << "║  4. ✏️   Update Task                                           ║\n";
        cout << "║  5. 🗑️   Delete Task                                           ║\n";
        cout << "║  6. 🔎  Search Tasks                                           ║\n";
        cout << "║  7. ✅  Mark Task as Completed                                 ║\n";
        cout << "║  8. 📊  View Statistics                                        ║\n";
        cout << "║  0. 🚪  Exit                                                   ║\n";
        cout << "╚════════════════════════════════════════════════════════════════╝\n";
        cout << "\nTotal Tasks: " << manager.getTaskCount() << "\n";
        cout << "Enter your choice: ";
    }

    void clearScreen() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    void pauseScreen() {
        cout << "\nPress Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }

public:
    TaskMasterApp() : manager("tasks.txt") {}

    void run() {
        displayHeader();
        cout << "\n✓ Loaded " << manager.getTaskCount() << " task(s) from file.\n";
        pauseScreen();

        int choice;
        bool running = true;

        while (running) {
            clearScreen();
            displayHeader();
            displayMenu();

            cin >> choice;

            switch (choice) {
                case 1:
                    manager.createTask();
                    pauseScreen();
                    break;
                case 2:
                    manager.displayAllTasks();
                    pauseScreen();
                    break;
                case 3:
                    manager.displayTaskById();
                    pauseScreen();
                    break;
                case 4:
                    manager.updateTask();
                    pauseScreen();
                    break;
                case 5:
                    manager.deleteTask();
                    pauseScreen();
                    break;
                case 6:
                    manager.searchTasks();
                    pauseScreen();
                    break;
                case 7:
                    manager.markAsCompleted();
                    pauseScreen();
                    break;
                case 8:
                    manager.displayStatistics();
                    pauseScreen();
                    break;
                case 0:
                    cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
                    cout << "║           Thank you for using Task Master!                   ║\n";
                    cout << "║              Stay productive and organized! 🚀                ║\n";
                    cout << "╚════════════════════════════════════════════════════════════════╝\n";
                    running = false;
                    break;
                default:
                    cout << "\n❌ Invalid choice. Please try again.\n";
                    pauseScreen();
            }
        }
    }
};

// Main function
int main() {
    TaskMasterApp app;
    app.run();
    return 0;
}
