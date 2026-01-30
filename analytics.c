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

int getCongestedTowerCount(LogEntry logs[], int count, int threshold)
{
    // store tower ID's that dropped calls
    int towerIDs[MAX_LOGS];

    // track number of dropped calls for each tower
    int dropCounts[MAX_LOGS];

    // track how many towers recorded
    int unique = 0;

    // scan through all entries
    for (int i = 0; i < count; i++)
    {
        // only look at dropped calls
        if (logs[i].successCode == 0)
        {
            int tower = logs[i].towerID;
            int found = -1;

            // search for current tower in the list of all towers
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

    // check how many towers exceed congestion threshold
    int congested = 0;

    // count towers that their dropped calls exceed threshold
    for (int i = 0; i < unique; i++)
    {
        if (dropCounts[i] > threshold)
            congested++;
    }

    return congested;
}