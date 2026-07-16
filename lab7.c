#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>


int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s inputfile\n", argv[0]);
        return 1;
    }


    FILE *input = fopen(argv[1], "r");

    if (input == NULL)
    {
        perror("fopen");
        return 1;
    }


    FILE *log = fopen("output.log", "w");

    if (log == NULL)
    {
        perror("fopen");
        fclose(input);
        return 1;
    }


    char line[1024];
    char original[1024];
    char *args[100];


    pid_t pid;
    int status;

    time_t start;
    time_t end;



    while (fgets(line, sizeof(line), input))
    {

        strcpy(original, line);


        line[strcspn(line, "\n")] = '\0';
        original[strcspn(original, "\n")] = '\0';



        int i = 0;

        char *token = strtok(line, " ");

        while (token != NULL)
        {
            args[i++] = token;
            token = strtok(NULL, " ");
        }

        args[i] = NULL;



        // start time BEFORE fork
        time(&start);



        pid = fork();



        if (pid < 0)
        {
            perror("fork");
            continue;
        }



        // child
        if (pid == 0)
        {
            execvp(args[0], args);


            perror("execvp");
            exit(EXIT_FAILURE);
        }



        // parent
        waitpid(pid, &status, 0);



        // end time AFTER child finishes
        time(&end);



        fprintf(log,
                "%s\t%s\t%s",
                original,
                ctime(&start),
                ctime(&end));

    }



    fclose(input);
    fclose(log);


    return 0;
}