#include "functions.h"

int main(int argc, char **argv) {

    char line[MAX_LINE];
    
    if (argc > 2) {
        printf("batchFile no formato incorreto.\n");
        exit(1);
    }

    if (argc == 2) {
        char *fileName = argv[1];
        int len = strlen(fileName);

        if (batchFile(argv[1], len) == 0) {
            printf("Arquivo no formato incorreto.\n");
            exit(1);
        } 
        FILE *f = fopen(argv[1], "r");
        if (f == NULL) {
            printf("Arquivo %s não encontrado.\n", argv[1]);
            exit(1);
        } 

        while(fgets(line, sizeof(line), f) != NULL) {
            char *lineClean = trim(line);
            lineClean[strcspn(lineClean, "\n")] = '\0';
            if (strlen(lineClean) == 0) continue;
            if (strcmp(lineClean, "exit") == 0) break;
            printf("%s\n", lineClean);
            executeLine(lineClean);
        }

        fclose(f);
        return 0;
    } 

    while(1) {
        
        char *prompt = printPrompt();

        if (style == 0) 
            fprintf(stderr, "%s seq>$ ", prompt);
        
        if (style == 1) 
            fprintf(stderr, "%s par>$ ", prompt);
        
        free(prompt);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\n");
            break;
        }
        line[strcspn(line, "\n")] = '\0';

        if (strlen(line) == 0) continue;

        if (strcmp(line, "exit") == 0) {
            printf("Encerrando shell...\n");
            break;
        }

        executeLine(line);
    }

    return 0;
}