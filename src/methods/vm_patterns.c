#include "vm_patterns.h"
#include <string.h>

vm_wipe_pattern_t get_wipe_pattern(wipe_method_id_t method_id) {
    vm_wipe_pattern_t pattern;
    pattern.pattern_id = method_id;
    pattern.passes = 1;
    pattern.vm_optimized = true;
    pattern.handles_thin_provisioning = true;

    switch (method_id) {
        case METHOD_DOD_5220_22_M:
            strcpy(pattern.description, "DoD 5220.22-M");
            pattern.passes = 3;
            break;
        case METHOD_GUTMANN:
            strcpy(pattern.description, "Gutmann");
            pattern.passes = 35;
            break;
        default:
            strcpy(pattern.description, "Default pattern");
            break;
    }

    return pattern;
}
