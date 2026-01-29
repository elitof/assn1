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

// Network congestion analysis utilities

#include "telecom.h"

int getCongestedTowerCount(LogEntry logs[], int count, int threshold)
{
    int towerIDs[MAX_LOGS];
    int dropCounts[MAX_LOGS];
    int unique = 0;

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
    for (int i = 0; i < unique; i++)
    {
        if (dropCounts[i] > threshold)
            congested++;
    }

    return congested;
}