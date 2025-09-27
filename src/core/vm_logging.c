#include "vm_logging.h"
#include <stdio.h>

void log_operation(const char *log_file, vm_wipe_operation_t *op) {
    FILE *f = fopen(log_file, "a");
    if (f == NULL) {
        return;
    }

    fprintf(f, "Wipe Operation Log\n");
    fprintf(f, "------------------\n");
    fprintf(f, "Device: %s\n", op->device->device_path);
    fprintf(f, "Status: %d\n", op->status);
    // Add more details to the log

    fclose(f);
}

