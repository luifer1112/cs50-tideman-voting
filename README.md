# cs50-tideman-voting

# Tideman Voting System (Ranked-Choice Electoral Algorithm)

## Description
This repository features a robust command-line implementation of the Tideman (or Ranked-Pairs) voting system, developed as part of Harvard University's CS50x curriculum. Unlike simple plurality or traditional runoff voting, Tideman is a ranked-choice voting system that guarantees the selection of the Condorcet winner—the candidate who would defeat every other candidate in a head-to-head matchup—provided one exists.

The core challenge of this project lies in graph theory and cycle detection. The algorithm structures voter preferences, pairs candidates head-to-head, sorts them by margin of victory, and locks them into a directed graph. It uses a recursive DFS (Depth-First Search) algorithm to detect and prevent cycles, ensuring the final graph remains an acyclic tournament with a single, clear source (the winner).

## Core Logic & Implementation Details
* **Preferences Matrix:** Populated a 2D matrix (`preferences[i][j]`) to keep track of how many voters prefer candidate `i` over candidate `j`.
* **Head-to-Head Pairings:** Computed an array of pairs, tracking structural margins of victory dynamically.
* **Algorithmic Sorting:** Utilized sorting mechanisms to arrange pairs in descending order based on the strength of victory.
* **Cycle Detection (DFS Algorithm):** Designed a recursive logic-checking function to audit the graph before locking edges. If a potential link creates a closed structural cycle, the edge is skipped to maintain strict acyclicity.
* **Source Resolution:** Evaluated the final adjacency matrix to locate the candidate node with zero in-degrees (the ultimate winner).

## Tech Stack
* **Language:** C
* **Concepts:** Custom Data Structures, Memory Optimization, Matrix Manipulation, Graph Theory, Recursive Depth-First Search (DFS).
