#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "../utils/logger.h"

extern char **environ;

const char *suspicious_env_vars[] = {
    "LD_PRELOAD",
    "PIN_VM32",
    "PIN_VM64",
    "PIN_LOG_FILE",
    "PIN_ROOT",
    NULL
};

int detect_env_var_anomaly() {
    for (char **env = environ; *env != NULL; env++) {
        for (int i = 0; suspicious_env_vars[i] != NULL; i++) {
            if (strstr(*env, suspicious_env_vars[i])) {
                return 1;
            }
        }
    }
    return 0;
}

int test_env_var_anomaly() {
    return detect_env_var_anomaly();
}
