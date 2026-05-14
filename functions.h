#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_LINE 100
extern int style; // seq = 0 || par = 1;
extern int background;

typedef struct Job {
    int id;
    pid_t pid;
    char cmd[MAX_LINE];
    struct Job *next;
} Job;

extern int jobCount;
extern Job *jobList;

// Background
void addJob(pid_t pid, char *cmd);
Job *findJob(int id);
void removeJob(int id);

// Pipe
void executePipe(char *cmd1, char *cmd2);

// Fork
void executeFork(char **args, int background);

// Command validation
void executeCommand(char *line);

// Trim
char *trim(char *string);

// Input line
void executeLine(char *line);

// batchFile
int batchFile(char *file, int size);

// User prompt
char *printPrompt();

#endif