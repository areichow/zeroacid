# rev11 evaluation build

The rev11 package contains the three pinned Schwung DSP ports and the 9W9
sample files. The status of those samples is described in
`third_party/schwung-9w9/UPSTREAM.md`; the package is for evaluation pending
resolution of their original recording source and redistribution rights.

The clean source tree was built with the `linux-x86-64-rel` and
`cp0-cross-package` presets, without a `.local` directory. The release build
used these dependency sources and tools:

- LVGL v9.5.0, commit `85aa60d18b3d5e5588d7b247abf90198f07c8a63`.
- fmt 10.1.1, commit `f5e54359df4c26b6230fc61d38aa294581393084`.
- miniaudio commit `f40cf03f80cdb7e741d43e53b7e706e8c1394bcf`.
- CardputerZero BSP v0.0.4 archive SHA-256
  `e51b6eb803ed08f450e459efbfe62dd0341440846f3be9d01da861fe6cfdebb0`.
- Arm GNU Toolchain 14.3.rel1 x86_64/aarch64 archive SHA-256
  `ddeaff1ea60d4135acba271b0143d9f5add02b68ab9e9be39672d1965c12e82f`.

The CMake presets and toolchain file provide the build recipe. Supply the
cross compiler on `PATH` and the BSP at `.cache/sdk_bsp-src`, or let the
configure step retrieve the BSP. FetchContent can retrieve LVGL, fmt, and
miniaudio, or their exact checked-out sources can be supplied using
`FETCHCONTENT_SOURCE_DIR_LVGL`, `FETCHCONTENT_SOURCE_DIR_FMT`, and
`FETCHCONTENT_SOURCE_DIR_MINIAUDIO`. The three Schwung cores and their
required sample assets are in this source archive; the local reference
checkouts are needed only for the independent parity scripts.

The built executable contains build-directory paths in diagnostics. A
bit-for-bit reproduction from a different directory has not been verified;
the source archive corresponds to the code used for the package, but matching
package hashes require further reproducible-build work.
