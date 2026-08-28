#include <iostream>
using namespace std;
class student
{
    int studentId[5];
    int marks[5];
    int totalsubjects;

public:
    void initTracker() { totalsubjects = 0; }
    void addmarks()
    {
        cout << "Enter Subject ID:";
        cin >> studentId[totalsubjects];
        cout << "Enter Marks:";
        cin >> marks[totalsubjects];
        totalsubjects++;
    }
    void calculateavg()
    {
        int sum = 0, avg;
        for (int i = 0; i < totalsubjects; i++)
        {
            sum = sum + marks[i];
        }
        avg = sum / totalsubjects;
        for (int i = 0; i < totalsubjects; i++)
        {
            cout << "\nSubjectId:" << studentId[i] << "\tMarks:" << marks[i];
        }
        cout << "Average is " << avg;
    }
};
int main()
{
    student a;
    a.initTracker();
    a.addmarks();
    a.addmarks();
    a.addmarks();
    a.addmarks();
    a.addmarks();
    a.calculateavg();
    return 0;
}