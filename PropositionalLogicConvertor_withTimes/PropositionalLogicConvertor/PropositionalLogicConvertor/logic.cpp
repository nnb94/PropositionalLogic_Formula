/**
 * @mainpage Propositional Logic Converter Documentation
 *
 * @section intro_sec Introduction
 *
 * Welcome to the documentation for the Propositional Logic Converter.
 * This tool parses, manipulates, and evaluates propositional logic formulas from the command line.
 * You can explore the full documentation for all files, classes, and functions using the navigation bar above.
 *
 * @section usage_sec How to Use
 *
 * @subsection compile_sec Compilation
 * To compile the program, use a C++ compiler like g++. Make sure to use a modern C++ standard (e.g., C++11 or later) as the code includes headers like `<bits/stdc++.h>`.
 * @code{.sh}
 * g++ logic.cpp -o logic.exe
 * @endcode
 *
 * @subsection run_sec Running the Program
 * Run the compiled executable from your terminal:
 * @code{.sh}
 * ./logic.exe
 * @endcode
 *
 * @subsection input_sec Providing Input
 * The program will first ask you to choose an input mode:
 * 1.  **Manual Input:** Select `1` to type in your own fully parenthesized infix formula.
 * - **Example:** `( ( p > q ) * p )`
 * - **Operators:** `+` (OR), `*` (AND), `~` (NOT), `>` (IMPLIES).
 * - **Atoms:** Variable names (e.g., `p`, `q`, `my_var`).
 * 2.  **Load from .cnf file:** Select `2` to provide the filename of a file in DIMACS CNF format. The program will parse this file into a single logic formula.
 *
 * The program will then execute all tasks (Infix to Prefix, Tree construction, Evaluation, CNF conversion, etc.) based on your input.
 *
 * @section authors_sec Authors
 *
 * - Vedansh Raj Jadoun 2023B3A71347H
 * - Satvik Sharma 2023B3A71081H
 * - Nirvan Nilav Bhagabati 2023B3A71078H
 */

/**
 * @file logic.cpp
 * @brief A command-line tool for parsing, manipulating, and evaluating propositional logic formulas.
 * @details This program can parse fully parenthesized infix formulas or formulas from DIMACS CNF files.
 * It provides functionality to convert formulas between different representations (infix, prefix, parse tree),
 * evaluate their truth values, generate truth tables, and convert them to Conjunctive Normal Form (CNF).
 */

#include <bits/stdc++.h>
using namespace std;


static size_t alloc_count = 0;
static size_t free_count = 0;
static size_t total_bytes_allocated = 0;

void* operator new(size_t sz) {
    ++alloc_count;
    total_bytes_allocated += sz;
    return malloc(sz);
}

void operator delete(void* ptr) noexcept {
    if (ptr) ++free_count;
    free(ptr);
}

// Forward declaration for the Node struct
struct Node;

/**
 * @defgroup Utilities Core Data Structures and Utilities
 * @brief Fundamental components and helper functions used across all tasks.
 */

/**
 * @defgroup Task1 Task 1: Infix to Prefix Conversion
 * @brief Functions for Task 1: Converting an infix formula to prefix notation.
 */

/**
 * @defgroup Task2 Task 2: Prefix to Parse Tree
 * @brief Functions for Task 2: Building a parse tree from a prefix formula.
 */

/**
 * @defgroup Task3 Task 3: Tree to Infix Conversion
 * @brief Functions for Task 3: Reconstructing an infix formula from a parse tree.
 */

/**
 * @defgroup Task4 Task 4: Tree Height Calculation
 * @brief Functions for Task 4: Calculating the height of the parse tree.
 */

/**
 * @defgroup Task5 Task 5: Formula Evaluation and Truth Table
 * @brief Functions for Task 5: Evaluating formulas and generating truth tables.
 */

/**
 * @defgroup Task6 Task 6: CNF Conversion
 * @brief Functions for Task 6: Converting a formula to Conjunctive Normal Form.
 */

/**
 * @defgroup Task7 Task 7: CNF Validation
 * @brief Functions for Task 7: Validating CNF formulas and their clauses.
 */

/**
 * @ingroup Utilities
 * @brief Parses a DIMACS CNF file and returns a fully parenthesized infix formula.
 * @details This function provides an alternative input method by reading a standard DIMACS CNF file format.
 * It translates the clauses into a single, large infix formula that the rest of the program can process.
 * @param filename The path to the .cnf file.
 * @return A string containing the fully parenthesized infix formula, or an empty string on error.
 */
string parse_cnf_file(const string &filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cerr << "Error: could not open file " << filename << endl;
        return "";
    }

    string line;
    int numVars = 0, numClauses = 0;
    vector<string> clauses;

    while (getline(fin, line)) {
        if (line.empty() || line[0] == 'c') continue; // skip empty lines and comments
        if (line[0] == 'p') {
            // header: p cnf numVars numClauses
            stringstream ss(line);
            string tmp;
            ss >> tmp >> tmp >> numVars >> numClauses;
            continue;
        }

        // Parse clause
        stringstream ss(line);
        int lit;
        vector<string> literals;
        while (ss >> lit && lit != 0) {
            int var = abs(lit);
            string atom = "X" + to_string(var);
            if (lit < 0) {
                literals.push_back("( ~ " + atom + " )");
            } else {
                literals.push_back(atom);
            }
        }

        // Build fully parenthesized OR for this clause
        string clause;
        if (!literals.empty()) {
            clause = literals[0];
            for (size_t i = 1; i < literals.size(); i++) {
                clause = "( " + clause + " + " + literals[i] + " )";
            }
        }
        if (!clause.empty()) clauses.push_back(clause);
    }

    // Combine clauses with AND (*)
    string formula;
    if (!clauses.empty()) {
        formula = clauses[0];
        for (size_t i = 1; i < clauses.size(); i++) {
            formula = "( " + formula + " * " + clauses[i] + " )";
        }
    }

    return formula;
}

/**
 * @ingroup Utilities
 * @brief Represents a node in the propositional logic parse tree.
 * @details This struct is the core data structure. Each node can be an operator (`+`, `*`, `~`, `>`), or an atomic variable.
 */
struct Node {
    string val;   ///< The value of the node (operator or variable).
    Node* left;   ///< Pointer to the left child.
    Node* right;  ///< Pointer to the right child.

    /**
     * @brief Construct a new Node object.
     * @param v The value for the node.
     */
    Node(string v) : val(v), left(nullptr), right(nullptr) {}
};

/**
 * @ingroup Utilities
 * @brief Skips whitespace characters in a string.
 * @param s The input string.
 * @param i A reference to the current index in the string, which will be advanced past whitespace.
 */
void skip_ws(const string &s, size_t &i) {
    while (i < s.size() && isspace((unsigned char)s[i])) ++i;
}

/**
 * @ingroup Utilities
 * @brief Parses an atomic variable from a string.
 * @param s The input string.
 * @param i A reference to the current index in the string.
 * @return The parsed atom (variable name).
 */
string parse_atom(const string &s, size_t &i) {
    skip_ws(s, i);
    string a;
    while (i < s.size() && (isalnum((unsigned char)s[i]) || s[i] == '_')) {
        a.push_back(s[i++]);
    }
    skip_ws(s, i);
    return a;
}

/**
 * @ingroup Task1
 * @brief Recursively converts a fully parenthesized infix formula to prefix notation.
 * @param s The infix formula string.
 * @param i A reference to the current position in the string.
 * @return The prefix representation of the subformula.
 */
string infix_to_prefix_rec(const string &s, size_t &i) {
    skip_ws(s, i);
    if (i >= s.size()) return "";

    if (s[i] == '~') { // Unary operator
        ++i;
        string operand = infix_to_prefix_rec(s, i);
        return "~ " + operand;
    }

    if (s[i] == '(') { // Binary expression
        ++i;
        string left = infix_to_prefix_rec(s, i);
        skip_ws(s, i);
        string op;
        if (i < s.size() && (s[i] == '+' || s[i] == '*' || s[i] == '>')) {
            op.push_back(s[i++]);
        }
        string right = infix_to_prefix_rec(s, i);
        skip_ws(s, i);
        if (i < s.size() && s[i] == ')') ++i;
        return op + " " + left + " " + right;
    }

    return parse_atom(s, i); // Atom
}

/**
 * @ingroup Task1
 * @brief Main function for Task 1. Converts an infix formula to prefix notation.
 * @param infix The infix formula string.
 * @return The corresponding prefix formula string.
 */
string infix_to_prefix(const string &infix) {
    size_t idx = 0;
    return infix_to_prefix_rec(infix, idx);
}


/**
 * @ingroup Task2
 * @brief Recursively builds a parse tree from a tokenized prefix formula.
 * @param tokens A vector of tokens from the prefix formula.
 * @param pos A reference to the current position in the token vector.
 * @return A pointer to the root of the constructed subtree.
 */
Node* build_tree_from_prefix(vector<string> &tokens, int &pos) {
    if (pos >= (int)tokens.size()) return nullptr;

    string tok = tokens[pos++];
    Node* node = new Node(tok);

    if (tok == "~") { // Unary operator uses right child
        node->right = build_tree_from_prefix(tokens, pos);
    } else if (tok == "+" || tok == "*" || tok == ">") { // Binary operator
        node->left = build_tree_from_prefix(tokens, pos);
        node->right = build_tree_from_prefix(tokens, pos);
    }

    return node;
}

/**
 * @ingroup Task2
 * @brief Main function for Task 2. Converts a prefix formula string into a parse tree.
 * @param prefix The prefix formula string.
 * @return A pointer to the root of the parse tree.
 */
Node* prefix_to_tree(const string &prefix) {
    stringstream ss(prefix);
    vector<string> tokens;
    string t;
    while (ss >> t) tokens.push_back(t);
    int pos = 0;
    return build_tree_from_prefix(tokens, pos);
}

/**
 * @ingroup Task3
 * @brief Main function for Task 3. Performs an in-order traversal to reconstruct the infix formula.
 * @details This traversal is used to verify the correctness of the parse tree structure.
 * @param root The root of the tree to traverse.
 * @return The fully parenthesized infix formula string.
 */
string inorder(Node* root) {
    if (!root) return "";
    if (root->val == "~") {
        return "( ~ " + inorder(root->right) + " )";
    }
    if (root->val == "+" || root->val == "*" || root->val == ">") {
        return "( " + inorder(root->left) + " " + root->val + " " + inorder(root->right) + " )";
    }
    return root->val; // Atom
}

/**
 * @ingroup Task4
 * @brief Main function for Task 4. Calculates the height of the parse tree.
 * @param root The root of the tree.
 * @return The height of the tree.
 */
int height(Node* root) {
    if (!root) return 0;
    return 1 + max(height(root->left), height(root->right));
}

/**
 * @ingroup Utilities
 * @brief Creates a deep copy of a parse tree.
 * @details This is crucial for non-destructive transformations, like the CNF conversion,
 * allowing the original tree to be preserved.
 * @param root The root of the tree to copy.
 * @return A pointer to the root of the new, copied tree.
 */
Node* copy_tree(Node* root) {
    if (!root) return nullptr;
    Node* new_node = new Node(root->val);
    new_node->left = copy_tree(root->left);
    new_node->right = copy_tree(root->right);
    return new_node;
}

/**
 * @ingroup Task5
 * @brief Evaluates the truth value of a formula represented by a parse tree for a given assignment.
 * @param node The root of the formula's parse tree.
 * @param assignment A map from variable names to their boolean truth values.
 * @return `true` if the formula evaluates to true, `false` otherwise.
 */
bool evaluate(Node* node, map<string, bool>& assignment) {
    if (!node) return false;
    if (node->val == "~") {
        return !evaluate(node->right, assignment);
    } else if (node->val == "+") {
        return evaluate(node->left, assignment) || evaluate(node->right, assignment);
    } else if (node->val == "*") {
        return evaluate(node->left, assignment) && evaluate(node->right, assignment);
    } else if (node->val == ">") {
        // A > B is equivalent to (!A) || B
        return (!evaluate(node->left, assignment)) || evaluate(node->right, assignment);
    } else {
        return assignment[node->val];
    }
}

/**
 * @ingroup Utilities
 * @brief Collects all unique variable names from a formula tree.
 * @param node The root of the formula's parse tree.
 * @param variables A reference to a set where the variable names will be stored.
 */
void collect_vars(Node* node, set<string>& variables) {
    if (!node) return;
    if (node->val == "~" || node->val == "+" || node->val == "*" || node->val == ">") {
        collect_vars(node->left, variables);
        collect_vars(node->right, variables);
    } else {
        variables.insert(node->val);
    }
}

/**
 * @ingroup Task5
 * @brief Prints the complete truth table for a given formula.
 * @details Iterates through all 2^n possible truth assignments and prints the result for each.
 * @param root The root of the formula's parse tree.
 */
void print_truth_table(Node* root) {
    set<string> variables;
    collect_vars(root, variables);
    vector<string> var_list(variables.begin(), variables.end());
    int n = var_list.size();

    // Print header
    for (const string& var : var_list) cout << var << "\t";
    cout << "|\tResult\n";
    cout << string(var_list.size() * 8 + 10, '-') << "\n";

    // Iterate over all 2^n possible assignments
    for (int mask = 0; mask < (1 << n); ++mask) {
        map<string, bool> assignment;
        for (int i = 0; i < n; ++i) {
            assignment[var_list[i]] = (mask >> i) & 1;
            cout << assignment[var_list[i]] << "\t";
        }
        bool result = evaluate(root, assignment);
        cout << "|\t" << result << "\n";
    }
}


/**
 * @ingroup Task6
 * @brief Step 1 of CNF Conversion: Removes implications from the formula.
 * @details Replaces every subformula `A > B` with its equivalent `~A + B`.
 * @param root The root of the parse tree.
 * @return A new parse tree with implications removed.
 */
Node* impl_free(Node* root) {
    if (!root) return nullptr;

    if (root->val == ">") {
        // A > B  is equivalent to  ~A + B
        Node* left = impl_free(root->left);
        Node* right = impl_free(root->right);
        
        Node* new_root = new Node("+");
        new_root->left = new Node("~");
        new_root->left->right = left; // Unary operator uses right child
        new_root->right = right;
        return new_root;
    } else if (root->val == "~") {
        Node* new_root = new Node("~");
        new_root->right = impl_free(root->right);
        return new_root;
    } else if (root->val == "+" || root->val == "*") {
        Node* new_root = new Node(root->val);
        new_root->left = impl_free(root->left);
        new_root->right = impl_free(root->right);
        return new_root;
    } else {
        return new Node(root->val); // Atom
    }
}

/**
 * @ingroup Task6
 * @brief Step 2 of CNF Conversion: Converts the formula to Negation Normal Form (NNF).
 * @details Pushes negations inwards using De Morgan's laws and eliminates double negations.
 * @param root The root of the implication-free parse tree.
 * @return A new parse tree in NNF.
 */
Node* nnf(Node* root) {
    if (!root) return nullptr;

    if (root->val == "~") {
        Node* right = root->right;
        if (!right) return nullptr;
        
        if (right->val == "~") { // ~~A  is equivalent to  A
            return nnf(right->right);
        } else if (right->val == "+") { // ~(A + B)  is equivalent to  ~A * ~B
            Node* new_root = new Node("*");
            Node* left_neg = new Node("~");
            left_neg->right = right->left;
            Node* right_neg = new Node("~");
            right_neg->right = right->right;
            new_root->left = nnf(left_neg);
            new_root->right = nnf(right_neg);
            return new_root;
        } else if (right->val == "*") { // ~(A * B)  is equivalent to  ~A + ~B
            Node* new_root = new Node("+");
            Node* left_neg = new Node("~");
            left_neg->right = right->left;
            Node* right_neg = new Node("~");
            right_neg->right = right->right;
            new_root->left = nnf(left_neg);
            new_root->right = nnf(right_neg);
            return new_root;
        } else { // ~A where A is an atom
            Node* new_root = new Node("~");
            new_root->right = new Node(right->val);
            return new_root;
        }
    } else if (root->val == "+" || root->val == "*") {
        Node* new_root = new Node(root->val);
        new_root->left = nnf(root->left);
        new_root->right = nnf(root->right);
        return new_root;
    } else {
        return new Node(root->val); // Atom
    }
}

/**
 * @ingroup Task6
 * @brief Helper for Step 3 of CNF Conversion: Distributes disjunctions over conjunctions.
 * @details Implements the distributive law `A + (B * C)` becomes `(A + B) * (A + C)`.
 * @param eta1 The first disjunct.
 * @param eta2 The second disjunct.
 * @return The resulting tree after distribution.
 */
Node* distribute(Node* eta1, Node* eta2) {
    if (!eta1 || !eta2) return nullptr;

    // Case 1: η₁ is η₁₁ ∧ η₁₂ -> DISTR(η₁₁, η₂) ∧ DISTR(η₁₂, η₂)
    if (eta1->val == "*") {
        Node* new_root = new Node("*");
        new_root->left = distribute(eta1->left, copy_tree(eta2));
        new_root->right = distribute(eta1->right, copy_tree(eta2));
        return new_root;
    }
    // Case 2: η₂ is η₂₁ ∧ η₂₂ -> DISTR(η₁, η₂₁) ∧ DISTR(η₁, η₂₂)
    if (eta2->val == "*") {
        Node* new_root = new Node("*");
        new_root->left = distribute(copy_tree(eta1), eta2->left);
        new_root->right = distribute(copy_tree(eta1), eta2->right);
        return new_root;
    }
    // Case 3: Otherwise -> η₁ ∨ η₂
    Node* new_root = new Node("+");
    new_root->left = eta1;
    new_root->right = eta2;
    return new_root;
}

/**
 * @ingroup Task6
 * @brief Main function for Step 3 of CNF Conversion: Applies the distribution rule across an entire tree.
 * @param root The root of the NNF parse tree.
 * @return The resulting tree after distribution.
 */
Node* distribute_tree(Node* root) {
    if (!root) return nullptr;

    if (root->val == "+") {
        Node* left = distribute_tree(root->left);
        Node* right = distribute_tree(root->right);
        return distribute(left, right);
    } else if (root->val == "*") {
        Node* new_root = new Node("*");
        new_root->left = distribute_tree(root->left);
        new_root->right = distribute_tree(root->right);
        return new_root;
    } else {
        return copy_tree(root); // Literal
    }
}

/**
 * @ingroup Task6
 * @brief Helper to check if two nodes are equivalent literals.
 * @param n1 First node.
 * @param n2 Second node.
 * @return `true` if they represent the same literal, `false` otherwise.
 */
bool are_equivalent_literals(Node* n1, Node* n2) {
    if (!n1 || !n2) return false;
    
    // Both are atoms with same value
    if (n1->val != "~" && n2->val != "~" && n1->val != "+" && n1->val != "*" && 
        n2->val != "+" && n2->val != "*" && n1->val == n2->val) {
        return true;
    }
    
    // Both are negations of the same atom
    if (n1->val == "~" && n2->val == "~" && n1->right && n2->right &&
        n1->right->val == n2->right->val) {
        return true;
    }
    
    return false;
}

/**
 * @ingroup Task6
 * @brief Collects all literals from a clause (disjunction).
 * @param node The root of the clause.
 * @param literals A vector to store the collected literals.
 */
void collect_literals_from_clause(Node* node, vector<Node*>& literals) {
    if (!node) return;
    
    if (node->val == "+") {
        collect_literals_from_clause(node->left, literals);
        collect_literals_from_clause(node->right, literals);
    } else {
        // It's a literal (atom or negated atom)
        literals.push_back(node);
    }
}

/**
 * @ingroup Task6
 * @brief Builds a clause from a list of unique literals.
 * @param literals Vector of literal nodes.
 * @return A node representing the disjunction of all literals.
 */
Node* build_clause_from_literals(vector<Node*>& literals) {
    if (literals.empty()) return nullptr;
    if (literals.size() == 1) return copy_tree(literals[0]);
    
    Node* result = new Node("+");
    result->left = copy_tree(literals[0]);
    result->right = copy_tree(literals[1]);
    
    for (size_t i = 2; i < literals.size(); ++i) {
        Node* new_root = new Node("+");
        new_root->left = result;
        new_root->right = copy_tree(literals[i]);
        result = new_root;
    }
    
    return result;
}

/**
 * @ingroup Task6
 * @brief Simplifies a clause by removing duplicate literals.
 * @param clause The clause to simplify.
 * @return A simplified clause.
 */
Node* simplify_clause(Node* clause) {
    if (!clause) return nullptr;
    
    // Collect all literals from the clause
    vector<Node*> literals;
    collect_literals_from_clause(clause, literals);
    
    // Remove duplicates
    vector<Node*> unique_literals;
    for (Node* lit : literals) {
        bool is_duplicate = false;
        for (Node* unique_lit : unique_literals) {
            if (are_equivalent_literals(lit, unique_lit)) {
                is_duplicate = true;
                break;
            }
        }
        if (!is_duplicate) {
            unique_literals.push_back(lit);
        }
    }
    
    // Build a new clause from unique literals
    return build_clause_from_literals(unique_literals);
}

/**
 * @ingroup Task6
 * @brief Simplifies a CNF formula by removing duplicate literals in clauses.
 * @param root The root of the CNF formula.
 * @return A simplified CNF formula.
 */
Node* simplify_cnf(Node* root) {
    if (!root) return nullptr;
    
    if (root->val == "*") {
        // Recursively simplify both sides of conjunction
        Node* new_root = new Node("*");
        new_root->left = simplify_cnf(root->left);
        new_root->right = simplify_cnf(root->right);
        return new_root;
    } else if (root->val == "+") {
        // This is a clause, simplify it
        return simplify_clause(root);
    } else {
        // It's a literal, just copy it
        return copy_tree(root);
    }
}

/**
 * @ingroup Task6
 * @brief Checks if a literal appears in a clause.
 * @param literal The literal to search for.
 * @param clause The clause to search in.
 * @return `true` if the literal appears in the clause, `false` otherwise.
 */
bool literal_in_clause(Node* literal, Node* clause) {
    if (!literal || !clause) return false;
    
    if (are_equivalent_literals(literal, clause)) return true;
    
    if (clause->val == "+") {
        return literal_in_clause(literal, clause->left) || literal_in_clause(literal, clause->right);
    }
    
    return false;
}

/**
 * @ingroup Task6
 * @brief Applies absorption law: A * (A + B) = A
 * @param root The root of the CNF formula.
 * @return A simplified CNF formula with absorption applied.
 */
Node* apply_absorption(Node* root) {
    if (!root) return nullptr;
    
    if (root->val != "*") {
        return copy_tree(root);
    }
    
    // Recursively apply absorption to children first
    Node* left = apply_absorption(root->left);
    Node* right = apply_absorption(root->right);
    
    // Check if left is a literal and right is a clause containing that literal
    // If so, A * (A + B) = A
    if (left && left->val != "*" && left->val != "+" && right && right->val == "+") {
        if (literal_in_clause(left, right)) {
            return left; // Return just the literal
        }
    }
    
    // Check the reverse: (A + B) * A = A
    if (right && right->val != "*" && right->val != "+" && left && left->val == "+") {
        if (literal_in_clause(right, left)) {
            return right; // Return just the literal
        }
    }
    
    // Check if left is a literal and appears in right conjunction
    if (left && (left->val != "*" && left->val != "+")) {
        if (right && right->val == "*") {
            // Check both sides of right conjunction
            if (right->left && right->left->val == "+" && literal_in_clause(left, right->left)) {
                // A * ((A + B) * C) = A * C
                Node* new_root = new Node("*");
                new_root->left = left;
                new_root->right = apply_absorption(right->right);
                return new_root;
            }
            if (right->right && right->right->val == "+" && literal_in_clause(left, right->right)) {
                // A * (C * (A + B)) = A * C
                Node* new_root = new Node("*");
                new_root->left = left;
                new_root->right = apply_absorption(right->left);
                return new_root;
            }
        }
    }
    
    // No absorption applicable, return the conjunction
    Node* new_root = new Node("*");
    new_root->left = left;
    new_root->right = right;
    return new_root;
}

/**
 * @ingroup Task6
 * @brief Main function for Task 6. Converts a formula into Conjunctive Normal Form (CNF).
 * @details This function orchestrates the three-step CNF conversion pipeline with simplification.
 * @param root The root of the original parse tree.
 * @return A new parse tree in CNF.
 */
Node* cnf(Node* root) {
    Node* cnf_tree = distribute_tree(nnf(impl_free(root)));
    cnf_tree = simplify_cnf(cnf_tree);
    cnf_tree = apply_absorption(cnf_tree);
    return cnf_tree;
}

/**
 * @ingroup Task7
 * @brief Checks if a single clause is a tautology.
 * @param clause A pointer to the root of the clause's parse tree.
 * @return `true` if the clause is a tautology, `false` otherwise.
 */
bool validate_clause(Node* clause) {
    if (!clause) return false;
    
    set<string> variables;
    collect_vars(clause, variables);
    vector<string> var_list(variables.begin(), variables.end());
    int n = var_list.size();
    
    // Check all 2^n truth assignments
    for (int mask = 0; mask < (1 << n); ++mask) {
        map<string, bool> assignment;
        for (int i = 0; i < n; ++i) {
            assignment[var_list[i]] = (mask >> i) & 1;
        }
        if (!evaluate(clause, assignment)) {
            return false; // Found a case where the clause is false
        }
    }
    return true; // Clause is true in all cases (tautology)
}

/**
 * @ingroup Task7
 * @brief Extracts individual clauses from a CNF formula tree.
 * @param root The root of the CNF formula tree.
 * @param clauses A reference to a vector where pointers to clause subtrees will be stored.
 */
void extract_clauses(Node* root, vector<Node*>& clauses) {
    if (!root) return;
    if (root->val == "*") {
        extract_clauses(root->left, clauses);
        extract_clauses(root->right, clauses);
    } else {
        clauses.push_back(root); // This is a single clause
    }
}

/**
 * @ingroup Task7
 * @brief Checks if a complete CNF formula is a tautology.
 * @param cnf_root The root of the CNF formula tree.
 * @return `true` if the formula is a tautology, `false` otherwise.
 */
bool validate_complete_cnf(Node* cnf_root) {
    if (!cnf_root) return false;
    
    set<string> variables;
    collect_vars(cnf_root, variables);
    vector<string> var_list(variables.begin(), variables.end());
    int n = var_list.size();
    
    // Check all 2^n truth assignments
    for (int mask = 0; mask < (1 << n); ++mask) {
        map<string, bool> assignment;
        for (int i = 0; i < n; ++i) {
            assignment[var_list[i]] = (mask >> i) & 1;
        }
        if (!evaluate(cnf_root, assignment)) {
            return false; // Found a case where formula is false
        }
    }
    return true; // Formula is true in all cases (tautology)
}

/**
 * @ingroup Task7
 * @brief Main function for Task 7. Validates a CNF formula and its individual clauses.
 * @param cnf_root The root of the CNF formula's parse tree.
 */
void validate_cnf_clauses(Node* cnf_root) {
    if (!cnf_root) {
        cout << "No CNF formula to validate.\n";
        return;
    }
    
    bool is_complete_valid = validate_complete_cnf(cnf_root);
    cout << "Task 7 (Validation of Complete CNF): " 
         << (is_complete_valid ? "Valid (Tautology)" : "Not Valid (Satisfiable)") << "\n";
    
    vector<Node*> clauses;
    extract_clauses(cnf_root, clauses);
    
    cout << "Task 7(i) (Individual Clause Validation):\n";
    cout << "Found " << clauses.size() << " clause(s):\n";
    
    for (size_t i = 0; i < clauses.size(); ++i) {
        string clause_str = inorder(clauses[i]);
        bool is_valid = validate_clause(clauses[i]);
        cout << "  Clause " << (i + 1) << ": " << clause_str 
             << " -> " << (is_valid ? "Valid (Tautology)" : "Not Valid (Satisfiable)") << "\n";
    }
}


/**
 * @brief Main entry point for the propositional logic convertor.
 * @return 0 on successful execution, 1 on error.
 */
int main() {

    clock_t start, end;
    double t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5_i = 0, t5_ii = 0, t6 = 0, t7 = 0; // to track each stage
    double total_time = 0;

    string formula;

    cout << "Choose input mode:\n";
    cout << "1. Enter formula manually (fully parenthesized, infix)\n";
    cout << "2. Load formula from .cnf file\n";
    cout << "Enter choice (1 or 2): ";
    int choice;
    cin >> choice;
    cin.ignore(); // clear newline from input buffer

    if (choice == 1) {
        cout << "Enter a fully parenthesized propositional formula in infix notation:\n";
        getline(cin, formula);
    } else if (choice == 2) {
        cout << "Enter filename of CNF file: ";
        string filename;
        getline(cin, filename);
        formula = parse_cnf_file(filename);
        if (formula.empty()) {
            cerr << "Error: Could not parse formula from file.\n";
            return 1;
        }
        cout << "Formula parsed from CNF file:\n" << formula << "\n";
    } else {
        cerr << "Invalid choice.\n";
        return 1;
    }

    // --- Task 1: Infix to Prefix ---
    start = clock();
    string prefix = infix_to_prefix(formula);
    cout << "\nTask 1 (Prefix): " << prefix << "\n";
    end = clock();
    t1 = (double)(end - start) / CLOCKS_PER_SEC;

    // --- Task 2: Prefix to Tree ---
    start = clock();
    Node* root = prefix_to_tree(prefix);
    cout << "Task 2: Parse tree constructed.\n";
    end = clock();
    t2 = (double)(end - start) / CLOCKS_PER_SEC;

    // --- Task 3: Inorder Traversal ---
    start = clock();
    cout << "Task 3 (Infix from tree): " << inorder(root) << "\n";
    end = clock();
    t3 = (double)(end - start) / CLOCKS_PER_SEC;

    // --- Task 4: Tree Height ---
    start = clock();
    cout << "Task 4 (Height of tree): " << height(root) << "\n";
    end = clock();
    t4 = (double)(end - start) / CLOCKS_PER_SEC;
    
    // --- Task 5: Evaluation and Truth Table ---
    cout << "\n--- Task 5: Evaluation ---\n";
    set<string> variables;
    collect_vars(root, variables);
    map<string, bool> assignment;

    if (variables.empty()) {
        cout << "Formula has no variables to assign.\n";
    } else {
        cout << "Do you want to manually enter truth values for each variable?\n";
        cout << "1. Yes (enter values manually)\n";
        cout << "2. No (skip manual input and directly print truth table)\n";
        cout << "Enter choice (1 or 2): ";
        int eval_choice;
        cin >> eval_choice;

        if (eval_choice == 1) {
            cout << "Enter truth values (0 for false, 1 for true):\n";
            for (const string& var : variables) {
                int val;
                cout << var << ": ";
                cin >> val;
                assignment[var] = (val != 0);
            }
            start = clock();
            bool result = evaluate(root, assignment);
            end = clock();
            cout << "Result for your assignment: " << boolalpha << result << "\n";
            t5_i = (double)(end - start) / CLOCKS_PER_SEC;
        } else {
            cout << "Skipping manual entry.\n";
        }
        start = clock();
        cout << "\nTruth Table:\n";
        print_truth_table(root);
        end = clock();
        t5_ii = (double)(end - start) / CLOCKS_PER_SEC;

    } 

    // --- Task 6: CNF Conversion ---
    start = clock();
    cout << "\n--- Task 6: CNF Conversion ---\n";
    Node* cnf_tree = cnf(copy_tree(root));
    cout << "Full CNF: " << inorder(cnf_tree) << "\n";
    end = clock();
    t6 = (double)(end - start) / CLOCKS_PER_SEC;
    
    
    // --- Task 7: CNF Validation ---
    start = clock();
    cout << "\n--- Task 7: CNF Validation ---\n";
    validate_cnf_clauses(cnf_tree);
    end = clock();
    t7 = (double)(end - start) / CLOCKS_PER_SEC;

    // Compute total time for algorithmic tasks
    total_time = t1 + t2 + t3 + t4 + t5_i + t5_ii + t6 + t7;

    // --- Final Summary ---
    cout << "\n---------------- Analysis Summary ----------------\n";
    cout << "Time (s):\n";
    cout << "  Task 1 (Infix to Prefix): " << t1 << "\n";
    cout << "  Task 2 (Prefix to Tree): " << t2 << "\n";
    cout << "  Task 3 (Inorder from Tree): " << t3 << "\n";
    cout << "  Task 4 (Height of Tree): " << t4 << "\n";
    cout << "  Task 5 (Evaluation & Truth Table): " << (t5_i + t5_ii) << "\n";
    cout << "  Task 6 (CNF Conversion): " << t6 << "\n";
    cout << "  Task 7 (CNF Validation): " << t7 << "\n";
    cout << "-----------------------------------------------\n";
    cout << "Total time taken (excluding user input): " << total_time << " seconds\n";
    cout << "-----------------------------------------------\n";

    std::cout << "\nHEAP SUMMARY:\n";
    std::cout << "in use at exit: " << (total_bytes_allocated - free_count * 0)  // estimate bytes still allocated
          << " bytes in " << (alloc_count - free_count) << " blocks\n";
    std::cout << "total heap usage: " << alloc_count << " allocs, "
          << free_count << " frees, " << total_bytes_allocated << " bytes allocated.\n";


    // TODO: Free the allocated memory for the trees
    return 0;
}
