+++
title = "M4 Series hardware blocks"
summary = "Device-tree nodes of the M4 Series and which of them an OpenBoot driver binds."
status = "draft"
facts_source = "own-hw"
last_verified = "not verified"
+++


This page is generated from a sanitised copy of the device tree of a real machine and from the component table the firmware's analyzer uses (`openboot/src/devcomp.c`). It lists node names and compatible strings and a status. It lists no register addresses.

A node is **bound** when its compatible string equals a version that an existing driver accepts and the node has a readable `reg` property. That says a driver exists for the string. It does not say that the block is powered, enabled or working: the device tree has no status property. Whether a block works is on the [status page](status.md).

## T8132 (M4)

| Result | Nodes |
|---|---|
| Nodes below `/arm-io` with a compatible | 281 |
| A driver accepts the compatible (bound) | 43 |
| Version not accepted, or no readable `reg` | 1 |
| Compatible not in the component table | 237 |
| Needed blocks (aic, dart, mcc) | all present |

### Bound nodes

| Node | Compatible | Component | Accepted in |
|---|---|---|---|
| `/arm-io/aic` | `aic,3` | aic | `aic.c` |
| `/arm-io/aop-spmi0` | `aapl,spmi` | aapl-spmi | `tps6598x.c` |
| `/arm-io/apcie` | `apcie,t8132` | apcie | `pcie.c` |
| `/arm-io/atc-phy0` | `atc-phy,t8132` | atc-phy | `kboot_atc.c` |
| `/arm-io/atc-phy1` | `atc-phy,t8132` | atc-phy | `kboot_atc.c` |
| `/arm-io/dart-acio0` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-acio1` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-ane` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-aop` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-apcie0` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-apciec0` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-apciec1` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-apr` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-avd` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-ave` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-dcp` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-dcpext0` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-dcpext1` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-disp0` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-dispext0` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-dispext1` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-isp` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-jpeg0` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-jpeg1` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-mtp` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-pmp` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-scaler` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-sep` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-sio` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-usb0` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/dart-usb1` | `dart,t8110` | dart | `dart.c` |
| `/arm-io/i2c1` | `i2c,t8101` | i2c | `tps6598x.c` |
| `/arm-io/i2c2` | `i2c,t8101` | i2c | `tps6598x.c` |
| `/arm-io/i2c3` | `i2c,t8101` | i2c | `tps6598x.c` |
| `/arm-io/mcc` | `mcc,t8132` | mcc | `mcc.c` |
| `/arm-io/nub-spmi-a0` | `aapl,spmi` | aapl-spmi | `tps6598x.c` |
| `/arm-io/nub-spmi-a0/hpm0` | `usbc,sn201202x,spmi` | usbc | `tps6598x.c` |
| `/arm-io/nub-spmi-a0/hpm1` | `usbc,sn201202x,spmi` | usbc | `tps6598x.c` |
| `/arm-io/nub-spmi-a0/hpm5` | `usbc,sn201202x,spmi` | usbc | `tps6598x.c` |
| `/arm-io/nub-spmi-a1` | `aapl,spmi` | aapl-spmi | `tps6598x.c` |
| `/arm-io/nub-spmi0` | `aapl,spmi` | aapl-spmi | `tps6598x.c` |
| `/arm-io/nub-spmi1` | `aapl,spmi` | aapl-spmi | `tps6598x.c` |
| `/arm-io/qspi/spinor/anvram` | `nvram,nor` | nvram | `bootmac.c` |

### Nodes a driver does not accept as they are

| Node | Compatible | Component | Reason |
|---|---|---|---|
| `/arm-io/sart-ans` | `sart,coastguard` | sart | the family is known but no listed version matches |

### Compatibles not in the analyzer's component table

First compatible of each node that no row of the component table matches, with the number of nodes. This is not a list of blocks without a driver: the analyzer looks at compatible strings only, and the code reaches much of the working hardware (the display coprocessor, the GPU, the USB controllers, the input coprocessor and others) by a fixed path instead. The last column counts the nodes whose full path appears as a string literal in `openboot/src`. A node can also be reached by a name or a relative path that this scan does not see, so an empty cell is not proof that nothing uses the node. Node names are not listed.

| Compatible | Nodes | Named by path in the code |
|---|---|---|
| `iommu-mapper` | 90 | 2 |
| `iop-nub,rtbuddy-v2` | 12 | 4 |
| `iop,ascwrap-v6` | 10 | 6 |
| `atc-dpin,t8132` | 4 | 2 |
| `audio-control,sn012776` | 4 |  |
| `gpio,t8101` | 4 | 1 |
| `iop-adma-stream,mca` | 4 |  |
| `pciec-bridge` | 4 | 4 |
| `wlan-pcie,bcm4387` | 4 |  |
| `dcp-expert-v1` | 3 |  |
| `acio` | 2 | 2 |
| `admac,t8132` | 2 |  |
| `apcie-bridge` | 2 |  |
| `apciec,t8132` | 2 | 2 |
| `atc-dpphy,t8132` | 2 |  |
| `atc-dpxbar,t602x` | 2 | 2 |
| `atcrt` | 2 |  |
| `audio-data,external` | 2 |  |
| `iop,mxwrap-acio` | 2 | 2 |
| `iop-adma-stream,leap` | 2 |  |
| `iop-audio,aop-service` | 2 |  |
| `iop-audio,controller` | 2 |  |
| `jpeg,t8101` | 2 |  |
| `pciec-apiodma,t6020` | 2 |  |
| `pmu,spmi` | 2 |  |
| `smc-charger-util` | 2 |  |
| `spi-1,spimc` | 2 |  |
| `usb-drd,t8132` | 2 | 2 |
| `AppleDebugCPU` | 1 |  |
| `aapl,dock-channels` | 1 | 1 |
| `aes,s8000` | 1 |  |
| `aft,t8120` | 1 |  |
| `aht-hibernator` | 1 |  |
| `ane,t8020` | 1 | 1 |
| `aod,t8101` | 1 |  |
| `apple-processor-trace,t8132` | 1 |  |
| `apr,i0` | 1 |  |
| `audio-control,cs42l84` | 1 |  |
| `audio-data,audio-loopback` | 1 |  |
| `audio-data,cs42l84` | 1 |  |
| `audio-data,cs42l84-input` | 1 |  |
| `audio-data,sn012776` | 1 |  |
| `avd,t8103` | 1 |  |
| `ave2` | 1 |  |
| `biosensor,mesa` | 1 |  |
| `bluetooth,n88` | 1 | 1 |
| `btm,phone` | 1 |  |
| `clpc,t8132` | 1 |  |
| `diagnostic-data,format1` | 1 |  |
| `disp0,t8132` | 1 | 1 |
| `dispext0,t8132` | 1 |  |
| `dispext1,t8132` | 1 |  |
| `display-crossbar,t8132` | 1 |  |
| `dockchannel,t8002` | 1 |  |
| `dwi,t8101` | 1 |  |
| `error-handler,t8132` | 1 | 1 |
| `event-log-handler,t8101` | 1 |  |
| `fillmore,bt` | 1 |  |
| `fpwm,s5l8920x` | 1 |  |
| `gpu,t8132` | 1 | 1 |
| `hid-transport,mux` | 1 |  |
| `iboot,boot` | 1 |  |
| `iommu-mapper,gfx` | 1 |  |
| `iop,exclave-sep-manager` | 1 |  |
| `iop-audio,client-manager-device` | 1 |  |
| `iop-audio,io-buffer-device` | 1 |  |
| `iop-audio,lp-mic-device` | 1 |  |
| `iop-audio,vt-device` | 1 |  |
| `iop-nub,sep` | 1 |  |
| `iop-sep,ascwrap-v6` | 1 | 1 |
| `isp,isp-generic-1` | 1 | 1 |
| `nfc,primary,gpio` | 1 |  |
| `nfc,primary,spmi` | 1 |  |
| `nor-flash,spi` | 1 | 1 |
| `parade,DP855` | 1 |  |
| `pcie-apiodma,t6020` | 1 |  |
| `pmgr1,t8132` | 1 | 1 |
| `pmgrtools` | 1 |  |
| `ppm,passthrough` | 1 |  |
| `ptd,v1` | 1 |  |
| `pwm,s5l8920x` | 1 |  |
| `qspi,qspimc` | 1 | 1 |
| `scaler,t8101` | 1 |  |
| `secure-repair,1` | 1 |  |
| `sio-dma-controller` | 1 |  |
| `smc-pmu` | 1 |  |
| `smc-tempsensor` | 1 |  |
| `soc-tuner,t8132` | 1 |  |
| `uart-1,samsung` | 1 | 1 |
| `wdt,t8132` | 1 | 1 |
