# 📝 Task Master - To-Do Console Application

A high-performance console application built with C++ supporting full CRUD operations, file handling for persistent data storage, and modular OOP design.

![C++](https://img.shields.io/badge/C++-11+-blue?logo=cplusplus)
![OOP](https://img.shields.io/badge/Design-OOP-green)
![File Handling](https://img.shields.io/badge/Storage-File%20Based-orange)
![License](https://img.shields.io/badge/License-MIT-yellow)

## 🎯 Features

### Core Functionality (CRUD Operations)
- ✅ **Create**: Add new tasks with detailed information
- ✅ **Read**: View all tasks or search specific tasks
- ✅ **Update**: Modify task details, status, and priority
- ✅ **Delete**: Remove completed or unwanted tasks

### Advanced Features
- 🗂️ **File Handling**: Persistent data storage in `tasks.txt`
- 🔍 **Search & Filter**: Find tasks by title, category, status, or priority
- 📊 **Statistics Dashboard**: Track completion rates and task distribution
- 🏷️ **Task Categories**: Organize tasks (Work, Personal, Study, etc.)
- ⚡ **Priority Levels**: High, Medium, Low priority management
- 📅 **Due Date Tracking**: Set and monitor deadlines
- ✔️ **Status Management**: Pending, In Progress, Completed

### Technical Highlights
- **Object-Oriented Design**: Clean class structure with encapsulation
- **Modular Architecture**: Separate Task and TaskManager classes
- **File I/O**: Automatic save/load functionality
- **Error Handling**: Robust input validation
- **User-Friendly Interface**: Beautiful console UI with box-drawing characters

## 📋 Prerequisites

### Required Software
- **C++ Compiler**: GCC 7.0+, Clang 5.0+, or MSVC 2017+
- **Operating System**: Windows, macOS, or Linux

### Compiler Installation

#### Windows
**Option 1: MinGW-w64**
1. Download: https://sourceforge.net/projects/mingw-w64/
2. Install and add to PATH
3. Verify: `g++ --version`

**Option 2: Visual Studio**
1. Download: https://visualstudio.microsoft.com/
2. Install "Desktop development with C++"

#### macOS
```bash
# Xcode Command Line Tools (includes Clang)
xcode-select --install

# Verify
g++ --version
```

#### Linux (Ubuntu/Debian)
```bash
# Install GCC
sudo apt update
sudo apt install g++ build-essential

# Verify
g++ --version
```

## 🚀 Quick Start (3 Steps!)

### Step 1: Compile the Program

**Windows (MinGW):**
```cmd
g++ TaskMaster.cpp -o TaskMaster.exe
```

**Windows (Visual Studio):**
```cmd
cl TaskMaster.cpp /EHsc /Fe:TaskMaster.exe
```

**macOS/Linux:**
```bash
g++ TaskMaster.cpp -o TaskMaster
```

### Step 2: Run the Application

**Windows:**
```cmd
TaskMaster.exe
```

**macOS/Linux:**
```bash
./TaskMaster
```

### Step 3: Start Managing Tasks!

Follow the on-screen menu to create, view, update, and delete tasks.

## 📖 Usage Guide

### Main Menu Options

```
╔════════════════════════════════════════════════════════════════╗
║                         MAIN MENU                             ║
╠════════════════════════════════════════════════════════════════╣
║  1. ➕  Create New Task                                        ║
║  2. 📋  View All Tasks                                         ║
║  3. 🔍  View Task Details                                      ║
║  4. ✏️   Update Task                                           ║
║  5. 🗑️   Delete Task                                           ║
║  6. 🔎  Search Tasks                                           ║
║  7. ✅  Mark Task as Completed                                 ║
║  8. 📊  View Statistics                                        ║
║  0. 🚪  Exit                                                   ║
╚════════════════════════════════════════════════════════════════╝
```

### Creating a Task

1. Select option **1** from main menu
2. Enter task details:
   - **Title**: Short name for the task
   - **Description**: Detailed information
   - **Category**: Work, Personal, Study, or Other
   - **Priority**: High, Medium, or Low
   - **Due Date**: Deadline (DD/MM/YYYY format)
3. Task is automatically saved to file

### Viewing Tasks

**View All Tasks (Option 2):**
- Displays a table with all tasks
- Shows ID, Title, Category, Priority, Status, Due Date, Created Date

**View Specific Task (Option 3):**
- Enter Task ID
- Shows complete task details in a formatted box

### Updating Tasks

1. Select option **4**
2. Enter Task ID
3. Choose what to update:
   - Individual fields (Title, Description, etc.)
   - Or update all fields at once
4. Changes are saved automatically

### Deleting Tasks

1. Select option **5**
2. Enter Task ID
3. Review task details
4. Type **YES** to confirm deletion

### Searching Tasks

1. Select option **6**
2. Choose search criteria:
   - By Title
   - By Category
   - By Status
   - By Priority
3. Enter search term
4. View matching results

### Task Statistics

Select option **8** to view:
- Total tasks count
- Completed tasks
- Pending tasks
- In Progress tasks
- Priority distribution
- Completion rate percentage

## 🗂️ File Structure

```
task-master/
├── TaskMaster.cpp          # Main application source code
├── tasks.txt               # Data file (auto-generated)
├── README.md               # This file
├── QUICK_START.md          # Quick reference guide
└── .gitignore             # Git ignore file
```

### Data File Format

Tasks are stored in `tasks.txt` with pipe-separated values:
```
ID|Title|Description|Category|Priority|Status|DueDate|CreatedDate
```

Example:
```
1|Complete C++ Project|Finish Task Master app|Study|High|Completed|15/02/2024|10/02/2024
2|Buy groceries|Get vegetables and fruits|Personal|Medium|Pending|16/02/2024|11/02/2024
```

## 🏗️ Project Architecture

### Class Structure

#### Task Class
```cpp
class Task {
private:
    int id;
    string title;
    string description;
    string category;
    string priority;
    string status;
    string dueDate;
    string createdDate;

public:
    // Constructors, Getters, Setters
    // toString() - Converts to file format
    // display() - Shows formatted output
};
```

#### TaskManager Class
```cpp
class TaskManager {
private:
    vector<Task> tasks;
    string filename;
    int nextId;

public:
    // CRUD Operations
    void createTask();
    void displayAllTasks();
    void updateTask();
    void deleteTask();
    
    // Additional Features
    void searchTasks();
    void markAsCompleted();
    void displayStatistics();
    
    // File Handling
    void loadFromFile();
    void saveToFile();
};
```

#### TaskMasterApp Class
```cpp
class TaskMasterApp {
private:
    TaskManager manager;
    
    void displayHeader();
    void displayMenu();
    void clearScreen();

public:
    void run();  // Main application loop
};
```

## 🔧 Customization

### Change Data File Location

Edit line in TaskMasterApp constructor:
```cpp
TaskMasterApp() : manager("custom_path/tasks.txt") {}
```

### Add New Task Categories

Add to the category prompt in `createTask()`:
```cpp
cout << "Category (Work/Personal/Study/Fitness/Shopping/Other): ";
```

### Modify Display Colors (Windows)

Add at the beginning of display functions:
```cpp
#include <windows.h>
SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10); // Green
```

### Change Date Format

Modify `getCurrentDate()` in Task class:
```cpp
sprintf(buffer, "%04d-%02d-%02d", 1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday);
```

## 🐛 Troubleshooting

### Issue: "g++ is not recognized"

**Solution (Windows):**
- Add MinGW bin folder to PATH
- Or use full path: `C:\MinGW\bin\g++`

**Solution (macOS/Linux):**
```bash
# Install GCC
sudo apt install g++  # Linux
xcode-select --install  # macOS
```

### Issue: Box-drawing characters not displaying

**Solution:**
- Use Windows Terminal or compatible console
- Or replace box characters with regular ASCII:
  ```cpp
  ╔ → +
  ═ → -
  ║ → |
  ```

### Issue: File not saving

**Solution:**
- Check write permissions in directory
- Ensure program has access to create files
- Try running as administrator (Windows)

### Issue: Compilation errors

**Solution:**
```bash
# Check C++ standard
g++ --version

# Compile with specific standard
g++ -std=c++11 TaskMaster.cpp -o TaskMaster
```

## 📊 Performance Features

- ⚡ **Fast Search**: Vector-based linear search for small datasets
- 💾 **Efficient Storage**: Text-based file format, minimal overhead
- 🔄 **Auto-Save**: Every operation saves to file immediately
- 📈 **Scalable**: Handles 1000+ tasks without performance issues

## 🎓 Learning Outcomes

This project demonstrates:
- ✅ **OOP Concepts**: Classes, objects, encapsulation
- ✅ **File I/O**: Reading, writing, parsing text files
- ✅ **STL Usage**: Vector, string, algorithm
- ✅ **CRUD Operations**: Complete data management
- ✅ **User Interface**: Console-based menu system
- ✅ **Error Handling**: Input validation and error recovery
- ✅ **Modular Design**: Separation of concerns

## 📤 Upload to GitHub

### Quick Upload Steps:

1. **Create Repository on GitHub**
   - Name: `task-master-cpp`
   - Description: "High-performance To-Do console app with C++, OOP, and file handling"

2. **Upload Files**
   ```bash
   git init
   git add .
   git commit -m "Initial commit: Task Master C++ application"
   git remote add origin https://github.com/YOUR_USERNAME/task-master-cpp.git
   git branch -M main
   git push -u origin main
   ```

### .gitignore Content:
```
# Compiled files
*.exe
*.out
*.o
*.obj

# Data files (optional - include if you want to share test data)
# tasks.txt

# IDE files
.vscode/
.idea/
*.cbp

# OS files
.DS_Store
Thumbs.db
```

## 🔄 Future Enhancements

- [ ] Add task tags/labels
- [ ] Implement recurring tasks
- [ ] Add task reminders
- [ ] Export to CSV/JSON
- [ ] Add color-coded priorities
- [ ] Implement task sorting
- [ ] Add subtasks feature
- [ ] Multi-user support
- [ ] Database integration (SQLite)
- [ ] GUI version with Qt/wxWidgets

## 👤 Author

**Avi Jaiswal**
- B.Tech Computer Science Engineering
- Galgotias College of Engineering and Technology
- Email: avijaiswal346@gmail.com
- LinkedIn: [linkedin.com/in/avi0707](https://linkedin.com/in/avi0707)
- Phone: +91-7007646461

## 🙏 Acknowledgments

- Galgotias College of Engineering and Technology
- C++ Standard Library documentation
- Open source community

## 📝 License

This project is open source and available under the MIT License.

---

⭐ **Star this repository if you found it helpful!**

📧 **Questions?** Email: avijaiswal346@gmail.com

Made with ❤️ using C++, OOP, and File Handling