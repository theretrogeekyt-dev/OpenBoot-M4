+++
title = "Apple M4 Series"
summary = "The M4 Series in OpenBoot: SoCs, devices with a descriptor, support tier and the pages of this generation."
status = "draft"
facts_source = "own-code"
last_verified = "not verified"
+++


This is the entry page of everything that is specific to the M4 Series. Generic pages describe mechanisms; the hardware reality of this generation is here.

## SoCs and devices

| SoC | Marketing name | Device | Board id | Tier |
|---|---|---|---|---|
| T8132 | M4 | [Mac16,12 (J713)](devices/t8132-j713.md) | `0x2c` | experimental |

## State in one line

- Mac16,12 (J713): 19 nothing known (-) (19 features). Details on the [status page](status.md).

## Pages of this generation

| Page | Content |
|---|---|
| [Status](status.md) | feature matrix per device |
| [Hardware blocks](hardware.md) | device-tree nodes and the drivers that bind them |
| [Boot and bring-up](boot.md) | what the boot path does on this generation |
| [Platform blocks](platform.md) | interrupt controller, IOMMU, memory controller, coprocessors |
| [CPU and power](cpu-power.md) | cores, frequency, memory scaling, thermal |
| [Input](drivers/input.md) | driver stream |
| [Storage](drivers/storage.md) | driver stream |
| [USB-C](drivers/usb-c.md) | driver stream |
| [Wi-Fi](drivers/wifi.md) | driver stream |
| [Bluetooth](drivers/bluetooth.md) | driver stream |
| [GPU](drivers/gpu.md) | driver stream |
| [Display](drivers/display.md) | driver stream |
