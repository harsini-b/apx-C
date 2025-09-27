#include <stdio.h>
#include <string.h>
#include "../include/apx.h"
#include "core/vm_detection.h"
#include "core/virtual_device_enum.h"
#include "core/vm_wiping_engine.h"

void print_usage() {
    printf("Usage: apx_wiper [options]\n");
    printf("Options:\n");
    printf("  -l, --list              List all detected virtual storage devices\n");
    printf("  -d, --device <path>     Target specific virtual device\n");
    printf("  -m, --method <method>   Wiping method (dod, gutmann, random, vm-optimized)\n");
    printf("  -v, --verify            Verify wiping completion\n");
    printf("  -f, --force             Skip confirmation prompts\n");
    printf("  -q, --quiet             Minimal output\n");
    printf("  --dry-run               Show what would be done without executing\n");
    printf("  --log <file>            Log file path\n");
    printf("  --vm-complete           Complete VM wipe including all hidden areas\n");
    printf("  --wipe-hpa              Force wipe virtual HPA areas\n");
    printf("  --wipe-dco              Force wipe virtual DCO areas\n");
    printf("  --wipe-memory           Wipe VM memory dumps and swap\n");
    printf("  --hypervisor <type>     Override hypervisor detection\n");
    printf("  --thin-aware            Optimize for thin-provisioned disks\n");
    printf("  --vm-metadata           Include VM configuration metadata wiping\n");
}

int main(int argc, char *argv[]) {
    cli_options_t options = {0};

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--list") == 0) {
            options.list_devices = true;
        } else if (strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--device") == 0) {
            if (i + 1 < argc) {
                options.device_path = argv[++i];
            }
        }
        // Add parsing for other options...
    }

    if (options.list_devices) {
        vm_storage_device_t devices[10];
        int count = enumerate_virtual_devices(devices, 10);
        for (int i = 0; i < count; i++) {
            printf("Device: %s\n", devices[i].device_path);
        }
    } else if (options.device_path) {
        vm_storage_device_t device;
        strcpy(device.device_path, options.device_path);

        vm_wipe_operation_t op = {0};
        op.device = &device;
        
        wipe_device(&op);
    } else {
        print_usage();
    }

    return 0;
}