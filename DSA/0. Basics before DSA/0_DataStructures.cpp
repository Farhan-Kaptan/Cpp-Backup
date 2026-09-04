// Overview of core C++ CSL/STL containers studied so far: Vector, Pair, Set, Map, and Unordered variants.
#include <iostream>
#include <vector>
#include <utility>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <string>

using namespace std;

// 1. PAIR: Utility container to store two heterogeneous values as a single unit
void Pair_Demo()
{
    cout << "=== 1. PAIR DEMO ===\n";

    // A. Declaration and Initialization Methods
    pair<int, string> p1 = {1, "Alice"};              // Method 1: Initializer list
    pair<int, string> p2 = make_pair(2, "Bob");        // Method 2: make_pair()
    pair<int, string> p3(3, "Charlie");               // Method 3: Direct constructor call

    cout << "p1: (" << p1.first << ", " << p1.second << ")\n";
    cout << "p2: (" << p2.first << ", " << p2.second << ")\n";

    // B. Updating values
    p1.first = 100;
    p1.second = "Alice Updated";
    cout << "p1 (Updated): (" << p1.first << ", " << p1.second << ")\n";

    // C. Nested Pairs (Storing 3 or more elements together)
    // Structure: pair<int, pair<int, int>>
    pair<int, pair<int, int>> nested_p = {1, {10, 20}};
    cout << "Nested Pair: Outer=" << nested_p.first 
         << ", Inner First=" << nested_p.second.first 
         << ", Inner Second=" << nested_p.second.second << "\n";

    // D. Vector of Pairs & Insertion Methods
    vector<pair<int, int>> vec_pairs;
    vec_pairs.push_back({10, 20});          // push_back requires explicit pair/braces
    vec_pairs.push_back(make_pair(30, 40));
    vec_pairs.emplace_back(50, 60);         // emplace_back constructs pair directly in-place (No temp object!)

    cout << "Vector of Pairs: ";
    for (const auto& p : vec_pairs)
    {
        cout << "[" << p.first << ", " << p.second << "] ";
    }
    cout << "\n";

    // E. Unpacking using C++17 Structured Binding
    auto [id, name] = p2;
    cout << "Structured Binding Unpacked -> ID: " << id << ", Name: " << name << "\n\n";
}

// 2. VECTORS: Dynamic Array (Sequential Storage)
// Features: Allows duplicates, maintains insertion order, direct O(1) index access.
void Vector_Demo()
{
    cout << "=== 2. VECTOR DEMO ===\n";
    vector<int> vec = {10, 20, 20, 30};

    vec.push_back(40); // Insert at end -> O(1)
    vec.emplace_back(50);

    cout << "Elements: ";
    for (int val : vec)
    {
        cout << val << " ";
    }
    cout << "\nDirect access at index 2: " << vec[2] << "\n\n";
}

// 3. SET & UNORDERED_SET: Stores unique keys only
// std::set: Sorted order (Red-Black Tree) -> O(log N)
// std::unordered_set: Unordered (Hash Table) -> O(1) average
void Set_Demo()
{
    cout << "=== 3. SET DEMO ===\n";
    set<int> ordered_st = {40, 10, 20, 20, 30}; // Duplicates ignored, auto-sorted

    cout << "std::set (Unique & Sorted): ";
    for (int val : ordered_st)
    {
        cout << val << " "; // Output: 10 20 30 40
    }

    unordered_set<int> unordered_st = {40, 10, 20, 30};
    cout << "\nstd::unordered_set Search (10): ";
    if (unordered_st.find(10) != unordered_st.end())
    {
        cout << "Found in O(1) average time!\n\n";
    }
}

// 4. MAP & UNORDERED_MAP: Key-Value pairs
// std::map: Keys sorted (Red-Black Tree) -> O(log N)
// std::unordered_map: Keys unordered (Hash Table) -> O(1) average
void Map_Demo()
{
    cout << "=== 4. MAP DEMO ===\n";
    map<string, int> age_map;

    // Insertion
    age_map["Alice"] = 20;
    age_map["Bob"] = 25;
    age_map["Charlie"] = 22;

    cout << "std::map (Sorted by Keys):\n";
    for (auto pair : age_map)
    {
        cout << "  " << pair.first << " : " << pair.second << "\n";
    }

    unordered_map<string, int> freq_map;
    vector<int> arr = {1, 2, 2, 3, 3, 3};

    // Counting element frequencies using unordered_map
    for (int num : arr)
    {
        freq_map[to_string(num)]++;
    }

    cout << "\nFrequency Counter (std::unordered_map):\n";
    for (auto it : freq_map)
    {
        cout << "  Element " << it.first << " appears " << it.second << " time(s)\n";
    }
    cout << "\n";
}

int main()
{
    Pair_Demo();
    Vector_Demo();
    Set_Demo();
    Map_Demo();

    return 0;
}

/* 
  =============================================================================
  C++ DATA STRUCTURES SUMMARY & QUICK REVISION NOTES
  =============================================================================

  1. PAIR (`std::pair<T1, T2>`):
     - Header File        : `<utility>` (included by `<vector>` / `<iostream>`).
     - Access Members     : `.first` for first element, `.second` for second element.
     - Insertion Methods  :
                            * `p = {val1, val2};` (Initializer list)
                            * `p = make_pair(val1, val2);`
                            * In Vectors: `vec.push_back({a, b});` OR `vec.emplace_back(a, b);`
     - Nested Pairs       : `pair<T1, pair<T2, T3>>` -> Access via `p.second.first` and `p.second.second`.
     - Comparison Rules   : Pairs compare lexicographically (first compares `.first`, then `.second` if equal).

  2. VECTOR (`std::vector`):
     - Internal Structure : Dynamic array stored in contiguous memory.
     - Duplicates         : Allowed.
     - Insertion/Deletion : O(1) at end (`push_back`/`emplace_back`), O(N) at arbitrary positions (`erase`).
     - Access             : O(1) via index `vec[i]`.

  3. SETS (`std::set` vs `std::unordered_set`):
     - Duplicates         : NOT allowed (stores unique elements only).
     - `std::set`         : Self-balancing BST (Red-Black Tree). Elements remain strictly SORTED.
                            Search/Insert/Delete Time: O(log N).
     - `std::unordered_set`: Hash Table implementation. Unordered elements.
                            Search/Insert/Delete Time: O(1) average, O(N) worst case.

  4. MAPS (`std::map` vs `std::unordered_map`):
     - Structure          : Key-Value pairs (`pair<const Key, Value>`). Keys are unique.
     - `std::map`         : Keys remain strictly SORTED.
                            Search/Insert/Delete Time: O(log N).
     - `std::unordered_map`: Hash Table. Fast lookups, ideal for frequency counting.
                            Search/Insert/Delete Time: O(1) average, O(N) worst case.
  =============================================================================
*/