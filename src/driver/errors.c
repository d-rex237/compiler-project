#include <stdarg.h>
#include <stdio.h>
#include "errors.h"

static int total = 0;

void report_error(const char *phase, int line, const char *fmt, ...) {
    va_list args;
    fprintf(stderr, "%s: line %d: ", phase, line);
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
    total++;
}

int error_count(void) {
    return total;
}