# Propositional Logic Converter

This is a C++ command-line tool for parsing, analyzing, and converting propositional logic formulas. It can build a parse tree from an infix formula, evaluate its truth value, generate a full truth table, and convert the formula into its equivalent Conjunctive Normal Form (CNF).

## Features

* **Infix Parsing:** Parses fully parenthesized infix formulas.
* **Prefix Conversion:** Converts infix formulas to prefix (Polish) notation.
* **Parse Tree:** Builds an internal binary parse tree to represent the formula.
* **Formula Evaluation:** Evaluates the formula's truth value for a specific user-provided assignment.
* **Truth Table Generation:** Generates and prints a complete truth table for all possible variable assignments.
* **CNF Conversion:** Implements a full conversion pipeline to Conjunctive Normal Form (CNF), including:
    * Implication elimination (`impl_free`)
    * Conversion to Negation Normal Form (NNF)
    * Distribution of OR over AND
    * Simplification (Idempotent and Absorption laws)
* **CNF Validation:** Validates the final CNF and its individual clauses to check if they are tautologies.
* **DIMACS Input:** Supports loading formulas directly from standard DIMACS `.cnf` files.

## Getting Started

### Prerequisites

* A C++ compiler (like g++ or clang) that supports C++17 or later.

### Compilation

To compile the program, navigate to the directory containing `logic.cpp` and run the following command:

```bash
g++ -std=c++17 logic.cpp -o logic.exe