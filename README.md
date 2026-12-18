# mchp-fpga-solns-linux-prebuilts

Prebuilt Linux binaries and SDKs (shared libraries + public headers) for
Microchip FPGA solutions. Each solution lives under its own directory tree,
so multiple solutions/apps can be added over time without affecting the
others.

## Layout

```
<solution>/<component>/
    app/    prebuilt demo application binaries
    sdk/
        include/   public headers
        libs/      prebuilt shared libraries (.so)
```

Each `app/` directory has its own `README.md` with a short description and
a pointer to the full documentation (usage, command reference,
troubleshooting) maintained in the corresponding application source repo.

## Available solutions

- [`pon/gpon`](pon/gpon) - GPON OLT MAC SDK and the `mchp-gpon-olt-demo`
  application. See [pon/gpon/app/README.md](pon/gpon/app/README.md).

Additional solutions will be added as new top-level directories alongside
`pon/`.

## License

Each solution carries its own `LICENSE` file. `pon/gpon` is MIT licensed,
Copyright (c) 2026 Microchip Technology Inc. and its subsidiaries - see
[pon/gpon/LICENSE](pon/gpon/LICENSE).
