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

#include "telecom.h"

/*
    Function: countUserLogs
    Purpose: Counts how many log entries from a specified user.
    Parameters:
       logs (LogEntry[]): Array of log entries.
       count (int): Total number of log entries.
       targetUID (char *): User ID to search for.
    Example: int found = countUserLogs(logs, count, "UID-2001");
    Effects:
       Scans the logs array for matching user IDs.
    Return:
       (int) Number of log entries matching the target user ID.
*/

int countUserLogs(LogEntry logs[], int count, char *targetUID)
{
    // track matching log entries
    int matches = 0;

    // scan all log entries
    for (int i = 0; i < count; i++)
    {
        // compare current user ID with target user ID
        if (strcmp(logs[i].userID, targetUID) == 0)
        {
            // add 1 to matches if match is found
            matches++;
        }
    }

    return matches;
}