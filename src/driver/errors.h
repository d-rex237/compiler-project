#ifndef ERRORS_H
#define ERRORS_H

/* Report one error of the user's program, in the same style for every phase:
       phase: line N: message
   The phase is "lexical", "syntax" or "semantic". */
void report_error(const char *phase, int line, const char *fmt, ...);

/* How many errors have been reported so far. */
int error_count(void);

#endif