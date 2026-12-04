# Enhancement Two: Algorithms and Data Structures

## Artifact Description and Background
The artifact selected for this enhancement is the ABCU Advising Assistance Program, a C++ course-planning application originally developed in December 2025 for CS 300: Data Structures and Algorithms. Its original design used a binary search tree (BST) to store course records, display courses in alphanumeric order, and look up individual courses and their prerequisites. I selected this artifact because it provides a practical starting point for demonstrating how data structure choices and algorithm design can improve an existing program.


# Rationale for Inclusion and Description of Enhancements
I chose the Course Planner for my ePortfolio because it demonstrates my ability to extend an existing data structure rather than simply rebuild an application. The original BST supported searching and sorted course display, but alphabetical ordering alone did not establish an academically valid sequence: a course could appear before a prerequisite.
To address this limitation, I added a traversal helper that collects records from the BST into a vector and implemented a directed graph of prerequisite relationships. Each prerequisite points to the course that depends on it. The new menu option uses Kahn's topological sorting algorithm, with a priority queue for consistent ordering among courses that are currently eligible.
I also added checks that stop the algorithm when prerequisites are missing or when a circular dependency prevents a valid ordering. Finally, I corrected the tree-reset approach by adding a `Clear()` method that releases existing nodes before new data is loaded.


## Course Outcomes and Evidence of Progress
This enhancement primarily supports the computer science outcome of designing and evaluating computing solutions using algorithmic principles, appropriate data structures, and consideration of design trade-offs.
I preserved the BST for existing search and alphabetical-list features while introducing a graph for dependency reasoning, because the two structures solve different problems. The graph and topological sort make the course-ordering feature more useful than a simple sorted listing.
The work also supports the outcome of using appropriate computing techniques and tools to implement a practical solution, as well as professional technical communication through descriptive output and this narrative. My outcome-coverage focus remains on algorithms and data structures; I am not claiming that this enhancement, by itself, demonstrates full competency in every program outcome.


## Development Process, Testing, and Reflection
The enhancement process strengthened my understanding of how changes in one part of a program affect other parts. I first prepared a separate enhanced C++ file so the original CS 300 artifact would remain available for comparison.
Setting up a local C++ compiler in Visual Studio Code was an initial challenge. I installed MSYS2/GCC, configured the compiler path, and corrected missing header declarations before the existing application compiled.
I then added the BST collection functions, implemented the graph algorithm, connected it to a new menu option, and tested its behavior.
A test file with five courses produced a prerequisite-first order, including placing CS400 after both CS300 and MAT100. Another test correctly reported a circular dependency, and a third reported the missing CS999 prerequisite and declined to generate a complete order.
These tests provided evidence that the new feature handles both normal and invalid input scenarios. The most valuable lesson was that algorithm correctness includes identifying when a valid answer cannot be produced, not just generating output for ideal data.


## Instructor Feedback and Final Reflection
Instructor feedback confirmed that the graph-based dependency analysis and implementation of Kahn's Algorithm meaningfully expanded the original course-planning application. The feedback also recognized the use of directed graphs, in-degree tracking, priority queues, cycle detection, and improved BST memory management.
Based on this feedback, I retained the implemented enhancements for my final ePortfolio. The positive evaluation reinforced the importance of selecting appropriate data structures, validating input, managing memory responsibly, and providing reliable solutions to practical computing problems.
