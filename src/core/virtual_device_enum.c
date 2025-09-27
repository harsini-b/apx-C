#include "virtual_device_enum.h"
#include <string.h>

int enumerate_virtual_devices(vm_storage_device_t devices[], int max_devices) {
    // In a real implementation, we would scan /dev/sd*, /dev/vd*, etc.
    // For this example, we'll just hardcode one device.
    if (max_devices > 0) {
        vm_storage_device_t *dev = &devices[0];
        strcpy(dev->device_path, "/dev/vda");
        strcpy(dev->model, "Virtual Disk");
        strcpy(dev->serial, "1234567890");
        strcpy(dev->hypervisor, "KVM");
        dev->capacity = 10ULL * 1024 * 1024 * 1024; // 10 GB
        dev->sector_size = 512;
        dev->type = VM_DEVICE_TYPE_SSD;
        dev->is_virtual = true;
        dev->is_thin_provisioned = false;
        dev->supports_discard = true;
        dev->has_virtual_hpa = false;
        dev->has_virtual_dco = false;
        strcpy(dev->vm_disk_file, "/var/lib/libvirt/images/vm1.qcow2");
        return 1;
    }
    return 0;
}
