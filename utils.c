#include "utils.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

void trim_newline(char *s) {
    size_t n = strlen(s);
    while (n && (s[n-1] == '\n' || s[n-1] == '\r')) {
        s[n-1] = '\0';
        n--;
    }
}

void read_line(const char *prompt, char *buf, size_t cap) {
    for (;;) {
        if (prompt) printf("%s", prompt);
        if (!fgets(buf, (int)cap, stdin)) { buf[0] = '\0'; return; }
        trim_newline(buf);
        if (buf[0] != '\0') return;
        printf("Entree vide, recommence.\n");
    }
}

void read_line_optional(const char *prompt, char *buf, size_t cap) {
    if (prompt) printf("%s", prompt);
    if (!fgets(buf, (int)cap, stdin)) { buf[0] = '\0'; return; }
    trim_newline(buf);
}

int read_int_range(const char *prompt, int minV, int maxV) {
    char line[64];
    for (;;) {
        read_line(prompt, line, sizeof(line));
        char *end = NULL;
        long v = strtol(line, &end, 10);
        if (end && *end == '\0' && v >= minV && v <= maxV) return (int)v;
        printf("Valeur invalide. (entre %d et %d)\n", minV, maxV);
    }
}

void get_date_today(char out[11]) {
    time_t t = time(NULL);
    struct tm tmv = *localtime(&t);
    snprintf(out, 11, "%02d/%02d/%04d", tmv.tm_mday, tmv.tm_mon + 1, tmv.tm_year + 1900);
}

void get_time_now(char out[9]) {
    time_t t = time(NULL);
    struct tm tmv = *localtime(&t);
    snprintf(out, 9, "%02d:%02d:%02d", tmv.tm_hour, tmv.tm_min, tmv.tm_sec);
}

int date_to_yyyymmdd(const char *ddmmyyyy, int *out) {
    int d, m, y;
    if (sscanf(ddmmyyyy, "%d/%d/%d", &d, &m, &y) != 3) return 0;
    if (y < 1900 || y > 2100) return 0;
    if (m < 1 || m > 12) return 0;
    if (d < 1 || d > 31) return 0;
    *out = y * 10000 + m * 100 + d;
    return 1;
}

int date_in_range_yyyymmdd(int d, int start, int end) {
    if (start > end) { int tmp = start; start = end; end = tmp; }
    return (d >= start && d <= end);
}
