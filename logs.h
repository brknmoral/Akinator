#ifndef __LOG_H__
#define __LOG_H__

#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define PINK    "\033[1;35m"
#define RESET   "\033[0m"


/*Debug modes*/
#define LOG(level, fmt, ...)                                            \
{                                                                       \
    do{                                                                 \
    log_msg(level, "in [%s:%d]" fmt, __FILE__, __LINE__, ##__VA_ARGS__);\
    }while(0);                                                          \
}
#define LOG_ERROR(fmt, ...)LOG(LOG_ERROR, fmt, ##__VA_ARGS__)

#define LOG_WARN(fmt, ... ) LOG(LOG_WARN, fmt, ##__VA_ARGS__)

#define LOG_INFO(fmt, ... ) LOG(LOG_INFO, fmt, ##__VA_ARGS__)

#define LOG_DEBUG(fmt, ...) LOG(LOG_INFO, fmt, ##__VA_ARGS__)

#define LOG_TRACE(fmt, ...) LOG(LOG_INFO, fmt, ##__VA_ARGS__)

/*Variaty of LOG modes*/
enum LOG_MODES
{
    LOG_OFF   = 0,
    LOG_ERROR,
    LOG_WARNING,
    LOG_INFO,
    LOG_DEBUG,
    LOG_TRACE,

    LOG_MAX
};

int log_init(enum LOG_MODES mode);
void log_deinit(void);

enum LOG_MODES log_mode(void);
void log_mode_set(enum LOG_MODES mode);

void log_msg(enum LOG_MODES mode, const char *fmt, ...);

#endif /* __LOG_H__ */