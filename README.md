# APX Wiping Engine: Virtual Machine Sanitization

APX is a specialized, high-security data wiping engine engineered in C for virtual machine environments, with a primary focus on Ubuntu VM deployments. It is designed to meet the rigorous standards of NIST SP 800-88 for media sanitization, providing a robust solution for the complete and irreversible erasure of data within virtualized storage systems.

The engine is uniquely VM-aware, capable of detecting the underlying hypervisor (VMware, VirtualBox, KEMU/KVM, Hyper-V) and tailoring its operations to the specific virtual hardware and storage configurations. It goes beyond standard disk wiping to address VM-specific storage artifacts, including virtual disk files (VMDK, VDI, QCOW2, VHD), emulated Host Protected Areas (HPA), and Device Configuration Overlays (DCO).

## Core Features

-   **VM-Aware & Cross-Hypervisor**: Natively detects and adapts to VMware, VirtualBox, KVM, and Hyper-V environments.
-   **NIST-Compliant**: Implements NIST SP 800-88 guidelines for secure media sanitization.
-   **Comprehensive Wiping**: Supports both HDD overwriting patterns (DoD 5220.22-M, Gutmann) and SSD secure erase commands (ATA Secure Erase, NVMe Sanitize).
-   **Virtual Hidden Area Sanitization**: Specialized modules to detect and wipe emulated HPA/DCO, VM snapshots, and other metadata areas.
-   **Optimized for Ubuntu VMs**: Fine-tuned for execution within Ubuntu LTS (18.04+) virtual machines, leveraging Linux-native system calls and filesystem interactions.
-   **Advanced Safety Mechanisms**: Includes critical safety features like dry-run mode, device locking, and hypervisor-specific snapshot detection to prevent accidental data loss.
-   **Detailed Audit Logging**: Generates comprehensive, tamper-evident logs suitable for compliance and verification.

## Technical Specifications

### VM-Aware Device & Environment Detection

The engine intelligently identifies its execution environment:

-   **Hypervisor Detection**: Parses `/proc/cpuinfo` and DMI information (`/sys/class/dmi/id/`) to identify the host hypervisor.
-   **Virtual Disk Enumeration**: Scans for and profiles virtual block devices (e.g., `/dev/sda`, `/dev/vda`), identifying their type (virtio-blk, virtio-scsi), and characteristics.
-   **Storage Type Identification**: Differentiates between virtual HDD and SSDs and detects thin vs. thick provisioning to optimize I/O operations.

### Sanitization Methods

APX provides a multi-faceted approach to data destruction:

-   **HDD Overwriting**:
    -   **DoD 5220.22-M**: A 3-pass overwrite standard.
    -   **Gutmann**: A 35-pass method for maximum security.
    -   **Random & Zero-Fill**: Flexible single-pass overwrites.
-   **SSD Secure Erase**:
    -   **ATA Secure Erase / Enhanced Secure Erase**: For SATA-based SSDs.
    -   **NVMe Format / Sanitize**: For NVMe-based SSDs, leveraging hardware-based crypto-erase where available.
-   **VM-Specific Sanitization**:
    -   **Hidden Areas**: Targets emulated HPA/DCO, snapshot remnants, and hypervisor-specific metadata.
    -   **Memory**: Wipes VM RAM dumps and swap files.

## Command-Line Interface

The engine is controlled via a powerful and intuitive CLI:

| Option | Short | Description |
| --- | --- | --- |
| `--list` | `-l` | List all detected virtual storage devices. |
| `--device <path>` | `-d` | Target a specific virtual device for wiping. |
| `--method <method>` | `-m` | Specify the wiping method (e.g., `dod`, `gutmann`, `nvme_sanitize`). |
| `--verify` | `-v` | Perform a sector-by-sector verification pass after wiping. |
| `--dry-run` | | Simulate the wiping operation without modifying data. |
| `--log <file>` | | Redirect detailed audit logs to a specified file. |
| `--vm-complete` | | Execute a complete VM sanitization, including all hidden areas and memory. |
| `--thin-aware` | | Optimize write patterns for thin-provisioned virtual disks. |

**Full command list:**

```bash
./apx_wiper --help
```

## Building from Source

### Prerequisites

-   GCC and standard C development libraries
-   `make` build utility

### Compilation

1.  **Clone the repository:**
    ```bash
    git clone https://github.com/your-username/apx.git
    cd apx
    ```
2.  **Build the engine:**
    ```bash
    make
    ```
    The build process compiles the engine into the `apx_wiper` executable.

## Example Usage

**WARNING**: These operations are destructive and will result in permanent data loss. Proceed with extreme caution.

1.  **List Detectable Virtual Disks**:
    ```bash
    sudo ./apx_wiper --list
    ```
2.  **Wipe a Virtual Disk using DoD 5220.22-M**:
    ```bash
    sudo ./apx_wiper --device /dev/sda --method dod --verify
    ```
3.  **Perform a Complete Sanitization of a VM (including hidden areas)**:
    ```bash
    sudo ./apx_wiper --vm-complete --method nvme_sanitize --force
    ```
4.  **Perform a Dry Run to Preview Operations**:
    ```bash
    sudo ./apx_wiper --device /dev/vda --method gutmann --dry-run
    ```

## Project Structure

The codebase is organized into a modular architecture to isolate core logic, sanitization methods, and hypervisor-specific handlers.

```
apx-wiping-engine/
├── src/
│   ├── core/            # Core engine logic (VM detection, orchestration)
│   ├── methods/         # Wiping algorithms (HDD, SSD, patterns)
│   ├── vm_specific/     # Hypervisor-specific handlers (VMware, VirtualBox, KVM)
│   ├── hidden_areas/    # Logic for HPA, DCO, and metadata sanitization
│   └── utils/           # Utilities (error handling, logging, progress)
├── include/             # Header files
├── tests/               # Unit and integration test suite
└── Makefile
```

## Contributing

Contributions are welcome. Please fork the repository, create a feature branch, and submit a pull request for review.

## License

This project is licensed under the MIT License. See the `LICENSE` file for details.
