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

// Log I/O fuction for reading and writing network logs

int loadLogs(char *filename, LogEntry logs[])
{
    // open file for reading and check if null
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return 0;

    // track log entries
    int count = 0;

    // Buffer to store CSV one line at a time
    char line[256];

    // read each line of the file until end of file or max logs is reached
    while (fgets(line, sizeof(line), fp) != NULL && count < MAX_LOGS)
    {
        line[strcspn(line, "\r\n")] = '\0';

        // extract user ID
        char *token = strtok(line, ",");
        if (token == NULL) continue;
        strcpy(logs[count].userID, token);

        // extract and store call duration
        token = strtok(NULL, ",");
        logs[count].duration = atoi(token);

        // extract and store data usage
        token = strtok(NULL, ",");
        logs[count].dataUsage = atof(token);

        // extract and store tower ID
        token = strtok(NULL, ",");
        logs[count].towerID = atoi(token);

        // extract and store whether the call was dropped or if succeeded
        token = strtok(NULL, ",");
        logs[count].successCode = atoi(token);

        // move to next available slot
        count++;
    }

    // close file
    fclose(fp);

    return count;
}

int saveReport(char *filename, LogEntry logs[], int count, int filterCode)
{
    // open file for writing and check if null
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) return 0;

    // write header row for readability
    fprintf(fp, "UserID,Duration,DataUsage,TowerID,SuccessCode\n");

    // count how many rows are written
    int written = 0;

    // scan through all log and write only the ones that match and then output
    for (int i = 0; i < count; i++)
    {
        if (logs[i].successCode == filterCode)
        {
            fprintf(fp, "%s,%d,%.2f,%d,%d\n",
                    logs[i].userID,
                    logs[i].duration,
                    logs[i].dataUsage,
                    logs[i].towerID,
                    logs[i].successCode);

                    // track number of entries in report
                    written++;
        }
    }

    // close file
    fclose(fp);
    return written;
}