# Microchip FPGA Solutions Linux Prebuilts

This repository contains prebuilt Linux libraries (along with corresponding public headers)
and binaries for Microchip FPGA solutions.

## Layout

```
<solution-domain>/<solution>/
    app/    prebuilt demo application binaries
    sdk/
        include/   public headers
        libs/      prebuilt shared libraries (.so)
```

Each top-level subdirectory will have its own README.md, for example, in [pon/gpon/app](pon/gpon/app/) and [pon/gpon/sdk](pon/gpon/sdk/).

Additional solutions will be added as new top-level directories alongside `pon/`.

## Available solutions

- [`pon/gpon`](pon/gpon) - GPON OLT MAC SDK and the `mchp-gpon-olt-demo`
 application. Refer to [pon/gpon/app/README.md](pon/gpon/app/README.md) for details.


## License

Each solution carries its own `LICENSE` file. For example, pon/gpon is MIT licensed:
Copyright (c) 2026 Microchip Technology Inc. and its subsidiaries - see
[LICENSE](pon/gpon/LICENSE).
