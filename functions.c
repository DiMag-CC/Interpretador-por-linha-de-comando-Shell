#ifndef FUNCTIONS_H
#include "functions.h"

int style = 0;
int background = 0;
int jobCount = 0;
Job *jobList = NULL;

char *printPrompt() {
    char *cwd = getcwd(NULL, 0);
    char *hostName = malloc(50 * sizeof(char)); 
    char *user;

    if (cwd == NULL) 
        return "Erro ao alocar espaço para cwd.\n";
    

    if (hostName == NULL) 
        return "Erro ao alocar espaço para host Name.\n";
        
    gethostname(hostName, 50);
    user = getenv("USER");

    char *prompt = malloc(1024 * sizeof(char));

    sprintf(prompt, "%s@%s:%s", user, hostName, cwd);

    free(cwd);
    free(hostName);
    
    return prompt;
}

void addJob(pid_t pid, char *cmd) {

    Job *new = malloc(sizeof(Job));
    if (!new) {
        printf("Alocação de processo falhou.\n");
        return;
    }
    new->pid = pid;
    strcpy(new->cmd, cmd);
    new->id = ++jobCount;
    new->next = jobList;
    jobList = new;
    printf("[%d] %s\n", new->id, new->cmd);
}

Job *findJob(int id) {
    if (jobList == NULL) {
        printf("Background vazio.\n");
        return NULL;
    } 

    Job *cur = jobList;
    while (cur != NULL) {
        if (cur->id == id) return cur;
        cur = cur->next;
    }
    return NULL;
}

void removeJob(int id) {
    if (jobList == NULL) {
        printf("Background vazio.\n");
        return;
    }

    Job *cur = jobList;
    Job *prev = NULL;
    while(cur != NULL) {
        if (cur->id == id) {
            if (prev == NULL) {
                jobList = cur->next;
                free(cur);
                --jobCount;
                return;
            } 
            else {
            prev->next = cur->next;
            free(cur);
            --jobCount;
            return;
            }
        }
        prev = cur;
        cur = cur->next;
    }
    printf("Processo em background - Id: %d - não encontrado.\n", id);
    return;
}

void executePipe(char *cmd1, char *cmd2) {

    int f[2];

    if (pipe(f) < 0) {
        printf("Erro ao criar pipe.\n");
        exit(1);
    }
    
    pid_t pid_one = fork();
    if (pid_one == 0) {
        dup2(f[1], 1);
        close(f[0]);
        close(f[1]);

        char*args[MAX_LINE];
        int i = 0;
        char *token = strtok(cmd1, " ");
        while (token != NULL) {
            args[i++] = token;
            token = strtok(NULL, " ");
        }

        args[i] = NULL;

        execvp(args[0], args);
        exit(1);
    }

    pid_t pid_two = fork();
    if (pid_two == 0) {
        dup2(f[0], 0); //stdin
        close(f[0]);
        close(f[1]);

        char *args[MAX_LINE];
        int i = 0;
        char *token = strtok(cmd2, " ");
        while (token != NULL) {
            args[i++] = token;
            token = strtok(NULL, " ");
        }

        args[i] = NULL;

        execvp(args[0], args);
        exit(1);
    }

    close(f[0]);
    close(f[1]);
    waitpid(pid_one, NULL, 0);
    waitpid(pid_two, NULL, 0);
}

void executeFork(char **args, int background) {
    pid_t pid = fork();

    if (pid == 0) {

        int i = 0;
        while (args[i] != NULL) {

            if (strcmp(args[i], ">") == 0) {
                int f = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (f < 0) {
                    printf("Processo de redirecionamento (Sobreescrição) falhou.\n");
                    exit(1);
                }
                dup2(f, 1); // Redireciona saída para o arquivo 
                close(f);
                args[i] = NULL;
                break;
            }
            else if (strcmp(args[i], "<") == 0) {
                int f = open(args[i + 1], O_RDONLY, 0644);
                if (f < 0) {
                    printf("Processo de redirecionamento (leitura) falhou.\n");
                    exit(1);
                }
                dup2(f, 0); // Apenas lê o que contém no arquivo
                close(f);
                args[i] = NULL;
                break;
            }

            else if (strcmp(args[i], ">>") == 0) {
                int f = open(args[i + 1], O_WRONLY | O_CREAT | O_APPEND, 0644);
                if (f < 0) {
                    printf("Processo de redirecionamento (adição no fim do arquivo) falhou.\n");
                    exit(1);
                }
                dup2(f, 1); // Redireciona saída para adicionar ao arquivo
                close(f);
                args[i] = NULL;
                break;
            }
            i++;
        }
        
        execvp(args[0], args);
        printf("Erro ao executar comando.\n");
        exit(1);

    }
    else if (pid > 0) {
        if (background == 1)
            addJob(pid, args[0]);
        else if (style == 0)
            waitpid(pid, NULL, 0);
    } 
            
    else {
        printf("Erro no fork.\n");
    }
}

void executeCommand(char *line) {
    char *args[MAX_LINE];
    int i = 0;

    char *token = strtok(line, " ");

    while (token != NULL) {
        args[i] = token;
        i++;
        token = strtok(NULL, " ");
    }

    args[i] = NULL;

    if (args[0] == NULL)
    return;
    
    int background = 0;
    if (i > 0 && strcmp(args[i - 1], "&") == 0) {
        background = 1;
        args[i - 1] = NULL;
    }

    if (strcmp(args[0], "fg") == 0) {
        if (args[1] == NULL) {
            printf("ID não especificado.\n");
            return;
        }

        int id;
        if (sscanf(args[1], "%d", &id) != 1) {
            printf("ID no formato incorreto.\n");
            return;
        }
    
        Job *jobId = findJob(id);
        if (jobId == NULL) {
            printf("ID: %d não encontrado.\n", id);
            return;
        }

        waitpid(jobId->pid, NULL, 0);
        removeJob(id);
        return;
    }
                

    if (strcmp(args[0], "style") == 0) {
        if (args[1] == NULL) {
            printf("Estilo não especificado.\n");
            return;
        }
        else if (strcmp(args[1], "parallel") == 0) {
            style = 1;
            return;
        }
        else if(strcmp(args[1], "sequential") == 0) {
            style = 0;
            return;
        }
        else {
            printf("Estilo inválido.\n");
            return;
        }
    }

    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            printf("Caminho não informado.\n");
            return;
        }

        int result = chdir(args[1]);

        if (result < 0) {
            printf("Diretório não encontrado.\n");
            return;
        }
        return;
    }

    if (strcmp(args[0], "echo") == 0) {
        for (int j = 1; args[j] != NULL; j++) {
            if (args[j + 1] == NULL)
                printf("%s\n", args[j]);
            else
                printf("%s ", args[j]);
        }
    } else {
        executeFork(args, background);
    }
}

char *trim(char *string) {
    
    while(*string == ' ') string++;

    char *end = string + strlen(string) - 1;
    
    while (*end == ' ' && end > string) end--;
    *(end + 1) = '\0';
    
    return string;
}

void executeLine(char *line) {
    char *saveptr;
    char *cmd = strtok_r(line, ";", &saveptr);
    while (cmd != NULL) {
        cmd = trim(cmd);
        if (strlen(cmd) > 0) {
            char *copy = malloc((strlen(cmd) + 1) * sizeof(char));
            strcpy(copy, cmd);

            char *pos = strstr(cmd, "|");
            if (pos != NULL) {

                int len = strlen(cmd);
                int pLen = pos - cmd;
                int sLen = len - pLen - 1;

                char *arg1 = malloc((pLen + 1) * sizeof(char));
                char *arg2 = malloc((sLen  + 1) * sizeof(char));

                *pos = '\0';
                strcpy(arg1, cmd);
                strcpy(arg2, pos + 1);

                char *arg_one = trim(arg1);
                char *arg_two = trim(arg2);
                
                if (strlen(arg_one) == 0 || strlen(arg_two) == 0) {
                    printf("Pipe inválido.\n");
                    free(arg1);
                    free(arg2);
                    return;
                }
                executePipe(arg_one, arg_two);
                free(arg1);
                free(arg2);
            } 
            else {
            executeCommand(copy);
            free(copy);
            }
        }
        cmd = strtok_r(NULL, ";", &saveptr);
    }
    if (style == 1)
        while (waitpid(-1, NULL, WNOHANG) > 0);
}

int batchFile(char *file, int size) {
    file = trim(file);
    if (strcmp(file + size - 4, ".txt") == 0) {
        return 1;
    }
    return 0;
}

#endif