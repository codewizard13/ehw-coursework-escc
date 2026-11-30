/* ************************************************************
    Course: ESCC, CIS-251 - C++ Programming
    Self-Directed (Not Assigned) Practice Exercises

    YT: Kenny Yip Coding - https://www.youtube.com/watch?v=LhJyQZVDQpQ

    Student: Eric Hepperle
    Created: 2026-11-29

    VERSION: 1.0

    STATUS: WIP

    Purpose / Instructions:
    - Demonstrate `<ctime>`, time

    📝 Lessons Learned:
    - time(nullptr): prints the Unix Epoch (number of seconds elapsed since
       Jan 1, 1970, Midnight UTC/GMT).
    - convert to string format with cout using ctime() function
    - ctime() takes a pointer to an epoch as an argument
    - #GOTCHA: Year 2038 Problem - 32 bit integer will overflow (run of of space?)
    - Use the arrow operator (->) with pointers
    - #GOTCHA: `int year = localTime->tm_year;` returns 126 instead of 2026!
        #SOLVED: tm_year refers to the number of years since 1900
        Called the Year 1900 Problem
    - #GOTCHA: Month number uses index-0 so the actual month number is shifted by 1


    FUTURE IMPROVEMENTS:
    - ...

    GitHub: https://github.com/codewizard13
 ************************************************************ */

#include <iostream>
#include <ctime>
using namespace std;

int main() {

    time_t now = time(nullptr);

    // Example Output:
    //   Now UNIX EPOCH: 1796006935
    cout << "- Now UNIX EPOCH: " << now << endl;

    // Use ctime() to output a readable string
    cout << "- ctime(&now): " << ctime(&now);

    // date
    struct tm *localTime = localtime(&now);
    int year = localTime->tm_year + 1900;
    cout << "- Year: " << year << endl;

    // month number
    int month = localTime->tm_mon + 1;
    cout << "- Month Num: " << month << endl;

    // month day
    int monthDay = localTime->tm_mday;
    cout << "- Month Day: " << monthDay << endl;

    return 0;
}