# 🏧 ATM System (C++)

A console-based Automated Teller Machine (ATM) management system developed in C++. This project simulates real-world banking transactions with a clean user interface, persistent file storage, and structured data handling.

## ✨ Features

- 🔐 Secure Login: Authenticates clients using their Account Number and PIN code.
- ⚡ Quick Withdraw: Fast cash withdrawal with predefined amounts (20, 50, 100, 200, 400, 600, 800, 1000).
- 💵 Normal Withdraw: Allows custom withdrawal amounts (validated to be in multiples of 5).
- 📥 Deposit: Easily add funds to the account balance with confirmation prompts.
- 💳 Check Balance: Instant display of the current account balance.
- 💾 Persistent Storage: Automatically reads from and saves all client updates to a text file (Clients.txt) so data is never lost between sessions.

## 🛠️ Technologies & Concepts Used

- Language: C++ (C++17 Standard)
- IDE: Visual Studio
- Core Concepts:
  - File Handling (fstream) & Data Serialization
  - Structs, Enums, and Vectors (std::vector)
  - Input Validation & Error Handling
  - Modular & Procedural Programming

## 🚀 How to Run

1. Clone the repository:
  
   git clone https://github.com
   
2. Open the project:
   - Open the .sln file in Visual Studio (or compile the .cpp files using any C++ compiler like g++).
3. Ensure data file exists:
   - Make sure Clients.txt is in the same directory as the executable, formatted as:
     AccountNumber#//#PinCode#//#Name#//#Phone#//#Balance
4. Build and Run (Ctrl + F5 in Visual Studio).


## 👤 Author

Solaiman Solaiman
- GitHub: [@SolaimanSolaimn501](https://github.com)