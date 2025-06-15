#include <stdio.h>
#include "logger.h"

void log_result(const char* technique, int result) {
    printf("[%-35s] => %s\n", technique, result ? "Detected" : "Not Detected");
}
