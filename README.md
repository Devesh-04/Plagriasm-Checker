# 🔍 CLI Plagiarism Checker (KMP Algorithm)

This is a simple **Command-Line Interface (CLI)** based **Plagiarism Checker** written in **C++**, using the **Knuth-Morris-Pratt (KMP)** algorithm for efficient pattern matching.

---

## 📌 Features

- Uses the KMP algorithm for fast substring matching
- Compares two text files for similarity based on n-word phrases
- Calculates and reports:
  - Number of matched phrases
  - Total number of phrases
  - Percentage similarity
- Cleans and normalizes text (removes punctuation, lowercase)
- Simple and easy to run on any system with a C++ compiler

---

## 🚀 Getting Started

### 🛠️ Prerequisites

- A C++ compiler (e.g., `g++`)
- Terminal or command line access

---

### 📁 File Structure

├── main.cpp # Main program
├── file1.txt # First text file to check
├── file2.txt # Second text file to check
└── README.md # This file

### ⚙️ Compile the Code

```bash
g++ -o plagcheck main.cpp
./plagcheck file1.txt file2.txt

