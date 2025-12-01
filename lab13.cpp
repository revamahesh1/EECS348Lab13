/*
 1. Is there a fault in the program? If so, locate it and explain.
     Yes, there is a fault in the FOR loop:
           for (int i = 1; i < attendance_records.size(); ++i)
       The loop starts at index 1 instead of index 0 which
       ignores the first lecture's attendance. 

    2. Test case that does NOT execute the fault.
       Not possible. Any test case will always enter the loop and 
       reach the incorrect index (i = 1). Which means there is 
       always a fault.

    3. Test case that executes the fault but does NOT cause an error state.
       Example:
           {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
       The ignored first value is 1, so the incorrect
       logic does not cause an incorrect error

    4. Test case that results in an error state but NOT a failure.
       Example:
           {0, 1, 1, 1, 1, 1, 1, 1, 1, 1}
       Internal absent count (correct): 1
       Internal absent count (faulty): 0
       Error state happens because internal count is incorrect.
       But both functions return false so there is no failure.

    5. Test case that results in failure.
       Example:
           {0, 0, 0, 1, 1, 1, 1, 1, 1, 1}
       Correct function: absent_count = 3 (True)
       Faulty function ignores index 0, so absent_count = 2 (False)
       This creates a fail
*/

#include <iostream>
#include <vector>
using namespace std;

bool failLecture_faulty(const vector<int>& attendance_records) {
    int absent_count = 0;
    for (int i = 1; i < attendance_records.size(); ++i) {  // ← FAULT: should start at i = 0
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}
// Correct function
bool failLecture_correct(const vector<int>& attendance_records) {
    int absent_count = 0;
    for (int i = 0; i < attendance_records.size(); ++i) {
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}
void runTest(const vector<int>& record, const string& label) {
    cout << label << endl;
    cout << "Attendance record: ";
    for (int v : record) cout << v << " ";
    cout << endl;
    bool correct = failLecture_correct(record);
    bool faulty = failLecture_faulty(record);
    cout << "Correct Output : " << (correct ? "FAIL" : "PASS") << endl;
    cout << "Faulty Output  : " << (faulty ? "FAIL" : "PASS") << endl;
    cout << endl;
}
int main() {
    // Test Case 2: Not possible
    // Test Case 3: executes fault but no error 
    runTest({1,1,1,1,1,1,1,1,1,1}, "Test Case 3");
    // Test Case 4: error but no fail
    runTest({0,1,1,1,1,1,1,1,1,1}, "Test Case 4");
    // Test Case 5: results in fail
    runTest({0,0,0,1,1,1,1,1,1,1}, "Test Case 5");
    return 0;
}
