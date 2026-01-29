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
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return 0;

    int count = 0;
    char line[256];

    while (fgets(line, sizeof(line), fp) != NULL && count < MAX_LOGS)
    {
        line[strcspn(line, "\r\n")] = '\0';

        char *token = strtok(line, ",");
        if (token == NULL) continue;
        strcpy(logs[count].userID, token);

        token = strtok(NULL, ",");
        logs[count].duration = atoi(token);

        token = strtok(NULL, ",");
        logs[count].dataUsage = atof(token);

        token = strtok(NULL, ",");
        logs[count].towerID = atoi(token);

        token = strtok(NULL, ",");
        logs[count].successCode = atoi(token);

        count++;
    }

    fclose(fp);
    return count;
}

int saveReport(char *filename, LogEntry logs[], int count, int filterCode)
{
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) return 0;

    fprintf(fp, "UserID,Duration,DataUsage,TowerID,SuccessCode\n");

    int written = 0;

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
            written++;
        }
    }

    fclose(fp);
    return written;
}