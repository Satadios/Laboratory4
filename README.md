# Visualisation of the array sorting process

### by Satadios

## The essence of the project


This project is a visualisation of the sorting process. It was carried out as a laboratory assignment at Tomsk State University as part of the ‘Software Engineering’ programme.

## The sort order list is suggested for visualisation


Below are all the sorting functions implemented in the project:
1. Bubble Sort
2. Selection Sort

## Programme features

1. Selecting a sort order
2. Array fill type
3. Range of values in an array
4. Sorting speed
5. Start/Pause/Reset sort order

## Demonstration 

This is what the programme looks like when it is launched and carrying out the sort 

<img width="1868" height="987" alt="20261217_160301" src="https://github.com/user-attachments/assets/ef6e20de-f1be-4bba-87df-b9b6bd25355e" />

Displaying data directly whilst sorting

<img width="1872" height="993" alt="20261217_161222" src="https://github.com/user-attachments/assets/bb24f7a2-994c-4f9b-a4a2-1daa9fd880fc" />

<img width="1868" height="988" alt="20261217_161244" src="https://github.com/user-attachments/assets/acdbaddf-324a-4c23-9c63-2b9489630f26" />

## Requirements

- C++17 compiler
- Qt <version>
- Qt Creator

## Build and run

1. Clone the repository: `git clone https://github.com/Satadios/Laboratory4`
2. Open `<project file: CMakeLists.txt or .pro>` in Qt Creator.
3. Select a kit, then press **Run** (Ctrl+R).

## Statistics

The programme shows the number of comparisons, swaps and elements.

## Algorithm complexity

| Algorithm      | Best                              | Average | Worst | Memory |
|----------------|-----------------------------------|---------|-------|--------|
| Bubble Sort    | O(n) with early exit, else O(n²)  | O(n²)   | O(n²) | O(1)   |
| Selection Sort | O(n²)                             | O(n²)   | O(n²) | O(1)   |