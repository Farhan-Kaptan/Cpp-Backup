// Overview of core C++ CSL/STL containers studied so far: Vector, Set, Map, and Unordered variants.
#include <iostream>
#include <vector>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <string>

using namespace std;

// 1. VECTORS: Dynamic Array (Sequential Storage)
// Features: Allows duplicates, maintains insertion order, direct O(1) index access.
void Vector_Demo()
{
    cout << "=== 1. VECTOR DEMO ===\n";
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

// 2. SET & UNORDERED_SET: Stores unique keys only
// std::set: Sorted order (Red-Black Tree) -> O(log N)
// std::unordered_set: Unordered (Hash Table) -> O(1) average
void Set_Demo()
{
    cout << "=== 2. SET DEMO ===\n";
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

// 3. MAP & UNORDERED_MAP: Key-Value pairs
// std::map: Keys sorted (Red-Black Tree) -> O(log N)
// std::unordered_map: Keys unordered (Hash Table) -> O(1) average
void Map_Demo()
{
    cout << "=== 3. MAP DEMO ===\n";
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
    Vector_Demo();
    Set_Demo();
    Map_Demo();

    return 0;
}

/* 
  =============================================================================
  C++ DATA STRUCTURES SUMMARY & QUICK REVISION NOTES
  =============================================================================

  1. VECTOR (`std::vector`):
     - Internal Structure : Dynamic array stored in contiguous memory.
     - Duplicates         : Allowed.
     - Insertion/Deletion : O(1) at end (`push_back`), O(N) at arbitrary positions (`erase`).
     - Access             : O(1) via index `vec[i]`.

  2. SETS (`std::set` vs `std::unordered_set`):
     - Duplicates         : NOT allowed (stores unique elements only).
     - `std::set`         : Self-balancing BST (Red-Black Tree). Elements remain strictly SORTED.
                            Search/Insert/Delete Time: O(log N).
     - `std::unordered_set`: Hash Table implementation. Unordered elements.
                            Search/Insert/Delete Time: O(1) average, O(N) worst case.

  3. MAPS (`std::map` vs `std::unordered_map`):
     - Structure          : Key-Value pairs (`pair<const Key, Value>`). Keys are unique.
     - `std::map`         : Keys remain strictly SORTED.
                            Search/Insert/Delete Time: O(log N).
     - `std::unordered_map`: Hash Table. Fast lookups, ideal for frequency counting.
                            Search/Insert/Delete Time: O(1) average, O(N) worst case.
  =============================================================================
*/