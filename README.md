# CS 300: Analysis and Design (Data Structures and Algorithms)

## Repository Contents
- **CS300_Project_One_Pseudocode_and_Runtime_Analysis.docx**: Analysis of run-time complexity (Big-O) and memory efficiency across vectors, linked lists, hash tables, and binary search trees.
- **ProjectTwo.cpp**: Working C++ program implementing an Advising Assistance system for ABCU that loads course data, sorts courses alphanumerically using a binary search tree, and prints course details and prerequisites.

---

## Course Reflection

### What was the problem you were solving in the projects for this course?
In the projects for this course, the primary problem was designing and implementing efficient software solutions to manage, store, search, and sort academic course data for the ABCU Computer Science advising program. The system required reading external course information from a delimited text file, validating course data integrity (such as identifying prerequisites), and presenting an interactive console menu allowing academic advisors to load data, view all courses in alphanumeric order, and quickly search for individual course details.

### How did you approach the problem? Consider why data structures are important to understand.
I approached the problem by first evaluating the core operational requirements—specifically frequent searches, sequential ordered output, and dynamic insertion—against various candidate data structures (vectors, singly linked lists, hash tables, and binary search trees). Understanding data structures is vital because each structure exhibits distinct trade-offs in time complexity ($O(1)$, $O(\log N)$, $O(N)$) and memory consumption. By selecting an appropriate data structure (such as a Binary Search Tree for Project Two), I was able to guarantee natural sorted alphanumeric output through in-order traversal while maintaining average $O(\log N)$ search time for course inquiries.

### How did you overcome any roadblocks you encountered while going through the activities or project?
A key roadblock I encountered involved accurately parsing delimited input lines where courses had a variable number of prerequisites, as well as handling edge cases such as missing files or formatting inconsistencies. I overcame these challenges by breaking string parsing into distinct tokenization steps, validating prerequisite relationships against existing course records, and utilizing systematic debugging to verify pointer manipulation and tree insertion logic. Thoroughly tracing test cases before running the full program helped prevent segmentation faults and logic errors.

### How has your work on this project expanded your approach to designing software and developing programs?
Working through these projects expanded my design methodology by instilling an algorithmic analysis-first mindset. Rather than immediately coding a brute-force solution, I now start by drafting pseudocode, identifying boundary conditions, and formally calculating Big-O time and space complexity. This deliberate planning phase ensures that software architecture decisions are mathematically grounded and built to scale efficiently as data sets grow.

### How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?
This project reinforced the importance of modular architecture, clean coding conventions, and clear encapsulation. By separating data models (structs/classes), core business logic (tree operations), and user interface interactions into distinct functions, the codebase becomes significantly easier to maintain, test, and adapt. Adhering to consistent naming conventions, adding clear inline documentation, and properly managing dynamic memory allocation ensures that future developers can readily understand, enhance, or extend the system.
