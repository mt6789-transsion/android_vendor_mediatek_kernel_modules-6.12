# Mali r54p1 JM for the X6837 Linux 6.12 port

This is the `r54p1-12eac0` Job Manager driver, not a userspace GLES/Vulkan
driver update. It builds as `mali_kbase_mt6789.ko`. The older r32p1 tree and
its local compatibility changes are retained untouched.

## Source and attribution

- Reference: https://github.com/idabgsram/android_kernel_inoi_a75
- Branch: `inoia75-618-r19`
- Source snapshot: `2e1db6d5374acb7bc490e0090dce00f52a5719fd`
- Reference author: Guzram <idabgsram@gmail.com>
- Imported paths: `inoia75/modules/mali_kbase_r54/` and headers under
  `inoia75/modules/include/drivers/gpu/mediatek/gpu_mali/mali_avalon/r54p1/`.
- The reference's BUILD.bazel identifies the driver as originating from
  MindOne Android 16 / Linux 6.12. That is a reference claim; an independent
  original Arm/MindOne release snapshot was not fetched for this port.
- Arm and MediaTek SPDX/license and copyright notices are preserved as
  supplied. Compatibility headers under `include/inoia75/` retain their
  upstream identifiers and are selected for Linux 6.12 by version checks.

The precise file-by-file import hashes and adaptations are recorded in
`X6837-kernel/work/gpu-r54p1-20261204/`.

## Integration

- `Kbuild` compiles only the JM source set with `MALI_USE_CSF=0`.
- Uses the existing X6837 `gpufreq_v2_legacy` interface and GED providers;
  the INOI stock-GED compatibility stubs are not used.
- Restores the real dual-commit and GPU timer hooks exported by this port.
- MT6789 power callbacks come from this workspace's existing r32p1 port,
  adapted to the newer `mtk_platform_pm_init/term` lifecycle. The existing
  no-power-off bringup workaround remains; no INOI CPU-QoS or GPU power
  cycling policy is imported. This preserves a known limitation, not a
  power-management validation or battery-life improvement.
- The thermal callback returns success separately from its power output,
  as required by the Linux devfreq cooling interface.
- Includes the actual target kernel's `drivers/devfreq/governor.h`, rather
  than a copied private header from another kernel.
- No GPU OPP, voltage, clock limit, or thermal limit table is changed.

From the workspace root:

```sh
bash tools/build_mali.sh
```

This reuses `out_c23` and `device_modules/Module.symvers`. `OUT` and `JOBS`
can override the defaults. It builds in this driver directory and does not
replace a packaged prebuilt, modify an image, or contact a device.

## Limits

The JM API negotiates old 11.31 clients down from the new 11.46 maximum.
Common ioctl encodings and the tested job layouts match r32p1, but several
old ioctl definitions are absent. Full GLES/Vulkan and profiler compatibility
requires runtime verification with the X6837 userspace libraries. This tree
has not been loaded or flashed to a device, and no performance result is
claimed.
