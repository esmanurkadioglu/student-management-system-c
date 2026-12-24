# Student Management System (C)

A console-based Student Management System built in C using **dual-indexed singly linked lists**. Each student record is stored once in memory and indexed by two separate sorted linked lists: one sorted by **Student ID** and one sorted alphabetically by **Name**.

## Features
- **Add Student:** Inserts a record and automatically maintains sorted order in both ID and Name lists.
- **Display All:** View all students sorted by ID or alphabetically by Name.
- **Search:** Look up students by ID or Name.
- **Update:** Modify a student's ID or Name while keeping both index lists synchronized.
- **Delete:** Safely removes the student record from both index lists and frees allocated memory.

## How to Compile & Run
```bash
gcc main.c -o student_management
./student_management
