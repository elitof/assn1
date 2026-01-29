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

// Billing calculations for call and data usage

#include "telecom.h"

double getHighestBilledUser(LogEntry logs[], int count, char *resultUID)
{
    char users[MAX_LOGS][MAX_ID_LEN];
    double totals[MAX_LOGS];
    int unique = 0;

    for (int i = 0; i < count; i++)
    {
        double minutes = logs[i].duration / 60.0;
        double bill = (minutes * CALL_RATE + logs[i].dataUsage * DATA_RATE) * TAX_RATE;

        int idx = -1;
        for (int j = 0; j < unique; j++)
        {
            if (strcmp(users[j], logs[i].userID) == 0)
            {
                idx = j;
                break;
            }
        }

        if (idx == -1)
        {
            strcpy(users[unique], logs[i].userID);
            totals[unique] = bill;
            unique++;
        }
        else
        {
            totals[idx] += bill;
        }
    }

    double max = -1;
    int maxIdx = 0;

    for (int i = 0; i < unique; i++)
    {
        if (totals[i] > max)
        {
            max = totals[i];
            maxIdx = i;
        }
    }

    strcpy(resultUID, users[maxIdx]);
    return max;
}