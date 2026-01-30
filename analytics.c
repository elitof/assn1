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
    Function: getCongestedTowerCount
    Purpose: Determines how many unique towers have dropped calls greater than a threshold.
    Parameters:
       logs (LogEntry[]): Array of log entries.
       count (int): Total number of log entries.
       threshold (int): Maximum allowed dropped calls before tower is possible congested.
    Example: int congested = getCongestedTowerCount(logs, count, 5);
    Effects:
       Analyzes dropped calls in the logs.
       Counts towers greater than threshold.
    Return:
       (int) Number of unique towers with dropped calls greater than threshold.
*/

int getCongestedTowerCount(LogEntry logs[], int count, int threshold)
{
    // store tower ID's that dropped calls
    int towerIDs[MAX_LOGS];

    // track number of dropped calls for each tower
    int dropCounts[MAX_LOGS];

    // track how many towers recorded
    int unique = 0;

    // scan through all entries, looking only at dropped calls and search for current list of all towers
    for (int i = 0; i < count; i++)
    {
      
        if (logs[i].successCode == 0)
        {
            int tower = logs[i].towerID;
            int found = -1;

            for (int j = 0; j < unique; j++)
            {
                if (towerIDs[j] == tower)
                {
                    found = j;
                    break;
                }
            }

            // if new tower, add to list of towers
            if (found == -1)
            {
                towerIDs[unique] = tower;
                dropCounts[unique] = 1;
                unique++;
            }
            else
            {
                dropCounts[found]++;
            }
        }
    }

    int congested = 0;
    // count towers that their dropped calls exceed threshold
    for (int i = 0; i < unique; i++)
    {
        if (dropCounts[i] > threshold)
            congested++;
    }

    return congested;
}