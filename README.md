# Memory Allocator Simulator

## Overview

This project simulates a heap memory allocator in C using singly linked lists. It demonstrates dynamic memory management by implementing First Fit and Best Fit allocation strategies, block splitting, and free block merging (coalescing).

## Features

- First Fit allocation
- Best Fit allocation
- Dynamic memory allocation and deallocation
- Block splitting during allocation
- Free block coalescing
- Heap block visualization
- Menu-driven interface

## Technologies Used

- C
- GCC
- Linked Lists
- Dynamic Memory Allocation

## How to Run

1. Navigate to the `src` directory.

2. Compile:

```bash
gcc memory_allocator.c -o memory_allocator
```

3. Run:

```bash
./memory_allocator
```

## Project Structure

```
memory-allocator-simulator/
├── README.md
├── screenshots/
└── src/
    └── memory_allocator.c
```

## Future Improvements

- Add Worst Fit allocation.
- Display heap usage statistics.
- Support allocation IDs.
- Improve visualization of memory blocks.