#include "logs.h"
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>

static enum LOG_MODES g_mode = LOG_OFF;
static FILE* g_stream = NULL;

int log_init(enum LOG_MODES mode)
{
    if (mode >= LOG_MAX)
        return -EINVAL;

    g_stream = fopen("logs1.log", "a");
    if (g_stream == NULL)
        return -EACCES;

    g_mode = mode;
    return 0;
}

void log_deinit(void)
{
    if (g_stream == NULL)
        return;

    fclose(g_stream);
    g_mode = LOG_OFF;
}

enum LOG_MODES log_mode(void)
{
    return g_mode;
}

void log_mode_set(enum LOG_MODES mode)
{
    g_mode = mode;
}

const char * mode_list[] = {
    [LOG_OFF] = "OFF",
    [LOG_ERROR] = "ERROR",
    [LOG_WARNING] = "WARNING",
    [LOG_INFO] = "INFO",
    [LOG_DEBUG] = "DEBUG",
    [LOG_TRACE] = "TRACE",
};

void log_msg(enum LOG_MODES mode, const char *fmt, ...)
 {
    if (mode > g_mode)
        return;

    if (mode > LOG_MAX)
        return;

    printf("%s: ", mode_list[mode]);
    fprintf(g_stream, "%s: ", mode_list[mode]);

    va_list args1;
    va_list args2;

    va_start(args1, fmt);
    va_copy(args2, args1);

    vfprintf(g_stream, fmt, args1);
    vprintf(fmt, args2);

    va_end(args1);

    fprintf(g_stream, "\n");
    printf("\n");
}
