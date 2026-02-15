# ⚡ Quick Start Guide - Task Master

## 🎯 Get Running in 2 Minutes!

### Step 1: Install C++ Compiler (30 seconds)

**Already have it?** Check:
```bash
g++ --version
```

**Don't have it?**

**Windows:** Download MinGW → https://sourceforge.net/projects/mingw-w64/
**macOS:** `xcode-select --install`
**Linux:** `sudo apt install g++`

### Step 2: Compile (30 seconds)

```bash
# Windows
g++ TaskMaster.cpp -o TaskMaster.exe

# macOS/Linux
g++ TaskMaster.cpp -o TaskMaster
```

### Step 3: Run (1 minute)

```bash
# Windows
TaskMaster.exe

# macOS/Linux
./TaskMaster
```

---

## 🎮 Quick Tutorial

### Create Your First Task

1. Choose option **1**
2. Enter:
   ```
   Title: Complete C++ project
   Description: Finish Task Master application
   Category: Study
   Priority: High
   Due Date: 20/02/2024
   ```
3. Done! ✓

### View All Tasks

- Choose option **2**
- See your tasks in a nice table

### Update a Task

- Choose option **4**
- Enter Task ID (e.g., 1)
- Select what to change
- Update and save

### Mark as Complete

- Choose option **7**
- Enter Task ID
- Task status changes to "Completed"

### View Statistics

- Choose option **8**
- See completion rate, priority distribution

---

## 📋 Main Menu Reference

```
1. Create New Task       → Add tasks
2. View All Tasks        → See table of all tasks
3. View Task Details     → Show one task in detail
4. Update Task           → Modify task info
5. Delete Task           → Remove task (asks confirmation)
6. Search Tasks          → Find tasks by criteria
7. Mark as Completed     → Update status to completed
8. View Statistics       → See your productivity stats
0. Exit                  → Quit application
```

---

## 🗂️ How Data is Stored

All tasks are saved in **tasks.txt** automatically.

Format:
```
ID|Title|Description|Category|Priority|Status|DueDate|CreatedDate
```

Example:
```
1|Buy groceries|Get milk and eggs|Personal|Medium|Pending|16/02/2024|15/02/2024
```

You can edit this file manually if needed!

---

## 🐛 Quick Fixes

### "g++ not found"
→ Install GCC/MinGW (see Step 1 above)

### Box characters look weird
→ Use Windows Terminal or update your console

### Can't create file
→ Run in a directory where you have write permissions

### Compilation errors
→ Make sure you have C++11 or newer:
```bash
g++ -std=c++11 TaskMaster.cpp -o TaskMaster
```

---

## 💡 Pro Tips

✅ **Search by Priority:** Option 6 → 4 → Enter "High"
✅ **Bulk Complete:** Create script to mark multiple tasks
✅ **Backup Data:** Copy tasks.txt regularly
✅ **Color Terminal:** Use Windows Terminal for best experience
✅ **Quick Access:** Add to PATH for system-wide access

---

## 🎯 Sample Workflow

```
Day 1:
1. Create 5 tasks for the week
2. Set priorities (High for urgent)
3. Add due dates

Day 2-6:
1. Check tasks (option 2)
2. Mark completed (option 7)
3. Update progress (option 4)

Day 7:
1. View statistics (option 8)
2. Clean up completed tasks
3. Plan next week
```

---

## 📤 Upload to GitHub - Fast Method

```bash
# Initialize
git init
git add TaskMaster.cpp README.md

# Commit
git commit -m "Task Master: C++ To-Do app with CRUD and file handling"

# Push (create repo on GitHub first)
git remote add origin https://github.com/YOUR_USERNAME/task-master-cpp.git
git branch -M main
git push -u origin main
```

**Repository Name:** `task-master-cpp`
**Description:** High-performance To-Do console app with C++, OOP, and file handling

---

## 🏆 Resume Line

```
Task Master - To-Do Console App | C++, OOP, File Handling
• Developed high-performance console application supporting full CRUD operations
• Implemented file handling for persistent data storage with auto-save functionality
• Applied modular OOP design with separate Task and TaskManager classes
• GitHub: github.com/YOUR_USERNAME/task-master-cpp
```

---

## 📞 Need Help?

**Email:** avijaiswal346@gmail.com
**LinkedIn:** [linkedin.com/in/avi0707](https://linkedin.com/in/avi0707)

---

**Made with ❤️ by Avi Jaiswal**

Now go build something awesome! 🚀