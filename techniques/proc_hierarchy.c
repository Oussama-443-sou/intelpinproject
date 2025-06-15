#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>

static int check_process_name(pid_t pid) {
    char path[64], name[256];
    snprintf(path, sizeof(path), "/proc/%d/comm", pid);

    FILE *fp = fopen(path, "r");
    if (!fp) return 0;

    if (!fgets(name, sizeof(name), fp)) {
        fclose(fp);
        return 0;
    }
    fclose(fp);

    // Remove trailing newline
    name[strcspn(name, "\n")] = 0;

    // Match against suspicious parent names
    if (strstr(name, "pin") || strstr(name, "pinbin") || strstr(name, "tool") || strstr(name, "injector")) {
        return 1;
    }

    return 0;
}

int test_proc_hierarchy() {
    pid_t ppid = getppid();
    if (check_process_name(ppid)) return 1;

    // Try to get grandparent PID from /proc/<ppid>/status
    char path[64], line[256];
    snprintf(path, sizeof(path), "/proc/%d/status", ppid);

    FILE *fp = fopen(path, "r");
    if (!fp) return 0;

    pid_t gppid = -1;
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "PPid:", 5) == 0) {
            sscanf(line + 5, "%d", &gppid);
            break;
        }
    }
    fclose(fp);

    if (gppid > 1 && check_process_name(gppid)) {
        return 1;
    }

    return 0;
}
