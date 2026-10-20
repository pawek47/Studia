 #define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <stdint.h>
#include <sys/syscall.h>
#include <linux/perf_event.h>

#define BASE "/sys/bus/event_source/devices/power"


static long read_long(const char *name) {
    char path[256];
    snprintf(path, sizeof(path), "%s/%s", BASE, name);

    FILE *f = fopen(path, "r");
    if (!f) { perror(path); exit(1); }

    long val;
    char buf[64];
    if (fgets(buf, sizeof(buf), f)) {
        char *p = strchr(buf, '=');
        val = strtol(p ? p + 1 : buf, NULL, 0);
    } else { val = 0; }
    fclose(f);
    return val;
}

static double read_scale(const char *name) {
    char path[256];
    snprintf(path, sizeof(path), "%s/%s", BASE, name);

    FILE *f = fopen(path, "r");
    if (!f) { perror(path); exit(1); }

    double val = 1.0;
    fscanf(f, "%lf", &val);
    fclose(f);
    return val;
}

static int perf_open(uint32_t type, uint64_t config) {
    struct perf_event_attr attr;
    memset(&attr, 0, sizeof(attr));
    attr.type = type;
    attr.config = config;
    attr.size = sizeof(attr);

    int fd = syscall(SYS_perf_event_open, &attr, -1, 0, -1, 0);
    if (fd == -1) { perror("perf_event_open"); exit(1); }
    return fd;
}

static uint64_t read_counter(int fd) {
    uint64_t value;
    if (read(fd, &value, sizeof(value)) != sizeof(value)) {
        perror("read"); exit(1);
    }
    return value;
}

static volatile sig_atomic_t running = 1;
static void on_sigint(int sig) { (void)sig; running = 0; }

int main(void) {
    uint32_t type   = read_long("type");
    uint64_t config = read_long("events/energy-pkg");
    double   scale  = read_scale("events/energy-pkg.scale");

    int fd = perf_open(type, config);

    signal(SIGINT, on_sigint);

    uint64_t start = read_counter(fd);
    uint64_t prev  = start;

    printf("Pomiar energii (Ctrl+C aby zakonczyc)\n");


    while (running) {
        sleep(1);
        uint64_t now = read_counter(fd);

        double joules = (now - prev) * scale;
        prev = now;

        printf("Srednia moc: %.2f W\n", joules);
    }

    uint64_t end = read_counter(fd);
    double total = (end - start) * scale;
    printf("\nLaczna zuzyta energia: %.2f J\n", total);

    close(fd);
    return 0;
}