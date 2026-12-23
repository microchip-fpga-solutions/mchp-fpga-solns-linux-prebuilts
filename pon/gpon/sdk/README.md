# GPON OLT MAC SDK

Microchip's GPON-SDK provides easy-to-use userspace APIs for Microchip's GPON OLT MAC IP.
The SDK interacts with the OLT MAC IP through an underlying [GPONOLTMAC DRIVER](https://github.com/microchip-fpga-solutions/linux4polarfire/tree/linux-6.18-mchp%2Bfpga%2B2026.04/drivers/net/pon/microchip/gponoltmac) in the kernel.

This directory contains Prebuilt shared libraries and public headers for the
Microchip PolarFire GPON OLT MAC solution. They may be used to build custom
applications using the GPON SDK, or link them as done by the `mchp-gpon-olt-demo`
application in [../app/](../app).

## Layout

```
sdk/
    include/   public headers (.h)
    libs/      prebuilt shared libraries (.so)
```

## Libraries (`libs/`)

- `libmchp-gponoltmac-ploam.so` - PLOAM state machine and message handling.
- `libmchp-gponoltmac-omci.so`  - OMCI message composition and dissection.
- `libmchp-gponoltmac-dba.so`   - Dynamic Bandwidth Assignment (DBA).

For usage of these libraries within demo application refer to [README](https://github.com/microchip-fpga-solutions/mchp-fpga-solns-linux-apps/blob/master/gpon/mchp-gpon-olt-demo/README.md).

## Headers (`include/`)

- `microchip-gponoltmac-api.h` - public API of the GPON OLT stack; the
  main header to include when building against this SDK.
- `microchip-gponoltmac-omci_msg.h` - C API to compose ITU-T G.988 OMCI
  Baseline message set frames.
- `microchip-gponoltmac-omci_me.h` - ITU-T G.988 OMCI Managed Entity /
  attribute macro table.
- `microchip-gponoltmac-omci_attr_table.h` - per-ME attribute table
  (name/size/access per attribute index), used to decode OMCI message
  content.
- `microchip-gponoltmac-omci_classid_names.h` - ME class ID to name
  lookup table.
- `microchip-gponoltmac-omci_table_rows.h` - hand-curated byte-level
  field layouts for OMCI table-attribute rows that are safely
  byte-aligned, unlike the other headers above. Sourced from ITU-T
  G.988 doc comments, cross-checked for byte-alignment; entries with
  bit-packed or ambiguous layouts are intentionally excluded.

For the full API reference, refer to the comments in `include/microchip-gponoltmac-api.h`. 
For application usage built on top of this ,refer to [README](https://github.com/microchip-fpga-solutions/mchp-fpga-solns-linux-apps/blob/master/gpon/mchp-gpon-olt-demo/README.md).


## Kernel Driver
The SDK Libraries communicate with kernel driver mchp_gponoltmac, refer to [GPONOLTMAC DRIVER](https://github.com/microchip-fpga-solutions/linux4polarfire/tree/linux-6.18-mchp%2Bfpga%2B2026.04/drivers/net/pon/microchip/gponoltmac).

