# CIS 5 Final Project

CIS 5 (Programming Concepts and Methodology I), Moreno Valley College, Fall 2026.

## Overview

This assignment is a cumulative C++ program that uses the skills taught throughout the course. You may choose the scenario for your program. A report, a menu-driven utility, or a quiz are all acceptable, provided the requirements below are met.

## Requirements

Your program must use all of the following:

- Variables and control flow, including `if`, `else`, and a loop
- Functions
- At least one array
- A pointer and a reference
- `std::string` and a struct
- `iostream`: `cout`, and `cin` or `getline`
- `iomanip`, including `setw`, so that a report or table lines up
- One additional library introduced in Week 15: `fstream`, `cctype`, or `rand`

The following are not allowed:

- Classes
- The `vector` container
- Images
- Topics that were not covered in class

## Getting Started

1. Open the starter repository at [https://github.com/RCCD-SW/CIS-5-Final-Project](https://github.com/RCCD-SW/CIS-5-Final-Project). Click **Use this template**, or **Fork**, to create a repository under your own GitHub account. The repository must be public so that the instructor can open it.
2. Clone your repository, or open it in GitHub Codespaces, Visual Studio 2022, Replit, or a campus lab machine.
3. Write your program in `main.cpp`. The starter file compiles as written. Add your name in the comment at the top and develop your program in that file.
4. Compile and run your program:

```bash
g++ -std=c++17 -Wall -Wextra -o final main.cpp && ./final
```

To compile and run the in-class example:

```bash
g++ -std=c++17 -Wall -Wextra -o battle-demo battle-demo.cpp && ./battle-demo
```

In Visual Studio on Windows, open the `.cpp` file and use **Local Windows Debugger**.

## Example Program

`battle-demo.cpp` is an in-class example. Compile and run it, and be prepared to explain how it uses a variable, a conditional, a pointer, a reference, a struct, `cout`, and input. Submit your own program, written in `main.cpp`.

## README Write-Up

In this README, add a short explanation written in your own words. State what your program does, which course topics it uses, and paste a sample run from a session you actually completed.

The sample session below is only an illustration of format. Your program will differ.

```
Name: Ada Lee
Score: 91.5
Name: Ben
Score: 78
Name: Cy
Score: 64.25

Name      Score
Ada Lee    91.5
Ben        78.0
Cy         64.2
Wrote report.txt
```

Example write-up:

```
This program reads three names and scores, prints a table that lines up, and writes the same table to a file. setw and left/right set the columns. A struct holds each row. A pointer is used to update a count. I used getline so a name can have a space.
```
real session:
```
=== Mini Bank ===

1  Show accounts
2  Open account
3  Deposit
4  Withdraw
5  Transfer
6  Show history
Q  Save statement and quit
Choice: 1

ID    Owner                  Balance
------------------------------------
A101  Maya Ortiz             1250.00
A102  Jordan Kim              400.50
------------------------------------
Total held                   1650.50

1  Show accounts
2  Open account
3  Deposit
4  Withdraw
5  Transfer
6  Show history
Q  Save statement and quit
Choice: 2

Owner name: ada lee
Opening deposit: $50
Opened A103 for ada lee.

1  Show accounts
2  Open account
3  Deposit
4  Withdraw
5  Transfer
6  Show history
Q  Save statement and quit
Choice: 3

Account ID: a101
Deposit amount: $25.5
New balance for A101: $1275.50

1  Show accounts
2  Open account
3  Deposit
4  Withdraw
5  Transfer
6  Show history
Q  Save statement and quit
Choice: 4

Account ID: a102
Withdraw amount: $999
Insufficient funds in A102.

1  Show accounts
2  Open account
3  Deposit
4  Withdraw
5  Transfer
6  Show history
Q  Save statement and quit
Choice: 5

From account ID: a101
To account ID: a103
Transfer amount: $200
Moved $200.00 from A101 to A103.

1  Show accounts
2  Open account
3  Deposit
4  Withdraw
5  Transfer
6  Show history
Q  Save statement and quit
Choice: 3

Account ID: a102
Deposit amount: $abc
Enter an amount from 0.01 to 10000.00.
Deposit amount: $10
New balance for A102: $410.50

1  Show accounts
2  Open account
3  Deposit
4  Withdraw
5  Transfer
6  Show history
Q  Save statement and quit
Choice: 6

  #  ID    Type                Amount     Balance
-------------------------------------------------
  1  A103  Open                 50.00       50.00
  2  A101  Deposit              25.50     1275.50
  3  A101  Transfer out        200.00     1075.50
  4  A103  Transfer in         200.00      250.00
  5  A102  Deposit              10.00      410.50

1  Show accounts
2  Open account
3  Deposit
4  Withdraw
5  Transfer
6  Show history
Q  Save statement and quit
Choice: q


ID    Owner                  Balance
------------------------------------
A101  Maya Ortiz             1075.50
A102  Jordan Kim              410.50
A103  ada lee                 250.00
------------------------------------
Total held                   1736.00
Wrote statement.txt
```
Real write up
```
This program is a Mini Bank. It starts with two accounts and shows a menu where you can open an account to deposit, withdraw, transfer, and see history. A struct holds each account and transaction and they are stored in arrays. findAccount returns a pointer to the account you type in and deposit and withdraw take a reference so they change the real balance instead of a copy. I used getline for all input so names can have spaces, and cctype to check amounts and make "a101" match "A101". setw with left and right lines up the tables, and fstream saves a statement to statement.txt when you quit. I stored money as cents in an int so the math is always exact.
```
## Demo Video

Record a short video in which you show your editor or Codespaces, scroll through your source code, and run the program. Host the video on Google Drive or YouTube, and set the sharing permissions so that the instructor can view it. Paste the link in the space below.

**Demo video link:** https://drive.google.com/file/d/1CXKtRLv6acZIFbZkt6liqJyUQvm7xOef/view?usp=sharing 

## Submission

Submit two links in the Canvas Week 16 assignment titled **Final**: the URL of your GitHub repository, and the link to your demo video. The assignment is due Monday, December 14, 2026, at 11:59 PM Pacific Time. No submission is required in Week 15 for this project. Weekly discussions follow their usual schedule and are not part of this Canvas assignment.

## Grading

The final is worth 300 points: 150 points for the code and 150 points for the video.

| Criterion | Points |
|-----------|-------:|
| Code that meets the requirements | 150 |
| Video explanation | 150 |

A missing program, video, or repository earns a score of 0. A video with no audio is capped at 60 of the 150 video points. Late work loses 10 percent per day.

## Academic Integrity

You may use artificial intelligence tools as a study aid. The program and the written explanation must be your own work. Work that you cannot explain will receive a zero.
