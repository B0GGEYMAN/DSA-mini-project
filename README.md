# Simple Banking System: Queue Data Structure (DSA Mini Project)

A C++ program that uses a queue to serve bank customers in First In, First Out (FIFO) order: the first customer added is the first one served.

## Features

- Add a customer with an ID and name (enqueue)
- Serve the customer at the front (dequeue)
- Display everyone waiting
- Clear messages when the queue is empty or an answer is not valid

The queue is a linked list. Memory is allocated for each new customer and freed when they are served or the program exits.

| Operation | Time |
|---|---|
| Add a customer | O(1) |
| Serve a customer | O(1) |
| Display the queue | O(n) |

## Run it

You need a C++ compiler such as g++.

```bash
g++ -o bank dsa_project.cpp
./bank                # Windows: bank.exe
```

```
Simple Banking System:
1. Add Customer
2. Serve Customer
3. Display Queue
4. Exit
Enter your choice:
```

The program reads one whole line for each answer, so letters, blank lines and very long lines cannot confuse the next question. Ctrl+D (end of input) also exits.

## Test it

On Linux or WSL:

```bash
bash tests/run_tests.sh
```

The script builds the program with warnings treated as errors, types answers into it and compares what it prints. GitHub runs it on every push to `main` and on pull requests, with checks for memory errors switched on.

## Web page

`index.html` is a separate demo that shows a queue of insurance clients in a table. Open it in a browser. New clients join the end and **Serve Next Client** takes the first one. **Leave Queue** is for a client who goes away without being served, so it works on any row. The page does not connect to the C++ program and has no automated tests.

## Files

| File | Contents |
|---|---|
| `dsa_project.cpp` | the queue and its menu |
| `index.html`, `script.js` | the web page |
| `tests/run_tests.sh` | tests for the C++ program |
| `.github/workflows/tests.yml` | runs the tests on GitHub |

## Limits and ideas

- Nothing is saved when the program or page closes. File handling would fix that.
- IDs must be whole numbers from 1 to 999999999. The program does not check whether an ID is already in the queue.
- Names are cut to 99 bytes: 99 English letters, or about 33 in Hindi.
- On the web page, a policy that starts on 29 February matures on 1 March, because the year 10 years later has no 29 February.
- The C++ STL `queue` could replace the hand-written linked list.
