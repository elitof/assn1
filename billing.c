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
    Function: getHighestBilledUser
    Purpose: Calculates total billing for each user and find highest billed user.
    Parameters:
       logs (LogEntry[]): Array of log entries.
       count (int): Total number of log entries.
       resultUID (char *): Buffer where the highest billed user ID will be stored.
    Example: double max = getHighestBilledUser(logs, count, topUser);
    Effects:
       Computes billing using call duration and data usage.
       Copies highest billed user ID into resultUID.
    Return:
       (double) Total bill amount of the highest billed user.
*/

double getHighestBilledUser(LogEntry logs[], int count, char *resultUID)
{
    // store unique IDs in logs
    char users[MAX_LOGS][MAX_ID_LEN];

    double totals[MAX_LOGS];

    int unique = 0;

    // process all log entries for accumulating total billing
    for (int i = 0; i < count; i++)
    {
        // convert length of calls (seconds to minutes)
        double minutes = logs[i].duration / 60.0;

        // calculation for total bill including tax
        double bill = (minutes * CALL_RATE + logs[i].dataUsage * DATA_RATE) * TAX_RATE;

        int index = -1;

        // search for current user ID in list of users
        for (int j = 0; j < unique; j++)
        {
            if (strcmp(users[j], logs[i].userID) == 0)
            {
                index = j;
                break;
            }
        }

        // if new user, add to list
        if (index == -1)
        {
            strcpy(users[unique], logs[i].userID);
            totals[unique] = bill;
            unique++;
        }
        else
        {
            // add log/s bill to to user total
            totals[index] += bill;
        }
    }

    double max = -1;
    int maxindex = 0;

    // find user with maximum total bill
    for (int i = 0; i < unique; i++)
    {
        if (totals[i] > max)
        {
            max = totals[i];
            maxindex = i;
        }
    }

    // copy highest bill into result buffer
    strcpy(resultUID, users[maxindex]);
    return max;
}