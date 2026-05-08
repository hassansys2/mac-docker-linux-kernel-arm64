#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/mount.h>
#include <sys/stat.h>

void cmd_cat(char *filename);
void cmd_ls(char *path);

void cmd_ls(char *path) {
    struct dirent *entry;
    DIR *dp = opendir(path ? path : ".");
    if (!dp) { perror("ls failed"); return; }
    while ((entry = readdir(dp))) {
        printf("%s  ", entry->d_name);
    }
    printf("\n");
    closedir(dp);
}

void cmd_cat(char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) { perror("cat failed"); return; }
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

int main() {
    // 1. Essential Setup: Kernel needs these to track state
    mkdir("/proc", 0755);
    mount("proc", "/proc", "proc", 0, NULL);
    
    char input[256];
    char *cmd, *arg;

    printf("\n--- Welcome to the Pure C Lab ---\n");

    while (1) {
        printf("pure-c-init:%s$ ", getcwd(NULL, 0));
        if (!fgets(input, sizeof(input), stdin)) break;

        // Simple parser
        input[strcspn(input, "\n")] = 0;
        cmd = strtok(input, " ");
        arg = strtok(NULL, " ");

        if (!cmd) continue;

        if (strcmp(cmd, "ls") == 0) {
            cmd_ls(arg);
        } else if (strcmp(cmd, "cd") == 0) {
            if (!arg || chdir(arg) != 0) perror("cd failed");
        } else if (strcmp(cmd, "cat") == 0) {
            if (arg) cmd_cat(arg); else printf("cat: missing file\n");
        } else if (strcmp(cmd, "exit") == 0) {
            printf("Init cannot exit! Staying alive...\n");
        } else {
            printf("Unknown command: %s (Available: ls, cd, cat)\n", cmd);
        }
    }
    return 0; // Kernel will panic if this is reached
}
