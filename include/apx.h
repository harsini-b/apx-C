#ifndef APX_H
#define APX_H

#include <stdint.h>
#include <stdbool.h>
#include <time.h>

// --- Enumerations ---

typedef enum {
    VM_DEVICE_TYPE_UNKNOWN,
    VM_DEVICE_TYPE_HDD,
    VM_DEVICE_TYPE_SSD,
    VM_DEVICE_TYPE_NVME,
} vm_device_type_t;

typedef enum {
    WIPE_STATUS_NOT_STARTED,
    WIPE_STATUS_IN_PROGRESS,
    WIPE_STATUS_COMPLETED,
    WIPE_STATUS_FAILED,
    WIPE_STATUS_VERIFYING,
    WIPE_STATUS_STOPPED
} vm_wipe_status_t;

typedef enum {
    METHOD_DOD_5220_22_M,
    METHOD_GUTMANN,
    METHOD_RANDOM,
    METHOD_ZERO_FILL,
    METHOD_SECURE_ERASE,
    METHOD_ENHANCED_SECURE_ERASE,
    METHOD_NVME_FORMAT,
    METHOD_NVME_SANITIZE
} wipe_method_id_t;


// --- Core Data Structures ---

typedef struct {
    char device_path[256];
    char model[128];
    char serial[64];
    char hypervisor[64];         // VMware, VirtualBox, KVM, etc.
    uint64_t capacity;
    uint32_t sector_size;
    vm_device_type_t type;       // Virtual HDD, Virtual SSD, etc.
    bool is_virtual;
    bool is_thin_provisioned;
    bool supports_discard;       // VM trim/discard support
    bool has_virtual_hpa;
    bool has_virtual_dco;
    char vm_disk_file[512];      // Path to VMDK/VDI/QCOW2 file if accessible
} vm_storage_device_t;

typedef struct {
    uint32_t pattern_id;
    uint8_t *data;
    size_t length;
    uint32_t passes;
    bool vm_optimized;           // Optimized for virtual storage
    bool handles_thin_provisioning;
    char description[128];
} vm_wipe_pattern_t;

typedef struct {
    vm_storage_device_t *device;
    vm_wipe_pattern_t *pattern;
    uint64_t sectors_wiped;
    uint64_t total_sectors;
    uint64_t vm_metadata_wiped;  // VM-specific metadata areas
    double progress_percent;
    time_t start_time;
    time_t estimated_completion;
    vm_wipe_status_t status;
    bool hpa_wiped;
    bool dco_wiped;
    bool memory_wiped;
} vm_wipe_operation_t;

typedef struct {
    char hypervisor_name[64];
    char version[32];
    bool supports_secure_wipe;
    bool has_hpa_emulation;
    bool has_dco_emulation;
    uint32_t max_virtual_disks;
} vm_environment_t;

typedef struct {
    const char *device_path;
    const char *log_file;
    wipe_method_id_t method;
    int passes;
    bool list_devices;
    bool verify;
    bool force;
    bool quiet;
    bool dry_run;
    bool vm_complete;
    bool wipe_hpa;
    bool wipe_dco;
    bool wipe_memory;
    const char *hypervisor;
    bool thin_aware;
    bool vm_metadata;
} cli_options_t;


#endif // APX_H