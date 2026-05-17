#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

/* lecture sécurisée */
void trim_newline(char *s);
void read_line(const char *prompt, char *buf, size_t cap);
void read_line_optional(const char *prompt, char *buf, size_t cap);
int  read_int_range(const char *prompt, int minV, int maxV);

/* date / heure */
void get_date_today(char out[11]); /* JJ/MM/AAAA */
void get_time_now(char out[9]);    /* HH:MM:SS */

/* dates pour bilan */
int  date_to_yyyymmdd(const char *ddmmyyyy, int *out);
int  date_in_range_yyyymmdd(int d, int start, int end);

#endif

