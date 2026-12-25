# Simple Banking System: Queue Data Structure (DSA Mini Project)

A C++ program that uses a queue to serve bank customers in First In, First Out (FIFO) order: the first customer added is the first one served.

## Features

- Add a customer with an ID and name (enqueue)
- Serve the customer at the front (dequeue)
- Display everyone waiting
- Clear messages when the queue is empty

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

## Web page

`index.html` is a separate demo that shows a queue of insurance clients in a table. Open it in a browser. New clients join the end, but its Remove button can take out any client, not only the first. It does not connect to the C++ program.

## Files

| File | Contents |
|---|---|
| `dsa_project.cpp` | the queue and its menu |
| `index.html`, `script.js` | the web page |

## Limits and ideas

- Nothing is saved when the program or page closes. File handling would fix that.
- Menu choices and IDs must be numbers. Typing letters makes the program repeat its menu until you stop it with Ctrl+C.
- Names can have up to 99 characters.
- The C++ STL `queue` could replace the hand-written linked list.
