+++
title = "M4 Series status"
summary = "Feature support of the M4 Series: which hardware blocks work, per device, with footnotes."
status = "draft"
facts_source = "own-hw"
last_verified = "not verified"
+++


This page lists the state of each hardware block on the devices of the M4 Series that have a descriptor. The status words are defined in [Status words](../hardware/status-words.md). Statements come from the hardware results and from the code in the tree. The project gives no ETAs.

## Devices

| Device | SoC | Chip id | Board id | Tier |
|---|---|---|---|---|
| [Mac16,12 (J713)](devices/t8132-j713.md) | T8132 (M4) | `0x8132` | `0x2c` | experimental |

## Feature matrix

Each row is a hardware block or function. A footnote number follows the status when the page has something to add.

| Feature | Mac16,12 (J713) |
|---|---|
| Descriptor tier | experimental |

### Boot and initialisation

| Feature | Mac16,12 (J713) |
|---|---|
| [Boot image at EL2](boot.md) | - |
| [UEFI firmware and Windows Setup](boot.md) | - |
| [Guest SMP](boot.md) | - |
| [Boot menu and persistent settings](../boot/menu-and-settings.md) | - |
| [Secure Boot trust set](../drivers/secure-boot.md) | - |

### Platform control

| Feature | Mac16,12 (J713) |
|---|---|
| [Interrupt controller (virtual GICv3)](platform.md) | - |
| [Memory frequency scaling](cpu-power.md) | - |
| [Carveout protection through the device tree](platform.md) | - |

### Coprocessor-backed blocks

| Feature | Mac16,12 (J713) |
|---|---|
| [Display output (through the display coprocessor)](drivers/display.md) | - |
| External displays (two Studio Display XDR through a dock) | - |
| [Built-in keyboard](drivers/input.md) | - |
| [Built-in trackpad in Windows](drivers/input.md) | - |
| [Internal storage](drivers/storage.md) | - |

### I/O

| Feature | Mac16,12 (J713) |
|---|---|
| [USB-C ports](drivers/usb-c.md) | - |
| [USB4 and Thunderbolt](drivers/usb-c.md) | - |
| [Wi-Fi](drivers/wifi.md) | - |
| [Bluetooth](drivers/bluetooth.md) | - |
| [GPU (Windows display driver and Direct3D)](drivers/gpu.md) | - |

### Debug and tooling

| Feature | Mac16,12 (J713) |
|---|---|
| [OBLink debug link over plain USB](../oblink/overview.md) | - |

## Notes

No notes.
