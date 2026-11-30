Smart Campus Navigation and Facility Analytics System
Project 2 - Final Submission
Team: Bruno Palacios Busnelli, Donovan Ellis, Kristian Muteba
------------------------------------------------------------
1. PURPOSE
------------------------------------------------------------
This program manages campus information by loading data from four text files: 
buildings, connections, facilities, and departments. 

Users can explore campus buildings through a graph with Breadth-First Search (BFS) and 
manage the department hierarchy using a general tree. Facilities can be searched by 
ID using a custom hash table. Users can also search for facilities by name and category
and find the shortest path between two buildings. The program also provides a facility 
category report and a graph connectivity report.

------------------------------------------------------------
2. BUILD
------------------------------------------------------------
From the project root:

    g++ -std=c++17 -Wall -Iinclude src/*.cpp -o campus

The program was compiled and tested on the UNT CSE CELL environment.
------------------------------------------------------------
3. RUN
------------------------------------------------------------
Default (uses data/):

    ./campus

With a custom data directory:

    ./campus testdata/collision

Run the program from the project root so it can locate the
data directory.
------------------------------------------------------------
4. MODULE OVERVIEW
------------------------------------------------------------
main.cpp           - Loads the four data files and runs the menu with 17 options.
Utils              - Provides helper functions for trimming, converting to uppercase, and splitting strings.
Facility           - Stores facility information such as ID, name, building, and category.
HashTable          - Stores and searches facilities by ID using separate chaining.
FacilityDatabase   - Manages facility searches by ID, name, and category, and generates the category report.
CampusGraph        - Manages building connections, performs BFS, finds the shortest path, and generates the connectivity report.
DepartmentNode     - Represents a department node in the general tree.
DepartmentTree     - Loads departments.txt, adds and searches departments, displays the hierarchy, and performs tree traversals.
------------------------------------------------------------
5. HASH TABLE
------------------------------------------------------------
Facility IDs are converted to uppercase before hashing.
The formula hash = (hash * 31 + c) % capacity is applied to each character.
The default capacity is 11, defined in DEFAULT_CAPACITY.
Collisions are handled using separate chaining.
------------------------------------------------------------
6. GRAPH REPRESENTATION
------------------------------------------------------------
The graph uses an adjacency list represented by a vector of buildings,
where each building has a vector of its neighbors' indices.
The graph is undirected, so each connection is stored in both buildings
but counted only once.
Neighbors are kept in insertion order without sorting.
------------------------------------------------------------
7. DIRECTORY LAYOUT
------------------------------------------------------------
include/              Header files (.h)
src/                  Source files (.cpp), including main.cpp
data/                 The four provided input files
testdata/collision/   Our test data that produces a hash collision
                      and a duplicate facility ID
testdata/graph_tie/   Tests shortest path ties, highest-degree
                      ties, and isolated buildings
testdata/graph_empty/ Tests connectivity reporting with no
                      buildings or connections
tests/                Standalone unit test programs
README.txt            This file
CONTRIBUTIONS.txt     Team member contributions
design_document.txt   Design decisions
test_results.txt      Recorded test cases and results
