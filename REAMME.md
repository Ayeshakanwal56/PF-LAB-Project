Quiz and Examination Management System

**Course:** Programming Fundamentals Lab  
**Institution:** Institute of Space Technology (IST), Islamabad  

## Group Members
| Name          | Roll Number | Assigned Module |
| :---          | :---        | :---            |
| **Mahjabeen** | 260201020   | Module 1: Question Management (Dynamic Memory & File Handling) |

| **Ayesha**    | 260201008   | Module 2: Quiz Attempt & Checking (Raylib GUI Quiz Engine) |

| **Abbas**     | 260201078   | Module 3: Main Menu & Results (Role Navigation & Result Persistence) |

## How to Compile and Run (Windows + MinGW + Raylib)

1. Open a terminal (PowerShell or Command Prompt) inside the `PF-LAB-PROJECT` directory.
2. Compile `main.cpp` by linking your Raylib `include` and `lib` directories:
   ```powershell
   g++ main.cpp -o main.exe -I "C:\raylib\raylib-6.2_win64_mingw-w64\include" -L "C:\raylib\raylib-6.2_win64_mingw-w64\lib" -lraylib -lopengl32 -lgdi32 -lwinmm
   ```
3. Run the executable:
   ```powershell
   .\main.exe
   ```