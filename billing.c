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

double getHighestBilledUser(LogEntry logs[], int count, char *resultUID)
{
    // store unique ID's in logs
    char users[MAX_LOGS][MAX_ID_LEN];

    // store total billed amount
    double totals[MAX_LOGS];

    // track number of unique users
    int unique = 0;

    // process all log entries for accumulating total billing
    for (int i = 0; i < count; i++)
    {
        // convert length of calls from seconds to minutes
        double minutes = logs[i].duration / 60.0;

        // calculation for total bill including tax
        double bill = (minutes * CALL_RATE + logs[i].dataUsage * DATA_RATE) * TAX_RATE;

        int idx = -1;

        // search for current user ID in list of users
        for (int j = 0; j < unique; j++)
        {
            if (strcmp(users[j], logs[i].userID) == 0)
            {
                idx = j;
                break;
            }
        }

        // if new user, add to list
        if (idx == -1)
        {
            strcpy(users[unique], logs[i].userID);
            totals[unique] = bill;
            unique++;
        }
        else
        {
            // add log/s bill to to user total
            totals[idx] += bill;
        }
    }

    double max = -1;
    int maxIdx = 0;

    // find user with maximum total bill
    for (int i = 0; i < unique; i++)
    {
        if (totals[i] > max)
        {
            max = totals[i];
            maxIdx = i;
        }
    }

    // copy highest bill into result buffer
    strcpy(resultUID, users[maxIdx]);
    return max;
}