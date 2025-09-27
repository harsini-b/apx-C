#include "vm_wiping_engine.h"
#include <stdio.h>

void wipe_device(vm_wipe_operation_t *op) {
    printf("Wiping device: %s\n", op->device->device_path);
    // This is where the main wiping logic will go.
    // It will call the appropriate wiping functions based on the device type and method.
    op->status = WIPE_STATUS_COMPLETED;
}

