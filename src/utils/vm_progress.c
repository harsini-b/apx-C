#include "vm_progress.h"
#include <stdio.h>

void display_progress(vm_wipe_operation_t *op) {
    printf("Wipe progress: %.2f%%\n", op->progress_percent);
}

