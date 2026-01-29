/*
    Name: Eli Fuchs
    Student ID: 1370056
    Due Date: January 30th, at 11:59pm
    Course: CIS*2500

    By including this statement in this header comment, 
    I certify that I have read and understood the University policy on academic integrity.

    I assert that this work is 100% my own. 
    
    I have appropriately acknowledged all material (code, data,
    images, ideas or words) that I have used, whether directly quoted or paraphrased.
    
    Furthermore, I certify that this assignment was prepared by me specifically for the CIS*2500 Winter 2026 course.
*/

//User log search and count utilities

#include "telecom.h"

int countUserLogs(LogEntry logs[], int count, char *targetUID)
{
    int matches = 0;

    for (int i = 0; i < count; i++)
    {
        if (strcmp(logs[i].userID, targetUID) == 0)
        {
            matches++;
        }
    }

    return matches;
}