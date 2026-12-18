# CAN-boot

## Directory structure

```text
can_boot/
├── boot/
│   ├── include/
│   └── src/
├── dfu/
│   ├── include/
│   └── src/
└── lib/
    ├── CMSIS/
    └── STM32_HAL/
```

- **boot/** — Holds the main bootloader logic, including swapping the two application partitions. The logic is designed to tolerate power failures and automatically recover from faulty firmware images.
- **dfu/** — Holds the application-level device firmware update logic. This includes receiving firmware images over CAN, verifying that the image fits in flash, and checking image integrity using CRC32 checksums.
- **lib/** — Holds the CMSIS and STM32 HAL libraries.

The `boot/` and `dfu/` directories each contain header files in `include/` and implementation files in `src/`.
