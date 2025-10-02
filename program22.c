#include <stdio.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include "StringX.h"

#include <time.h>

#define MAX_PATH 1024

int Is_digit(char *Str) {
    while (*Str) {
        if (*Str < '0' || *Str > '9') return 0;
        Str++;
    }
    return 1;
}

void log_processes(FILE *logfile) {
    DIR *proc = opendir("/proc");
    struct dirent *entry = NULL;
    char Arr[MAX_PATH];
    char path[MAX_PATH];
    int fd = 0, iRet= 0;

    while ((entry = readdir(proc)) != NULL) {
        if (Is_digit(entry->d_name)) {
            // Construct path
            strncpyX(path, "/proc/", MAX_PATH - 1);
            unsigned int used = strlenX(path);
            strncatX(path, entry->d_name, MAX_PATH - 1 - used);
            used = strlenX(path);
            strncatX(path, "/status", MAX_PATH - 1 - used);

            fd = open(path, O_RDONLY);
            if (fd < 0) {
                continue;
            }

            iRet = read(fd, Arr, sizeof(Arr) - 1);
            if (iRet > 0) {
                Arr[iRet] = '\0';
                char *line = strtokX(Arr, "\n");

                char *name = NULL;
                char *state = NULL;

                while (line != NULL) {
                    if (strncmpX(line, "Name:", 5) == 0) {
                        name = line;
                    } else if (strncmpX(line, "State:", 6) == 0) {
                        state = line;
                    }
                    line = strtokX(NULL, "\n");
                }

                if (name && state) {
                   fputs("PID: ", logfile);
                    fputs(entry->d_name, logfile);
                    fputs(" | ", logfile);
                    fputs(name, logfile);
                    fputs(" | ", logfile);
                    fputs(state, logfile);
                    fputc('\n', logfile);
                }
            }
            close(fd);
        }
    }

    closedir(proc);
}

int main() {
    int interval=0;

    printf("Enter time interval in minutes: ");
    scanf("%d", &interval);

    while (1) {
        FILE *logfile = fopen("process_log.txt", "a");
        if (!logfile) {
            perror("Unable to open log file");
            return 1;
        }

        time_t now = time(NULL);
        fprintf(logfile, "------------------------------------------------\n Process Snapshot at %s", ctime(&now));

        log_processes(logfile);
        fclose(logfile);

        sleep(interval * 60);
    }

    return 0;
}
