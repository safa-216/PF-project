Hospital Management System with Emergency Priority

Project Overview

The Hospital Management System is a console-based application developed in C as part of the Programming Fundamentals (CSP-121) course at IOBM.

The project helps manage basic hospital operations, including patient registration, record management, emergency prioritization, and patient discharge with bill generation.

Features

- Add Patient: Register patients with their ID, name, age, disease, severity level, and admission days.
- View All Patients: Display all registered patients in an organized table.
- Search Patient: Find patient records using their unique ID.
- Emergency Priority List: Display patients according to severity, with critical cases shown first.
- Discharge Patient: Discharge patients and generate a hospital bill.
- Bill Generation: Calculate room charges and medicine charges.
- File Handling: Save patient records in a text file and load them automatically when the program starts.
- Input Validation: Handle invalid inputs and prevent duplicate patient IDs.

Technologies Used

- C Programming Language
- Standard C Libraries
- File Handling
- Structures and Arrays
- Functions and Pointers
- Conditional Statements and Loops

Billing System

The hospital bill is calculated using the following formula:

Total Bill = Room Charges + Medicine Charges

- Room charge: Rs. 3,000 per day.
- Medicine charges: Entered by the user.

Project Files

- "hospital_management.c" – Main source code.
- "patients.txt" – Stores patient records automatically when the program saves them.

How to Compile and Run

Make sure GCC is installed on your computer.

Compile:

gcc hospital_management.c -o hospital_management

Run on Windows:

hospital_management.exe

Run on Linux/macOS:

./hospital_management

Concepts Implemented

This project demonstrates the practical use of:

- Variables and operators
- If-else statements and switch
- Loops
- Arrays
- Functions
- Structures
- Pointers
- File handling
- Input validation
- Bubble sort

Author

safa-216

Course

Programming Fundamentals (CSP-121), IOBM
