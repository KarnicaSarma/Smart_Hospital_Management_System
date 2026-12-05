# MediQueue – Smart Hospital Management System

MediQueue is a web-based hospital emergency management system designed to simplify patient registration, prioritize emergency cases, manage waiting lists, and maintain treatment records through a clean and user-friendly interface.

## Features

- **Dashboard:** Overview of hospital activities and patient statistics.
- **Patient Registration:** Register patients with automatically generated IDs.
- **Emergency Prioritization:** Categorize patients into Critical, High, Medium, and Low priority levels.
- **Waiting List:** View and manage patients according to emergency priority.
- **Patient Search:** Search patient records using unique patient IDs.
- **Cancel Registration:** Remove patients from the waiting list.
- **Treatment Management:** Process the highest-priority waiting patient.
- **Treatment History:** Maintain records of treated patients.
- **Statistics:** View registered, waiting, treated, and emergency patient counts.

## Technologies Used

- HTML
- CSS
- JavaScript
- C Programming

## DSA Concepts Implemented

The core patient management logic in C demonstrates:

- Structures and Pointers
- Singly Linked List
- Priority Queue
- Stack
- Linear Search
- Dynamic Memory Allocation
- Insertion, Deletion and Traversal

## Project Structure

```text
MediQueue/
│
├── index.html
├── styles.css
├── app.js
├── hospital.c
├── hospital.exe
└── README.md
```

## How to Run

1. Clone or download this repository.
2. Open the project folder in Visual Studio Code.
3. Open `index.html`.
4. Run using the Live Server extension.
5. Explore the dashboard and patient management features.

To compile the C implementation using GCC:

```bash
gcc hospital.c -o hospital
```

Run the program:

```bash
./hospital
```

On Windows:

```bash
hospital.exe
```

## Project Objective

The objective of MediQueue is to develop an organized emergency patient management system that demonstrates the practical application of programming and data management concepts in healthcare.

## Color Theme

The website uses a warm, light hospital-themed palette with sage green, muted olive, soft terracotta, and off-white backgrounds.

## Disclaimer

This project is developed for academic and educational purposes. It is a simulation and is not intended for actual clinical or hospital decision-making.
