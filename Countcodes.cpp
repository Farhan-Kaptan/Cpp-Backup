#include <iostream>
#include <filesystem>
#include <string>
#include <map>

namespace fs = std::filesystem;
using namespace std;

int main() 
{
    fs::path targetDir = fs::current_path();

    int totalCppFiles = 0;

    // Outer map: Main Category (e.g. "DSA", "LEARNING C++")
    // Inner map: Subfolder -> Count
    map<string, map<string, int>> tree;

    cout << "====================================================\n";
    cout << "          C++ CODE PROGRESS COUNTER                 \n";
    cout << "====================================================\n";
    cout << "Directory: " << targetDir.string() << "\n\n";

    try 
    {
        for (const auto& entry : fs::recursive_directory_iterator(targetDir)) 
        {
            // Count .cpp files and ignore the counter script itself
            if (entry.is_regular_file() && 
                entry.path().extension() == ".cpp" &&
                entry.path().filename() != "count_codes.cpp") 
            {
                totalCppFiles++;

                // Get relative path from root
                fs::path relPath = fs::relative(entry.path().parent_path(), targetDir);

                string mainFolder = "";
                string subFolder = "";

                auto it = relPath.begin();
                if (it != relPath.end()) {
                    mainFolder = it->string();
                    it++;
                }

                if (mainFolder == "." || mainFolder.empty()) {
                    mainFolder = "Root Directory";
                    subFolder = "[Direct Files]";
                } else if (it != relPath.end()) {
                    // Extract remaining path as subfolder
                    subFolder = fs::relative(relPath, targetDir / mainFolder).string();
                } else {
                    subFolder = "[Direct Files]";
                }

                tree[mainFolder][subFolder]++;
            }
        }

        // Print Grouped Folder Tree
        for (const auto& [mainFolder, subMap] : tree) 
        {
            int categoryTotal = 0;
            for (const auto& [sub, count] : subMap) 
                categoryTotal += count;

            cout << "[" << mainFolder << "]  (Total: " << categoryTotal << " files)\n";

            for (const auto& [sub, count] : subMap) 
            {
                if (sub == "[Direct Files]") {
                    cout << "   +-- Direct .cpp files : " << count << " file(s)\n";
                } else {
                    cout << "   +-- " << sub << " : " << count << " file(s)\n";
                }
            }
            cout << "\n";
        }

        cout << "====================================================\n";
        cout << " TOTAL .cpp CODES CREATED SO FAR: " << totalCppFiles << "\n";
        cout << "====================================================\n";

    } 
    catch (const fs::filesystem_error& e) 
    {
        cerr << "Filesystem Error: " << e.what() << '\n';
    }

    return 0;
}