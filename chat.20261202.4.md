# Codex conversation

## User

I'd like you to develop a plan a port of the "miniacid" app for the M5stack Cardputer ADV for the new M5stack Cardputer Zero (aka Zero). The Cardputer an ESP32-based embedded device with a DAC. The Zero is a more powerful device running Linux on a Raspberry Pi CM0 module. 

The current repo `~/dev/zeroacid` is a barebones template C/C++ app for the Zero. We can use this as a starting point. 

In ~/dev/zeroacid/.local/miniacid you will find the sources for the Cardputer ADV for the miniacid app.

The goal is:
- a zeroacid app that runs directly from the M5stack launcher/home screen
- a .deb package that we can distribute for other people to download and use on their Zero

You're in the planning role. I will open another thread for implementation - I'll call the Implementer "Imp".

Plan first - implementation once we have a solid plan for how we're going to do this. Once we have a solid plan, give me prompts to feed Imp.

## Assistant

I’ll trace how miniacid handles audio, input, display, and storage, then check how the Zero template builds and launches. I’ll use the CardputerZero peripheral, UI, customization, and release skills to ground the plan and Imp’s prompts in both trees.

## Activity

    $ for f in .agents/skills/*/SKILL.md; do cat "$f"; done
    ---
    name: cardputerzero-package-release
    description: Configure, build, verify, package, deploy, or prepare upload metadata for the CardputerZero Template application. Use for CMake presets, aarch64 Debian artifacts, app-builder.json matching, and release diagnostics; do not use for ordinary source edits.
    ---
    
    # CardputerZero Package Release
    
    Produce a release artifact that matches the final upload contract. Read
    [references/release-contract.md](references/release-contract.md) before packaging or upload work.
    
    ## Workflow
    
    1. Inspect `git status` and preserve existing changes. Never clean caches or build directories as
       a first response to a build failure.
    2. Select an existing configure/build preset for the current host. Use
       `cmake --workflow --preset cp0-cross-package` for the complete aarch64 Debian flow.
    3. Treat configure-time downloads of LVGL or the BSP as network operations and surface them when
       the environment requires authorization.
    4. Confirm the output is an ARM64 Debian package, not a desktop executable labeled as ARM64.
    5. Run the manifest validator before upload:
    
       ```sh
       cmake -P .agents/skills/cardputerzero-package-release/scripts/validate_app_builder.cmake
       ```
    
       When a package exists, also pass its path:
    
       ```sh
       cmake -DPACKAGE_FILE=dist/<package>.deb \
         -P .agents/skills/cardputerzero-package-release/scripts/validate_app_builder.cmake
       ```
    
    6. Inspect the package with `dpkg-deb -f` and `dpkg-deb -c` when available. Verify executable,
       config, assets, APPLaunch entry, optional service, version, and architecture.
    7. Update `app-builder.json` only when the feature set and release artifact are final. Its paths
       must resolve from the repository root and its permissions must describe shipped behavior.
    8. Stop after producing and validating artifacts unless the user explicitly requested deployment
       or upload. Use the provided uploader and credentials only when they are actually available; do
       not invent an upload command or destination.
    
    ## Failure Handling
    
    - Report the failing phase: configure, compile, link, package, manifest validation, deploy, or
      upload.
    - Do not delete `.cache/`, `build/`, or `dist/` without a demonstrated need and explicit approval.
    - Do not deploy to a device until the remote user, host, directory, and exact package are known.
    
    ---
    name: cardputerzero-peripherals
    description: Explain or integrate CardputerZero display, keyboard, camera, audio, IMU, network, Bluetooth, GPIO, I2C, SPI, UART, USB, HDMI, IR, power, backlight, and device-status APIs using repository-contained interface and lifecycle guidance. Do not infer hardware support from app-builder.json permissions alone.
    ---
    
    # CardputerZero Peripherals
    
    Use the current repository as the source of truth. Read
    [references/peripheral-map.md](references/peripheral-map.md), then load only the bundled reference
    for the requested capability.
    
    ## Portability
    
    - Refer only to files in this Skill or paths relative to the repository root.
    - Do not require another checkout, a sibling repository, a user home directory, or an absolute
      workstation path.
    - Target Linux interfaces such as /dev, /sys, and D-Bus names are runtime contracts, not
      workstation paths. Label them as device-only when explaining them.
    
    ## Source Priority
    
    1. Existing implementation and callers in the current repository.
    2. The matching API pattern and lifecycle guidance bundled under references/.
    3. Current CMake dependency detection and Debian runtime setup in this repository.
    4. The target device's actual interfaces and runtime state when on-device diagnosis is requested.
    
    Bundled API patterns describe known integration shapes. They are not proof that the corresponding
    headers, libraries, kernel nodes, or physical peripherals already exist in the current application.
    
    ## Explain A Peripheral
    
    Describe:
    
    - support status: implemented, reference-pattern, simulated, unknown, or unsupported;
    - the target Linux interface and physical connection;
    - the public C++ API and ownership model;
    - build and runtime dependencies;
    - initialization, normal operation, error handling, and cleanup;
    - desktop behavior versus real-device behavior;
    - a minimal usage sequence based on the bundled reference;
    - package permission and service implications.
    
    ## Integrate A Peripheral
    
    1. Inspect src/platform, its callers, and the relevant CMake/package files before adding code.
    2. Read only the matching bundled reference and reconcile its API pattern with existing repository
       conventions.
    3. Add the smallest platform abstraction and only the required system library or Linux interface.
    4. Provide a desktop implementation or an explicit unsupported result. Never return fake hardware
       success.
    5. Keep blocking I/O and long scans out of the LVGL event path. Define ownership and cancellation
       for sessions, threads, file descriptors, GPIO lines, requests, and callbacks.
    6. Verify the desktop build when applicable and the cp0-cross build for device-only code. Use a
       real device only when requested and available.
    7. Record the required upload permission, but update app-builder.json only during final release
       preparation after the feature is shipped.
    
    ## Safety Boundaries
    
    - Camera and microphone use requires clear user-facing privacy behavior.
    - Confirm board revision, connector, pin, voltage, direction, bus, address, and ownership before
      driving GPIO, I2C, SPI, UART, IR, or external modules.
    - Poweroff, reboot, firmware updates, destructive writes, network transmission, deployment, and
      upload require separate explicit authorization.
    - A header, library, device-tree node, or permission flag alone does not prove that physical
      hardware is present or usable.
    ---
    name: cardputerzero-template-customization
    description: Turn the CardputerZero Template repository into a named application or update its identity, version, icons, configuration paths, package metadata, and documentation consistently. Do not use for ordinary feature work.
    ---
    
    # CardputerZero Template Customization
    
    Use this skill when deriving an application from this template or changing an existing app's
    identity. Read [references/identity-map.md](references/identity-map.md) before editing.
    
    ## Required Inputs
    
    Resolve these values from the user's request or existing product metadata:
    
    - display name;
    - CMake/project and executable name;
    - upload package name;
    - semantic version;
    - config directory and filename;
    - icon basename and store screenshots;
    - description, categories, author, source repository, and license;
    - required permissions and whether a systemd service is needed.
    
    Do not invent public identity, repository URLs, permissions, or upload identifiers. Ask only for
    values that cannot be inferred safely.
    
    ## Workflow
    
    1. Inventory every identity occurrence using the reference map and `rg` before editing.
    2. Update source/build identity first, then runtime paths, package/install metadata, assets, upload
       metadata, deployment patterns, and documentation examples.
    3. Use structured JSON editing for `app-builder.json`. Treat it as the final package-upload
       contract, not as the build system's source of truth.
    4. Rename files only when their names are part of the application contract. Update all callers in
       the same change.
    5. Search for stale template names, old versions, old icon basenames, old config paths, and old
       package patterns.
    6. Configure and build the current host preset, then use the package-release skill to validate a
       release artifact when packaging is in scope.
    
    ## Boundaries
    
    - Preserve the CardputerZero toolchain, MVVM structure, and CMake presets unless the requested
      product actually changes them.
    - Do not rewrite generic third-party license text or rename unrelated demo classes automatically.
    - Do not upload or deploy as part of identity customization.
    
    ---
    name: cardputerzero-ui-feature
    description: Implement or modify CardputerZero Template LVGL screens, widgets, state, navigation, themes, and keyboard interactions while preserving the repository's MVVM and reactive-binding architecture. Do not use for packaging or low-level peripheral integration.
    ---
    
    # CardputerZero UI Feature
    
    Implement UI work in the existing C++17/LVGL 9.5 structure. Read
    [references/architecture.md](references/architecture.md) before changing a screen, widget,
    navigation flow, theme behavior, or shared UI state.
    
    ## Workflow
    
    1. Inspect the current screen, related model/view-model state, reactive bindings, and input routes.
    2. Put durable application state in `src/model`, UI-facing actions and subjects in
       `src/viewmodel`, LVGL objects in `src/view`, and hardware-facing behavior in `src/platform`.
    3. Prefer existing `reactive::bind_*`, `reactive::observe_obj`, theme roles, and shared widgets.
    4. Keep LVGL ownership explicit. Bind observers to LVGL objects when possible and release any
       manually owned observer, timer, input listener, or resource during teardown.
    5. Preserve the 320x170 device viewport, title/navigation regions, light and dark themes, and
       keyboard-only operation.
    6. Build with the current host preset. Run the desktop simulator for visual or interaction work.
    7. Exercise every changed state with keyboard input and verify both themes. For platform-guarded
       code, also configure or build the relevant device preset when its toolchain is available.
    
    ## Boundaries
    
    - Do not place business state directly in LVGL callbacks when it belongs in the model or view model.
    - Do not add a second reactive framework or UI toolkit.
    - Do not edit generated files under `build/`, `.cache/`, `dist/`, or `temp/`.
    - Do not claim hardware support from a desktop simulation. Use the peripheral skill for hardware
      behavior and the package-release skill for release metadata.
    
    ✓ • 0ms

## Activity

    $ rg --files --hidden -g AGENTS.md -g '!.git'
    ✗ (1) • 0ms

## Activity

    $ pwd && git status --short && rg --files -g '!*.png' -g '!*.jpg' | head -180
    /home/rev/dev/zeroacid
    vcpkg.json
    vcpkg-configuration.json
    src/viewmodel/base_viewmodel.h
    src/viewmodel/base_viewmodel.cpp
    app-builder.json
    src/view/widgets/toast.h
    src/view/widgets/toast.cpp
    src/view/widgets/titlebar.h
    README.md
    src/view/widgets/titlebar.cpp
    LICENSE
    src/view/widgets/navbar.h
    src/view/widgets/navbar.cpp
    CMakePresets.json
    src/view/widgets/icon_button.h
    CMakeLists.txt
    src/view/widgets/icon_button.cpp
    src/view/widgets/help_popup.h
    src/view/widgets/help_popup.cpp
    src/view/widgets/base_widget.h
    src/view/ui_const.h
    src/view/theme.h
    src/view/theme.cpp
    deploy.sh
    src/view/screens/butter_screen.h
    src/view/screens/butter_screen.cpp
    src/view/screens/base_screen.h
    src/view/screens/base_screen.cpp
    src/view/screens/apple_screen.h
    src/view/screens/apple_screen.cpp
    src/app/app.cpp
    src/app/app.h
    src/main.cpp
    src/reactive/subjects.h
    src/reactive/bindings.cpp
    src/reactive/subjects.cpp
    src/reactive/bindings.h
    src/app/screen_namager.cpp
    src/app/screen_manager.h
    src/app/desktop_virtual_keypad.h
    src/app/desktop_virtual_keypad.cpp
    src/app/desktop_simulator_frame.h
    src/app/desktop_simulator_frame.cpp
    src/app/asset_manager.h
    src/app/asset_manager.cpp
    src/app/application_config.h
    src/app/application_config.cpp
    config/template-app.conf
    assets/fonts/LICENSE.txt
    src/logger/logger.h
    src/logger/logger.cpp
    assets/fonts/Phosphor-Fill.ttf
    assets/fonts/kenny_keyboard_extra.ttf
    assets/audio/click.wav
    assets/fonts/kenney_input_keyboard_and_mouse.ttf
    src/config/lv_conf_desktop.h
    src/config/lv_conf_cm0.h
    src/config/lv_conf.h
    cmake/cm0-package.cmake
    cmake/toolchains/cp0-aarch64-linux-gnu.cmake
    src/model/base_model.h
    src/model/base_model.cpp
    src/platform/device_status.cpp
    src/platform/device_status.h
    src/platform/linux_input.cpp
    cmake/templates/app.desktop.in
    src/platform/linux_input.h
    cmake/templates/conffiles.in
    cmake/templates/app.service.in
    src/platform/screenshot_service.cpp
    src/platform/screenshot_service.h
    ✓ • 0ms

## Activity

    $ ls -la .local/miniacid && rg --files --hidden .local/miniacid -g '!.git' | head -230
    total 216
    drwxr-xr-x 1 rev rev   624 Dec  1 17:43 .
    drwxr-xr-x 1 rev rev    16 Dec  1 17:54 ..
    drwxr-xr-x 1 rev rev   122 Dec  1 17:43 .git
    -rw-r--r-- 1 rev rev  1058 Dec  1 17:43 LICENSE
    -rw-r--r-- 1 rev rev 22637 Dec  1 17:43 MANUAL.md
    -rw-r--r-- 1 rev rev   950 Dec  1 17:43 README.md
    -rw-r--r-- 1 rev rev  4540 Dec  1 17:43 UNIT_8ENCODER.cpp
    -rw-r--r-- 1 rev rev  1320 Dec  1 17:43 UNIT_8ENCODER.h
    -rw-r--r-- 1 rev rev 13577 Dec  1 17:43 cardputer_display.cpp
    -rw-r--r-- 1 rev rev  2084 Dec  1 17:43 cardputer_display.h
    -rw-r--r-- 1 rev rev  3489 Dec  1 17:43 display.h
    drwxr-xr-x 1 rev rev    92 Dec  1 17:43 fonts
    -rw-r--r-- 1 rev rev  1082 Dec  1 17:43 gfx_font.h
    -rw-r--r-- 1 rev rev  6033 Dec  1 17:43 json_evented.cpp
    -rw-r--r-- 1 rev rev  1020 Dec  1 17:43 json_evented.h
    -rw-r--r-- 1 rev rev  6880 Dec  1 17:43 miniacid.ino
    -rw-r--r-- 1 rev rev  2933 Dec  1 17:43 miniacid_encoder8.cpp
    -rw-r--r-- 1 rev rev   654 Dec  1 17:43 miniacid_encoder8.h
    drwxr-xr-x 1 rev rev   236 Dec  1 17:43 platform_sdl
    -rw-r--r-- 1 rev rev  1115 Dec  1 17:43 scene_storage.h
    -rw-r--r-- 1 rev rev  7842 Dec  1 17:43 scene_storage_cardputer.cpp
    -rw-r--r-- 1 rev rev  1162 Dec  1 17:43 scene_storage_cardputer.h
    -rw-r--r-- 1 rev rev 68220 Dec  1 17:43 scenes.cpp
    -rw-r--r-- 1 rev rev 29207 Dec  1 17:43 scenes.h
    drwxr-xr-x 1 rev rev    78 Dec  1 17:43 specs
    drwxr-xr-x 1 rev rev    54 Dec  1 17:43 src
    .local/miniacid/miniacid.ino
    .local/miniacid/json_evented.h
    .local/miniacid/json_evented.cpp
    .local/miniacid/gfx_font.h
    .local/miniacid/scene_storage_cardputer.h
    .local/miniacid/scene_storage_cardputer.cpp
    .local/miniacid/scene_storage.h
    .local/miniacid/miniacid_encoder8.cpp
    .local/miniacid/miniacid_encoder8.h
    .local/miniacid/fonts/FreeSerif18pt7b.h
    .local/miniacid/fonts/FreeMono24pt7b.h
    .local/miniacid/fonts/Adafruit5x7.h
    .local/miniacid/display.h
    .local/miniacid/cardputer_display.h
    .local/miniacid/cardputer_display.cpp
    .local/miniacid/UNIT_8ENCODER.h
    .local/miniacid/UNIT_8ENCODER.cpp
    .local/miniacid/README.md
    .local/miniacid/MANUAL.md
    .local/miniacid/LICENSE
    .local/miniacid/scenes.cpp
    .local/miniacid/scenes.h
    .local/miniacid/platform_sdl/wav_recorder.h
    .local/miniacid/platform_sdl/wav_recorder.cpp
    .local/miniacid/platform_sdl/sdl_main.cpp
    .local/miniacid/platform_sdl/sdl_display.h
    .local/miniacid/platform_sdl/sdl_display.cpp
    .local/miniacid/platform_sdl/scene_storage_sdl.h
    .local/miniacid/platform_sdl/scene_storage_sdl.cpp
    .local/miniacid/platform_sdl/Makefile
    .local/miniacid/src/miniacid_config.h
    .local/miniacid/specs/automating-options-based-parameteres.md
    .local/miniacid/src/dsp/filter.cpp
    .local/miniacid/src/dsp/drum_reverb.h
    .local/miniacid/src/dsp/drum_reverb.cpp
    .local/miniacid/src/dsp/mini_drumvoices.cpp
    .local/miniacid/src/dsp/filter.h
    .local/miniacid/src/dsp/mini_tb303.cpp
    .local/miniacid/src/dsp/mini_dsp_params.h
    .local/miniacid/src/dsp/mini_drumvoices.h
    .local/miniacid/src/dsp/miniacid_engine.h
    .local/miniacid/src/dsp/miniacid_engine.cpp
    .local/miniacid/src/dsp/mini_tb303.h
    .local/miniacid/src/dsp/one_knob_compressor.h
    .local/miniacid/src/dsp/one_knob_compressor.cpp
    .local/miniacid/src/dsp/transient_shaper.cpp
    .local/miniacid/src/dsp/transient_shaper.h
    .local/miniacid/src/dsp/tube_distortion.cpp
    .local/miniacid/src/dsp/tube_distortion.h
    .local/miniacid/src/audio/wasm_audio_recorder.h
    .local/miniacid/src/audio/wasm_audio_recorder.cpp
    .local/miniacid/src/audio/desktop_audio_recorder.h
    .local/miniacid/src/audio/desktop_audio_recorder.cpp
    .local/miniacid/src/audio/cardputer_audio_recorder.h
    .local/miniacid/src/audio/cardputer_audio_recorder.cpp
    .local/miniacid/src/audio/audio_recorder.h
    .local/miniacid/src/ui/ui_utils.h
    .local/miniacid/src/ui/ui_core.h
    .local/miniacid/src/ui/ui_core.cpp
    .local/miniacid/src/ui/ui_colors.h
    .local/miniacid/src/ui/pages/waveform_page.h
    .local/miniacid/src/ui/pages/waveform_page.cpp
    .local/miniacid/src/ui/pages/tb303_params_page.h
    .local/miniacid/src/ui/pages/tb303_params_page.cpp
    .local/miniacid/src/ui/pages/song_page.h
    .local/miniacid/src/ui/pages/song_page.cpp
    .local/miniacid/src/ui/pages/project_page.h
    .local/miniacid/src/ui/pages/project_page.cpp
    .local/miniacid/src/ui/pages/pattern_edit_page.h
    .local/miniacid/src/ui/pages/pattern_edit_page.cpp
    .local/miniacid/src/ui/pages/pattern_automation_page.h
    .local/miniacid/src/ui/pages/pattern_automation_page.cpp
    .local/miniacid/src/ui/pages/help_page.h
    .local/miniacid/src/ui/pages/help_page.cpp
    .local/miniacid/src/ui/pages/help_dialog.h
    .local/miniacid/src/ui/pages/help_dialog.cpp
    .local/miniacid/src/ui/pages/drum_sequencer_page.h
    .local/miniacid/src/ui/pages/drum_sequencer_page.cpp
    .local/miniacid/src/ui/pages/drum_pattern_automation_page.h
    .local/miniacid/src/ui/pages/drum_pattern_automation_page.cpp
    .local/miniacid/src/ui/miniacid_display.h
    .local/miniacid/src/ui/miniacid_display.cpp
    .local/miniacid/src/ui/help_dialog_frames.h
    .local/miniacid/src/ui/focusable_elements.h
    .local/miniacid/src/ui/components/pattern_selection_bar.h
    .local/miniacid/src/ui/components/pattern_selection_bar.cpp
    .local/miniacid/src/ui/components/page_hint.h
    .local/miniacid/src/ui/components/mute_button.h
    .local/miniacid/src/ui/components/multipage_title_indicator.h
    .local/miniacid/src/ui/components/mode_button.h
    .local/miniacid/src/ui/components/label_option.h
    .local/miniacid/src/ui/components/label_option.cpp
    .local/miniacid/src/ui/components/label_component.h
    .local/miniacid/src/ui/components/label_component.cpp
    .local/miniacid/src/ui/components/knob_component.h
    .local/miniacid/src/ui/components/knob_component.cpp
    .local/miniacid/src/ui/components/drum_automation_lane_label.h
    .local/miniacid/src/ui/components/drum_automation_lane_label.cpp
    .local/miniacid/src/ui/components/combo_box.h
    .local/miniacid/src/ui/components/combo_box.cpp
    .local/miniacid/src/ui/components/bank_selection_bar.h
    .local/miniacid/src/ui/components/bank_selection_bar.cpp
    .local/miniacid/src/ui/components/automation_lane_label.h
    .local/miniacid/src/ui/components/automation_lane_label.cpp
    .local/miniacid/src/ui/components/automation_lane_editor.h
    .local/miniacid/src/ui/components/automation_lane_editor.cpp
    ✓ • 0ms

## Activity

    $ cat .agents/skills/*/references/{release-contract,identity-map,architecture,peripheral-map}.md 2>/dev/null; ls .agents/skills/cardputerzero-peripherals/references
    # Release And Upload Contract
    
    ## Build Outputs
    
    Use repository presets rather than custom build directories:
    
    - desktop configure presets: `darwin-arm64`, `darwin-x86-64`, `linux-x86-64`, `win32-msvc`, and
      `win32-mingw64`;
    - device presets: `cp0-native` and `cp0-cross`;
    - release workflow: `cp0-cross-package`;
    - Debian package output: `dist/<APP_DISPLAY_NAME>_<version>_<revision>_arm64.deb`.
    
    `cmake/cm0-package.cmake` is the installation/package contract. `app-builder.json` is the final
    upload/store contract. Neither replaces the other.
    
    ## Current app-builder.json Fields
    
    Store-facing metadata lives in the nested `store` object; the top level keeps
    packaging identity only. This matches what `czdev publish` uploads and what
    the store's CI validates.
    
    | Field | Release rule |
    | --- | --- |
    | `app_name` | User-facing app name; becomes the store display title. |
    | `package_name` | Stable upload/application identifier; currently expected to match the CMake project name. Must be a valid Debian package name when published (lowercase letters, digits, `.+-`). |
    | `version` | Must match `project(... VERSION ...)`. |
    | `store.summary` | One-line store summary (required). |
    | `store.description` | Longer store description (optional). |
    | `store.locales` | Localized `summary`/`description` overrides keyed by locale, e.g. `ja`, `zh-CN` (optional). |
    | `store.icon` | Repository-relative square PNG, 128–512 px (256×256 recommended); must exist. |
    | `store.screenshots` | Non-empty repository-relative list of 320×170 PNGs; every file must exist. |
    | `store.categories` | 1–2 entries from the store category enum (see AppBuilder `docs/APP_BUILDER_JSON.md`). |
    | `store.permissions` | All seven boolean keys declaring shipped behavior, not driver enablement. |
    | `store.author` | Object with required `display_name`; `github`, `email`, `website` optional. |
    | `store.source_repo` | Actual source repository for this application. |
    | `store.license` | SPDX license identifier (e.g. `MIT`, `GPL-3.0-only`). |
    | `store.share_code` | 4-char A–Z/0–9 code, globally unique in the store; do not invent or rotate it after first publish. |
    
    The current permission keys are `camera`, `microphone`, `imu`, `network`,
    `additional_hardware`, `background_service`, and `external_display`.
    
    The template ships deliberately invalid `TODO:` placeholders in the `store`
    section and a placeholder `APP_MAINTAINER` in `cmake/cm0-package.cmake`. The
    store validator auto-rejects unedited placeholders (including any M5Stack
    identity), so every one of them must be replaced before publishing.
    
    ## Permission Mapping
    
    - Camera capture: `camera`.
    - Microphone/recording: `microphone`.
    - IMU reads: `imu`.
    - Network access or scans: `network`.
    - GPIO, I2C, SPI, UART, USB accessory, IR, or other external buses: `additional_hardware` when the
      upload policy defines them that way.
    - Installed background service: `background_service`.
    - HDMI or other external display output: `external_display`.
    
    Confirm ambiguous mappings against the uploader's current schema. A `true` value does not install
    a library, grant Linux device permissions, add polkit/udev rules, or prove physical support.
    
    ## Pre-upload Checklist
    
    1. Working tree and requested release scope are understood.
    2. Host build succeeds for changes that can run on desktop.
    3. `cp0-cross-package` succeeds.
    4. Artifact is an ARM64 Debian package.
    5. Package control metadata and installed file list are correct.
    6. `app-builder.json` version, identity, permissions, and asset paths match the shipped artifact.
    7. Store icon and screenshots describe the current UI.
    8. Upload destination, tool, credentials, and exact artifact are explicit.
    
    `deploy.sh` copies a package to a device and is not the package-store upload flow.
    
    # Application Identity Map
    
    Treat these values as related but distinct:
    
    | Value | Typical form | Purpose |
    | --- | --- | --- |
    | Display name | `TemplateApp` | Launcher and package filename. |
    | Project/executable name | `template_app` | CMake target and installed binary. |
    | Upload package name | `template_app` | `app-builder.json` upload identifier. |
    | Config identity | `template-app` | Config filename and per-user directory. |
    | Icon basename | `template` | Runtime and APPLaunch images. |
    
    Do not force one spelling onto every surface. Resolve the intended value for each contract.
    
    ## Required Search And Update Areas
    
    ### Build and version
    
    - `CMakeLists.txt`: `project(<name> VERSION <version>)`, `APP_NAME`, config defaults, compile
      definitions, and logger-visible identity.
    - `CMakePresets.json`: only paths or labels that embed the application identity.
    - `vcpkg.json`: change package identity only when it represents this application rather than a
      reusable dependency manifest.
    
    ### Runtime paths
    
    - `config/<app>.conf` and every `APP_CONFIG_FILE` default.
    - Per-user config directories in `src/app/app.cpp`.
    - Asset paths resolved by `src/app/asset_manager.*`.
    - Screenshot filename prefixes and log tags when they are product-facing.
    
    ### Debian and APPLaunch packaging
    
    - `cmake/cm0-package.cmake`: display name, maintainer, descriptions, config install path, icon
      pattern, package filename, architecture, service choice, and dependencies.
    - `cmake/templates/app.desktop.in`: executable and icon contracts.
    - `cmake/templates/app.service.in`: executable and service description.
    - `cmake/templates/conffiles.in`: installed config path.
    - `deploy.sh`: package glob and examples.
    
    ### Upload contract
    
    - `app-builder.json`: package name, app name, version at the top level, plus the nested `store`
      object (summary, locales, icon, screenshots, categories, permissions, author, source
      repository, license, and share code).
    - Treat this file as final package/upload metadata. Do not use it to drive source architecture or
      silently rewrite it during ordinary feature work.
    
    ### Assets and documentation
    
    - `assets/images`: application icon variants and any filename filters used by packaging.
    - `screenshot`: store/release screenshots referenced by `app-builder.json`.
    - `README.md`: commands, binary paths, package filenames, config paths, install layout, and examples.
    
    ## Completion Checks
    
    Run focused searches for every old identity value and version. Classify remaining hits before
    changing them: a demo class name or historical changelog can remain, while runtime paths, package
    metadata, commands, and current screenshots must be consistent.
    
    Then run:
    
    ```sh
    cmake -P .agents/skills/cardputerzero-package-release/scripts/validate_app_builder.cmake
    ```
    
    # Template UI Architecture
    
    ## Stable Constraints
    
    - Language: C++17.
    - UI: LVGL 9.5.
    - Desktop preview: SDL2 compositor around a 320x170 LVGL display.
    - Device display: Linux fbdev by default, optional DRM/KMS.
    - Build entrypoint: repository `CMakePresets.json`.
    
    ## Layer Map
    
    | Concern | Location | Rule |
    | --- | --- | --- |
    | Application state | `src/model` | Keep LVGL types out unless an existing contract requires them. |
    | UI actions and observable state | `src/viewmodel` | Publish model state through the existing subject wrappers. |
    | Subject and binding helpers | `src/reactive` | Reuse before writing custom observer plumbing. |
    | Screens | `src/view/screens` | Derive from `BaseScreen`; build page content under its content root. |
    | Reusable widgets | `src/view/widgets` | Derive from `BaseWidgets`; make ownership and teardown explicit. |
    | Theme and layout constants | `src/view/theme.*`, `src/view/ui_const.h` | Preserve light/dark behavior and the fixed device viewport. |
    | Lifecycle and screen routing | `src/app` | Keep deferred screen switching and application lifetime here. |
    | Hardware-facing behavior | `src/platform` | Separate desktop and device behavior with existing compile guards. |
    
    The intended data flow is:
    
    ```text
    input -> widget callback -> BaseViewModel action -> BaseModel update
          -> LVGL subject -> reactive binding/observer -> rendered object
    ```
    
    ## Adding A Screen
    
    Inspect the current implementations before editing. A normal screen addition touches:
    
    1. `model::AppPage` and any durable state;
    2. `BaseViewModel` actions and subjects;
    3. a `BaseScreen` subclass under `src/view/screens`;
    4. `ScreenManager` construction and deferred page dispatch;
    5. navigation icons, callbacks, and keyboard behavior;
    6. help text or screenshots when user-visible controls change.
    
    `ScreenManager` uses deferred switching. Preserve that behavior instead of deleting the current
    screen from inside an LVGL observer callback.
    
    ## Adding A Widget
    
    - Build under `parent_` and store the top-level object in `core_obj_`.
    - Prefer object-bound observers such as `reactive::observe_obj`.
    - Use the shared theme roles and palette rather than duplicating colors.
    - Unregister global input listeners, timers, or non-object-bound observers in teardown.
    - Keep button labels and hit targets usable at 320x170.
    
    ## Verification
    
    Select the existing host preset from `CMakePresets.json`, then configure and build its Debug
    variant. For visual work, run the simulator and check:
    
    - both light and dark themes;
    - navigation with keys `4` through `8`;
    - `ESC`, left/right, help, and screenshot behavior when relevant;
    - page transitions, overlays, long press, and focus states;
    - text clipping and layout at the native 320x170 viewport.
    
    There is no general Template test suite at present. Compile and interactive verification are the
    minimum evidence; platform work may additionally require `cp0-cross`.
    
    # Peripheral Capability Index
    
    Use this file as a router. Read only the reference containing the requested capability. The API
    patterns are self-contained guidance for implementing services under src/platform; inspect the
    repository first because some services may already exist or use different names.
    
    | Capability | Read next | Target backend | Upload permission |
    | --- | --- | --- | --- |
    | Camera preview | [media-and-sensors.md](media-and-sensors.md) | libcamera; RGB565 frames | camera |
    | Recording, playback, UI sounds | [media-and-sensors.md](media-and-sensors.md) | miniaudio | microphone for capture |
    | Headphone detection | [media-and-sensors.md](media-and-sensors.md) | GPIO or input-switch state | Confirm upload schema |
    | BMI270/BMM150 IMU | [media-and-sensors.md](media-and-sensors.md) | Linux IIO and I2C sysfs | imu |
    | Wi-Fi and Ethernet | [connectivity.md](connectivity.md) | NetworkManager/libnm | network |
    | Internet and throughput test | [connectivity.md](connectivity.md) | HTTPS probe, libiperf, libsctp | network |
    | Bluetooth scan | [connectivity.md](connectivity.md) | BlueZ over GIO/D-Bus | Confirm upload schema |
    | GPIO | [hardware-io-and-system.md](hardware-io-and-system.md) | libgpiod; selected sysfs controls | additional_hardware |
    | I2C | [hardware-io-and-system.md](hardware-io-and-system.md) | /dev/i2c-*; Linux ioctl | additional_hardware |
    | SPI | [hardware-io-and-system.md](hardware-io-and-system.md) | /dev/spidev*; Linux ioctl | additional_hardware |
    | UART | [hardware-io-and-system.md](hardware-io-and-system.md) | libserialport | additional_hardware |
    | USB enumeration | [hardware-io-and-system.md](hardware-io-and-system.md) | libudev and sysfs | additional_hardware |
    | HDMI status/output | [hardware-io-and-system.md](hardware-io-and-system.md) | DRM connector sysfs and LVGL DRM | external_display |
    | IR send/receive | [hardware-io-and-system.md](hardware-io-and-system.md) | Linux LIRC | additional_hardware |
    | Battery and power actions | [hardware-io-and-system.md](hardware-io-and-system.md) | power-supply sysfs; systemd/logind | Confirm upload schema |
    | Backlight | [hardware-io-and-system.md](hardware-io-and-system.md) | backlight sysfs | Confirm upload schema |
    | Device identity/status | [hardware-io-and-system.md](hardware-io-and-system.md) | device tree and sysfs | None by default |
    | Keyboard/input routing | [hardware-io-and-system.md](hardware-io-and-system.md) | evdev and LVGL input | None |
    | Internal LCD | [hardware-io-and-system.md](hardware-io-and-system.md) | fbdev or DRM/KMS | None |
    
    Permission values describe shipped behavior. They do not install libraries, grant access to device
    nodes, create udev/polkit rules, or prove physical support.
    connectivity.md
    hardware-io-and-system.md
    media-and-sensors.md
    peripheral-map.md
    ✓ • 0ms

## Activity

    $ cat .local/miniacid/platform_sdl/Makefile .local/miniacid/src/miniacid_config.h .local/miniacid/miniacid.ino
    CXX ?= clang++
    CXXFLAGS ?= -std=c++17 -I..
    
    # Depends on SDL2 and SDL2_gfx. Install via Homebrew with:
    # brew install sdl2 sdl2_gfx
    
    SDL_CFLAGS := $(shell sdl2-config --cflags 2>/dev/null)
    SDL_LIBS := $(shell sdl2-config --libs 2>/dev/null)
    
    ifeq ($(strip $(SDL_CFLAGS)),)
      SDL_CFLAGS := -I/opt/homebrew/include/SDL2 -D_THREAD_SAFE
      SDL_LIBS := -L/opt/homebrew/lib -lSDL2
    endif
    
    SDL_GFX_CFLAGS := $(shell pkg-config --cflags SDL2_gfx 2>/dev/null)
    SDL_GFX_LIBS := $(shell pkg-config --libs SDL2_gfx 2>/dev/null)
    
    ifeq ($(strip $(SDL_GFX_CFLAGS)),)
      SDL_GFX_CFLAGS := -I/opt/homebrew/include/SDL2
      SDL_GFX_LIBS := -L/opt/homebrew/lib -lSDL2_gfx
    endif
    
    TARGET := miniacid
    SOURCES := ../src/dsp/filter.cpp ../src/dsp/mini_tb303.cpp ../src/dsp/mini_drumvoices.cpp ../src/dsp/tube_distortion.cpp ../src/dsp/one_knob_compressor.cpp ../src/dsp/transient_shaper.cpp ../src/dsp/drum_reverb.cpp ../src/dsp/miniacid_engine.cpp ../src/ui/miniacid_display.cpp ../src/ui/pages/help_page.cpp ../src/ui/pages/help_dialog.cpp ../src/ui/pages/tb303_params_page.cpp ../src/ui/pages/waveform_page.cpp ../src/ui/pages/pattern_edit_page.cpp ../src/ui/pages/pattern_automation_page.cpp ../src/ui/pages/drum_pattern_automation_page.cpp ../src/ui/pages/drum_sequencer_page.cpp ../src/ui/pages/song_page.cpp ../src/ui/pages/project_page.cpp ../src/ui/components/pattern_selection_bar.cpp ../src/ui/components/bank_selection_bar.cpp ../src/ui/components/label_component.cpp ../src/ui/components/label_option.cpp ../src/ui/components/combo_box.cpp ../src/ui/components/automation_lane_label.cpp ../src/ui/components/automation_lane_editor.cpp ../src/ui/components/drum_automation_lane_label.cpp ../src/ui/components/knob_component.cpp ../src/audio/desktop_audio_recorder.cpp ../src/audio/wasm_audio_recorder.cpp ../cardputer_display.cpp ../scenes.cpp ../json_evented.cpp sdl_main.cpp sdl_display.cpp scene_storage_sdl.cpp ../src/ui/ui_core.cpp
    
    ROOT := $(abspath ..)
    DOCKER ?= docker
    EMCC_IMAGE ?= emscripten/emsdk
    WASM_FLAGS := -I.. -std=c++17 -sUSE_SDL=2 -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=262144 -sASSERTIONS=1 -sUSE_SDL_GFX=2 -sEXPORTED_RUNTIME_METHODS='[UTF8ToString,stringToUTF8,lengthBytesUTF8,HEAPU8]'
    
    APP_BUNDLE := miniacid.app
    SDL2_DYLIB := /opt/homebrew/opt/sdl2/lib/libSDL2-2.0.0.dylib
    SDL2_GFX_DYLIB := /opt/homebrew/opt/sdl2_gfx/lib/libSDL2_gfx-1.0.0.dylib
    
    all: $(TARGET)
    
    $(TARGET): $(SOURCES)
        $(CXX) $(CXXFLAGS) $(SDL_CFLAGS) $(SDL_GFX_CFLAGS) $^ $(SDL_LIBS) $(SDL_GFX_LIBS) -o $@
    
    wasm: $(SOURCES)
        mkdir -p $(ROOT)/web
        $(DOCKER) run --rm -v $(ROOT):/src -w /src/platform_sdl $(EMCC_IMAGE) emcc $(SOURCES) $(WASM_FLAGS) -o /src/web/miniacid.html
    
    bundle: $(TARGET)
        @echo "Creating app bundle..."
        mkdir -p $(APP_BUNDLE)/Contents/MacOS
        mkdir -p $(APP_BUNDLE)/Contents/Frameworks
        mkdir -p $(APP_BUNDLE)/Contents/Resources
        cp $(TARGET) $(APP_BUNDLE)/Contents/MacOS/
        cp $(SDL2_DYLIB) $(APP_BUNDLE)/Contents/Frameworks/
        cp $(SDL2_GFX_DYLIB) $(APP_BUNDLE)/Contents/Frameworks/
        install_name_tool -change $(SDL2_DYLIB) @executable_path/../Frameworks/libSDL2-2.0.0.dylib $(APP_BUNDLE)/Contents/MacOS/$(TARGET)
        install_name_tool -change $(SDL2_GFX_DYLIB) @executable_path/../Frameworks/libSDL2_gfx-1.0.0.dylib $(APP_BUNDLE)/Contents/MacOS/$(TARGET)
        install_name_tool -change $(SDL2_DYLIB) @executable_path/../Frameworks/libSDL2-2.0.0.dylib $(APP_BUNDLE)/Contents/Frameworks/libSDL2_gfx-1.0.0.dylib
        @echo "Code signing libraries and executable..."
        codesign --force --deep --sign - $(APP_BUNDLE)/Contents/Frameworks/libSDL2-2.0.0.dylib
        codesign --force --deep --sign - $(APP_BUNDLE)/Contents/Frameworks/libSDL2_gfx-1.0.0.dylib
        codesign --force --deep --sign - $(APP_BUNDLE)/Contents/MacOS/$(TARGET)
        codesign --force --deep --sign - $(APP_BUNDLE)
        @echo '<?xml version="1.0" encoding="UTF-8"?>' > $(APP_BUNDLE)/Contents/Info.plist
        @echo '<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">' >> $(APP_BUNDLE)/Contents/Info.plist
        @echo '<plist version="1.0"><dict>' >> $(APP_BUNDLE)/Contents/Info.plist
        @echo '<key>CFBundleExecutable</key><string>$(TARGET)</string>' >> $(APP_BUNDLE)/Contents/Info.plist
        @echo '<key>CFBundleIdentifier</key><string>com.miniacid.app</string>' >> $(APP_BUNDLE)/Contents/Info.plist
        @echo '<key>CFBundleName</key><string>MiniAcid</string>' >> $(APP_BUNDLE)/Contents/Info.plist
        @echo '<key>CFBundleVersion</key><string>1.0</string>' >> $(APP_BUNDLE)/Contents/Info.plist
        @echo '<key>CFBundlePackageType</key><string>APPL</string>' >> $(APP_BUNDLE)/Contents/Info.plist
        @echo '</dict></plist>' >> $(APP_BUNDLE)/Contents/Info.plist
        @echo "App bundle created at $(APP_BUNDLE)"
        @echo "You can now run: open $(APP_BUNDLE)"
    
    clean:
        rm -f $(TARGET)
        rm -rf $(APP_BUNDLE)
    
    .PHONY: all clean wasm bundle
    #pragma once
    
    #ifndef MINIACID_AUTOMATION_MAX_NODES
    #define MINIACID_AUTOMATION_MAX_NODES 36
    #endif
    
    #ifndef MINIACID_AUTOMATION_POOL_NODES
    // Total automation nodes available across all lanes.
    // This is a shared pool to avoid storing large arrays in every pattern.
    #define MINIACID_AUTOMATION_POOL_NODES 256
    #endif
    
    #ifndef MINIACID_DISABLE_AUTOMATION_APPLY
    #define MINIACID_DISABLE_AUTOMATION_APPLY 0
    #endif
    
    #ifndef MINIACID_AUTOMATION_SAMPLE_STRIDE
    // Update automation every N samples to reduce CPU load.
    // #define MINIACID_AUTOMATION_SAMPLE_STRIDE 8
    // #define MINIACID_AUTOMATION_SAMPLE_STRIDE 16
    // #define MINIACID_AUTOMATION_SAMPLE_STRIDE 32
    #define MINIACID_AUTOMATION_SAMPLE_STRIDE 255
    #endif
    
    #if MINIACID_AUTOMATION_SAMPLE_STRIDE < 1
    #undef MINIACID_AUTOMATION_SAMPLE_STRIDE
    #define MINIACID_AUTOMATION_SAMPLE_STRIDE 1
    #endif
    
    #ifndef MINIACID_DISABLE_FOCUS_PRINTF
    #define MINIACID_DISABLE_FOCUS_PRINTF 0
    #endif
    
    #ifndef MINIACID_PERF_TEST_DISABLE_DRUM_FX
    #define MINIACID_PERF_TEST_DISABLE_DRUM_FX 0
    #endif
    
    #ifndef MINIACID_PERF_TEST_DISABLE_DRUM_AUTOMATION
    #define MINIACID_PERF_TEST_DISABLE_DRUM_AUTOMATION 0
    #endif
    
    #ifndef MINIACID_PERF_TEST_DISABLE_DRUM_ENGINE_AUTOMATION
    #define MINIACID_PERF_TEST_DISABLE_DRUM_ENGINE_AUTOMATION 0
    #endif
    
    #ifndef MINIACID_PERF_TEST_DISABLE_KNOB_DRAW
    #define MINIACID_PERF_TEST_DISABLE_KNOB_DRAW 0
    #endif
    
    #ifndef MINIACID_UI_MIN_FRAME_MS
    #if defined(ARDUINO)
    #define MINIACID_UI_MIN_FRAME_MS 40
    #else
    #define MINIACID_UI_MIN_FRAME_MS 0
    #endif
    #endif
    
    #ifndef MINIACID_KNOB_LUT_STEPS
    #define MINIACID_KNOB_LUT_STEPS 64
    #endif
    
    #ifndef MINIACID_DISABLE_KNOB_FACE_CACHE
    #if defined(ARDUINO)
    #define MINIACID_DISABLE_KNOB_FACE_CACHE 1
    #else
    #define MINIACID_DISABLE_KNOB_FACE_CACHE 0
    #endif
    #endif
    
    #ifndef MINIACID_SCENE_MAX_BYTES
    #if defined(ARDUINO)
    // #define MINIACID_SCENE_MAX_BYTES 16384
    #define MINIACID_SCENE_MAX_BYTES 85880
    #else
    #define MINIACID_SCENE_MAX_BYTES 0
    #endif
    #endif
    
    #ifndef MINIACID_SCENE_DEBUG
    #if defined(ARDUINO)
    #define MINIACID_SCENE_DEBUG 0
    #else
    #define MINIACID_SCENE_DEBUG 1
    #endif
    #endif
    #include "freertos/FreeRTOS.h"
    #include "freertos/task.h"
    #include <M5Cardputer.h>
    #include <SD.h>
    #include <SPI.h>
    #include "src/dsp/miniacid_engine.h"
    #include "cardputer_display.h"
    #include <cstdarg>
    #include <cstdio>
    #include "src/ui/miniacid_display.h"
    #include "src/audio/cardputer_audio_recorder.h"
    #include "miniacid_encoder8.h"
    #include "scene_storage_cardputer.h"
    
    static constexpr IGfxColor CP_BLACK = IGfxColor::Black();
    
    CardputerDisplay g_display;
    MiniAcidDisplay* g_miniDisplay = nullptr;
    SceneStorageCardputer g_sceneStorage;
    CardputerAudioRecorder* g_audioRecorder = nullptr;
    
    int16_t g_audioBuffer[AUDIO_BUFFER_SAMPLES];
    
    TaskHandle_t g_audioTaskHandle = nullptr;
    
    MiniAcid g_miniAcid(SAMPLE_RATE, &g_sceneStorage);
    Encoder8Miniacid g_encoder8(g_miniAcid);
    
    void audioTask(void *param) {
      while (true) {
        if (!g_miniAcid.isPlaying()) {
          vTaskDelay(10 / portTICK_PERIOD_MS);
          continue;
        }
    
        while (M5Cardputer.Speaker.isPlaying()) {
          vTaskDelay(1 / portTICK_PERIOD_MS);
        }
    
        g_miniAcid.generateAudioBuffer(g_audioBuffer, AUDIO_BUFFER_SAMPLES);
    
        // Write to recorder if recording
        if (g_audioRecorder) {
          g_audioRecorder->writeSamples(g_audioBuffer, AUDIO_BUFFER_SAMPLES);
        }
    
        M5Cardputer.Speaker.playRaw(g_audioBuffer, AUDIO_BUFFER_SAMPLES,
                                    SAMPLE_RATE, false);
      }
    }
    
    
    void drawUI() {
      if (g_miniDisplay) g_miniDisplay->update();
    }
    
    void setup() {
      auto cfg = M5.config();
      M5Cardputer.begin(cfg);
    
      Serial.begin(115200);
    #if defined(MINIACID_SCENE_DEBUG)
    
      Serial.printf("sizeof(AutomationLane)=%u sizeof(SynthPattern)=%u sizeof(Scene)=%u\n",
                    static_cast<unsigned>(sizeof(AutomationLane)),
                    static_cast<unsigned>(sizeof(SynthPattern)),
                    static_cast<unsigned>(sizeof(Scene)));
      Serial.printf("free heap at boot: %u\n", static_cast<unsigned>(ESP.getFreeHeap()));
    #endif
    
      g_display.setRotation(1);
      g_display.begin();
      g_display.clear(CP_BLACK);
    
      M5Cardputer.Speaker.begin();
      M5Cardputer.Speaker.setVolume(200); // 0-255
    
      g_miniAcid.init();
    #if defined(MINIACID_SCENE_DEBUG)
      Serial.printf("free heap after MiniAcid init: %u\n", static_cast<unsigned>(ESP.getFreeHeap()));
    #endif
      g_miniDisplay = new MiniAcidDisplay(g_display, g_miniAcid);
    
      // Set audio guard to protect audio task from concurrent access
      g_miniDisplay->setAudioGuard([](const std::function<void()>& fn) {
        // On Cardputer, we need to suspend/resume the audio task or use a mutex
        // For now, just call the function directly since FreeRTOS handles this
        fn();
      });
    
      // Initialize audio recorder (done after other initialization to avoid boot issues)
      g_audioRecorder = new CardputerAudioRecorder();
      g_miniDisplay->setAudioRecorder(g_audioRecorder);
    
      xTaskCreatePinnedToCore(audioTask, "AudioTask",
                              4096, // stack
                              nullptr,
                              3, // priority
                              &g_audioTaskHandle,
                              1 // core
      );
    
      g_encoder8.initialize();
    
      drawUI();
    }
    
    void loop() {
      M5Cardputer.update();
    
      g_encoder8.update();
    
      if (M5Cardputer.BtnA.wasClicked()) {
        if (g_miniAcid.isPlaying()) {
          g_miniAcid.stop();
        } else {
          g_miniAcid.start();
        }
        drawUI();
      }
    
      static constexpr unsigned long KEY_REPEAT_DELAY_MS = 350;
      static constexpr unsigned long KEY_REPEAT_INTERVAL_MS = 80;
      static Keyboard_Class::KeysState lastKeysState{};
      static bool hasLastKeys = false;
      static unsigned long nextRepeatAt = 0;
    
      auto handleWithFallback = [&](UIEvent evt) {
        evt.event_type = MINIACID_KEY_DOWN;
        bool handled = g_miniDisplay ? g_miniDisplay->handleEvent(evt) : false;
        if (handled) drawUI();
      };
    
      auto applyCtrlLetter = [](const Keyboard_Class::KeysState& ks, uint8_t hid, UIEvent& evt) -> bool {
        constexpr uint8_t HID_KEY_A = 0x04;
        constexpr uint8_t HID_KEY_Z = 0x1D;
        if (!ks.ctrl || hid < HID_KEY_A || hid > HID_KEY_Z) return false;
        evt.key = static_cast<char>('a' + (hid - HID_KEY_A));
        return true;
      };
      auto applyAltLetter = [](const Keyboard_Class::KeysState& ks, uint8_t hid, UIEvent& evt) -> bool {
        constexpr uint8_t HID_KEY_A = 0x04;
        constexpr uint8_t HID_KEY_Z = 0x1D;
        if (!ks.alt || hid < HID_KEY_A || hid > HID_KEY_Z) return false;
        evt.key = static_cast<char>('a' + (hid - HID_KEY_A));
        return true;
      };
    
      auto processKeys = [&](const Keyboard_Class::KeysState& ks) {
        for (auto hid : ks.hid_keys) {
          UIEvent evt{};
          evt.alt = ks.alt;
          evt.ctrl = ks.ctrl;
          evt.shift = ks.shift;
          bool shouldSend = false;
          if (hid == 0x33) {
            evt.scancode = MINIACID_UP;
            shouldSend = true;
          } else if (hid == 0x37) {
            evt.scancode = MINIACID_DOWN;
            shouldSend = true;
          } else if (hid == 0x36) {
            evt.scancode = MINIACID_LEFT;
            shouldSend = true;
          } else if (hid == 0x38) {
            evt.scancode = MINIACID_RIGHT;
            shouldSend = true;
          } else if (hid == 0x28 || hid == 0x58) { // enter
            evt.key = '\n';
            shouldSend = true;
          } else if (hid == KEY_BACKSPACE) {
            evt.key = '\b';
            shouldSend = true;
          } else if (hid == KEY_TAB) {
            evt.key = '\t';
            shouldSend = true;
          } else if (applyCtrlLetter(ks, hid, evt)) {
            shouldSend = true;
          } else if (applyAltLetter(ks, hid, evt)) {
            shouldSend = true;
          }
          if (shouldSend) {
            handleWithFallback(evt);
          }
        }
    
        // do not send events only for ctlr/alt/shift changes
        // so that we don't get double events when those are used as modifiers
        if (ks.ctrl || ks.alt || ks.shift) {
          return;
        }
        for (auto inputChar : ks.word) {
          UIEvent evt{};
          evt.alt = ks.alt;
          evt.ctrl = ks.ctrl;
          evt.shift = ks.shift;
          evt.key = inputChar;
          if (evt.key == '`' || evt.key == '~') { // escape
            evt.scancode = MINIACID_ESCAPE;
          }
          handleWithFallback(evt);
        }
      };
    
      bool keyChanged = M5Cardputer.Keyboard.isChange();
      bool keyPressed = M5Cardputer.Keyboard.isPressed();
      if (keyChanged && keyPressed) {
        if (g_miniDisplay) g_miniDisplay->dismissSplash();
        Keyboard_Class::KeysState ks = M5Cardputer.Keyboard.keysState();
        processKeys(ks);
        lastKeysState = ks;
        hasLastKeys = true;
        nextRepeatAt = millis() + KEY_REPEAT_DELAY_MS;
      } else if (!keyPressed) {
        hasLastKeys = false;
      } else if (hasLastKeys && millis() >= nextRepeatAt) {
        if (g_miniDisplay) g_miniDisplay->dismissSplash();
        processKeys(lastKeysState);
        nextRepeatAt = millis() + KEY_REPEAT_INTERVAL_MS;
      }
    
      static unsigned long lastUIUpdate = 0;
      if (millis() - lastUIUpdate > 80) {
        lastUIUpdate = millis();
        if (g_miniDisplay) g_miniDisplay->update();
      }
    
      delay(5);
    }
    ✓ • 0ms

## Activity

    $ cat cmake/cm0-package.cmake cmake/templates/app.desktop.in app-builder.json; rg -n 'audio|ALSA|SDL|DRM|fbdev|lv_|keyboard|input' src/app/app.cpp src/main.cpp CMakeLists.txt | head -170
    #
    # SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
    #
    # SPDX-License-Identifier: MIT
    # Packaging and install layout for CardputerZero Debian builds.
    
    include(GNUInstallDirs)
    
    set(APP_DISPLAY_NAME "TemplateApp" CACHE STRING "Human-readable application name used by launchers and package filename")
    set(APP_DEBIAN_REVISION "rev1" CACHE STRING "Debian package revision/vendor suffix")
    set(APP_DEBIAN_ARCHITECTURE "arm64" CACHE STRING "Debian package architecture")
    # Deliberately a placeholder: the store rejects packages whose Maintainer is
    # still a template/M5Stack identity, so set your own name and email here.
    set(APP_MAINTAINER "TODO Your Name <todo@example.invalid>" CACHE STRING "Debian package maintainer")
    set(APP_PACKAGE_DESCRIPTION "CardputerZero LVGL template application" CACHE STRING "Debian package summary")
    set(APP_INSTALL_SYSTEMD_SERVICE ON CACHE BOOL "Install a systemd service file for embedded deployments")
    
    set(APP_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated/package")
    configure_file(
        "${CMAKE_CURRENT_LIST_DIR}/templates/app.desktop.in"
        "${APP_GENERATED_DIR}/${PROJECT_NAME}.desktop"
        @ONLY
    )
    
    if(APP_INSTALL_SYSTEMD_SERVICE)
        configure_file(
            "${CMAKE_CURRENT_LIST_DIR}/templates/app.service.in"
            "${APP_GENERATED_DIR}/${PROJECT_NAME}.service"
            @ONLY
        )
    endif()
    
    install(TARGETS ${PROJECT_NAME}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    )
    
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/config/template-app.conf"
        DESTINATION "/etc"
    )
    
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets/audio/"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/${APP_NAME}/audio"
        PATTERN ".DS_Store" EXCLUDE
    )
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts/"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/${APP_NAME}/fonts"
        PATTERN ".DS_Store" EXCLUDE
    )
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets/images/"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/${APP_NAME}/images"
        PATTERN ".DS_Store" EXCLUDE
    )
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/assets/images/"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/APPLaunch/share/images"
        FILES_MATCHING
        PATTERN "template*.png"
    )
    
    install(FILES "${APP_GENERATED_DIR}/${PROJECT_NAME}.desktop"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/APPLaunch/applications"
    )
    
    if(APP_INSTALL_SYSTEMD_SERVICE)
        install(FILES "${APP_GENERATED_DIR}/${PROJECT_NAME}.service"
            DESTINATION "${CMAKE_INSTALL_LIBDIR}/systemd/system"
        )
    endif()
    
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/README.md"
        DESTINATION "${CMAKE_INSTALL_DOCDIR}"
    )
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts/LICENSE.txt"
        DESTINATION "${CMAKE_INSTALL_DOCDIR}"
        RENAME "third-party-assets-license.txt"
    )
    
    set(CPACK_GENERATOR "DEB")
    set(CPACK_PACKAGING_INSTALL_PREFIX "/usr")
    set(CPACK_OUTPUT_FILE_PREFIX "${CMAKE_CURRENT_SOURCE_DIR}/dist")
    set(CPACK_PACKAGE_NAME "${APP_DISPLAY_NAME}")
    set(CPACK_PACKAGE_VENDOR "${APP_MAINTAINER}")
    set(CPACK_PACKAGE_CONTACT "${APP_MAINTAINER}")
    set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${APP_PACKAGE_DESCRIPTION}")
    set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
    set(CPACK_PACKAGE_FILE_NAME "${APP_DISPLAY_NAME}_${PROJECT_VERSION}_${APP_DEBIAN_REVISION}_${APP_DEBIAN_ARCHITECTURE}")
    set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts/LICENSE.txt")
    
    string(TOLOWER "${APP_DISPLAY_NAME}" APP_DEBIAN_PACKAGE_NAME)
    string(REGEX REPLACE "[^a-z0-9+.-]" "-" APP_DEBIAN_PACKAGE_NAME "${APP_DEBIAN_PACKAGE_NAME}")
    set(CPACK_DEBIAN_PACKAGE_NAME "${APP_DEBIAN_PACKAGE_NAME}")
    set(CPACK_DEBIAN_PACKAGE_VERSION "${PROJECT_VERSION}")
    set(CPACK_DEBIAN_PACKAGE_RELEASE "${APP_DEBIAN_REVISION}")
    set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "${APP_DEBIAN_ARCHITECTURE}")
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "${APP_MAINTAINER}")
    set(CPACK_DEBIAN_PACKAGE_SECTION "utils")
    set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
    set(APP_DEBIAN_DEPENDS "libc6, libstdc++6, libgcc-s1, libfreetype6, libpng16-16, libjpeg62-turbo, zlib1g")
    if(FMT_INCLUDE_DIR AND FMT_LIBRARY)
        string(APPEND APP_DEBIAN_DEPENDS ", libfmt10")
    endif()
    set(CPACK_DEBIAN_PACKAGE_DEPENDS "${APP_DEBIAN_DEPENDS}")
    set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS OFF)
    set(CPACK_DEBIAN_PACKAGE_CONTROL_STRICT_PERMISSION TRUE)
    
    configure_file(
        "${CMAKE_CURRENT_LIST_DIR}/templates/conffiles.in"
        "${APP_GENERATED_DIR}/conffiles"
        @ONLY
    )
    set(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA "${APP_GENERATED_DIR}/conffiles")
    
    include(CPack)
    [Desktop Entry]
    Type=Application
    Name=@APP_DISPLAY_NAME@
    Comment=@APP_PACKAGE_DESCRIPTION@
    Exec=/usr/bin/@PROJECT_NAME@
    Icon=share/images/template.png
    Terminal=false
    Categories=Utility;
    StartupNotify=false
    {
      "app_name": "Template",
      "package_name": "template_app",
      "version": "0.2.1",
      "description": "Template Application for CardputerZero",
    
      "store": {
        "summary": "TODO: one line about your app (placeholders are auto-rejected)",
        "description": "TODO: a longer description for the store detail page. Every TODO field in this store section must be replaced before publishing — the store validator rejects unedited template metadata.",
        "categories": ["TODO: pick 1-2 real categories from docs/APP_BUILDER_JSON.md"],
        "screenshots": [
          "screenshot/app-simulator-dark-darwin.png",
          "screenshot/app-simulator-light-darwin.png"
        ],
        "icon": "assets/images/template.png",
        "license": "TODO: an SPDX id, e.g. MIT",
        "source_repo": "https://github.com/CardputerZero/Template",
        "author": { "github": "TODO-your-github-login", "display_name": "TODO: Your Name" },
        "share_code": "TODO",
        "permissions": {
          "camera": false,
          "microphone": false,
          "imu": false,
          "network": false,
          "additional_hardware": false,
          "background_service": false,
          "external_display": false
        }
      }
    }
    src/app/app.cpp:13:#include "linux_input.h"
    src/app/app.cpp:30:#if APP_USE_DRM
    src/app/app.cpp:31:#include "src/drivers/display/drm/lv_linux_drm.h"
    src/app/app.cpp:33:#include "src/drivers/display/fb/lv_linux_fbdev.h"
    src/app/app.cpp:41:#ifndef APP_DRM_DEVICE
    src/app/app.cpp:42:#define APP_DRM_DEVICE "/dev/dri/card0"
    src/app/app.cpp:45:#ifndef APP_DRM_CONNECTOR_ID
    src/app/app.cpp:46:#define APP_DRM_CONNECTOR_ID -1
    src/app/app.cpp:56:void quit_requested_observer(lv_observer_t* observer, lv_subject_t* subject) {
    src/app/app.cpp:57:    auto* running = static_cast<bool*>(lv_observer_get_user_data(observer));
    src/app/app.cpp:58:    if (running && lv_subject_get_int(subject)) {
    src/app/app.cpp:88:void persist_dark_mode_observer(lv_observer_t* observer, lv_subject_t* subject) {
    src/app/app.cpp:89:    auto* persistence = static_cast<DarkModePersistence*>(lv_observer_get_user_data(observer));
    src/app/app.cpp:93:    const bool dark_mode = lv_subject_get_int(subject) != 0;
    src/app/app.cpp:115:          toast_(std::make_unique<view::widgets::Toast>(lv_layer_top(), view_model, assets)),
    src/app/app.cpp:116:          help_popup_(std::make_unique<view::widgets::HelpPopup>(lv_layer_top(), view_model, assets)) {
    src/app/app.cpp:238:lv_display_t* init_device_display() {
    src/app/app.cpp:239:#if APP_USE_DRM
    src/app/app.cpp:240:    auto* display = lv_linux_drm_create();
    src/app/app.cpp:245:    if (lv_linux_drm_set_file(display, APP_DRM_DEVICE, APP_DRM_CONNECTOR_ID) != LV_RESULT_OK) {
    src/app/app.cpp:246:        lv_display_delete(display);
    src/app/app.cpp:250:    platform::init_key_input(display);
    src/app/app.cpp:253:    auto* display = lv_linux_fbdev_create();
    src/app/app.cpp:258:    if (lv_linux_fbdev_set_file(display, APP_FRAMEBUFFER_DEVICE) != LV_RESULT_OK) {
    src/app/app.cpp:259:        lv_display_delete(display);
    src/app/app.cpp:263:    platform::init_key_input(display);
    src/app/app.cpp:275:    lv_init();
    src/app/app.cpp:328:    auto* dark_mode_observer = lv_subject_add_observer(view_model.dark_mode_subject(),
    src/app/app.cpp:333:    auto* quit_observer = lv_subject_add_observer(view_model.quit_requested_subject(),
    src/app/app.cpp:337:    LOG_INFO("LVGL app started at {}x{}", lv_display_get_horizontal_resolution(display),
    src/app/app.cpp:338:             lv_display_get_vertical_resolution(display));
    src/app/app.cpp:344:        lv_timer_handler();
    src/app/app.cpp:345:        lv_delay_ms(5);
    src/app/app.cpp:349:        lv_observer_remove(quit_observer);
    src/app/app.cpp:352:        lv_observer_remove(dark_mode_observer);
    CMakeLists.txt:20:set(USE_DESKTOP ON CACHE BOOL "Build the desktop emulator target with LVGL SDL support")
    CMakeLists.txt:24:set(APP_KEY_INPUT_DEVICE "" CACHE STRING "Optional Linux evdev keyboard/keypad device path, e.g. /dev/input/event0")
    CMakeLists.txt:26:set(APP_DRM_DEVICE "/dev/dri/card0" CACHE STRING "Linux DRM device path used when APP_USE_DRM=ON")
    CMakeLists.txt:27:set(APP_DRM_CONNECTOR_ID "-1" CACHE STRING "DRM connector id used when APP_USE_DRM=ON; -1 auto-selects")
    CMakeLists.txt:28:set(APP_USE_DRM OFF CACHE BOOL "Enable LVGL Linux DRM/KMS backend for embedded Linux builds")
    CMakeLists.txt:49:set(LV_BUILD_CONF_PATH "${PROJECT_SOURCE_DIR}/src/config/lv_conf.h" CACHE PATH "" FORCE)
    CMakeLists.txt:102:    # SDL2
    CMakeLists.txt:104:    find_package(SDL2 CONFIG REQUIRED)
    CMakeLists.txt:124:        SDL2::SDL2
    CMakeLists.txt:133:    if(SDL2_FOUND AND NOT TARGET SDL2::SDL2)
    CMakeLists.txt:134:        target_include_directories(lvgl PUBLIC ${SDL2_INCLUDE_DIRS})
    CMakeLists.txt:135:        target_link_libraries(lvgl PUBLIC ${SDL2_LIBRARIES})
    CMakeLists.txt:214:    # Display backend, DRM is optional. All lookups stay inside the BSP sysroot.
    CMakeLists.txt:215:    if(APP_USE_DRM)
    CMakeLists.txt:216:        cm0_find_header(DRM_XF86_INCLUDE_DIR xf86drm.h
    CMakeLists.txt:220:        cm0_find_header(DRM_XF86_MODE_INCLUDE_DIR xf86drmMode.h
    CMakeLists.txt:224:        cm0_find_header(DRM_MODE_INCLUDE_DIR drm.h
    CMakeLists.txt:229:        cm0_find_library(DRM_LIBRARY drm drm.so.2)
    CMakeLists.txt:231:        if(NOT DRM_XF86_INCLUDE_DIR
    CMakeLists.txt:232:           OR NOT DRM_XF86_MODE_INCLUDE_DIR
    CMakeLists.txt:233:           OR NOT DRM_MODE_INCLUDE_DIR
    CMakeLists.txt:234:           OR NOT DRM_LIBRARY)
    CMakeLists.txt:236:                "APP_USE_DRM=ON but libdrm headers/library were not found in BSP sysroot.\n"
    CMakeLists.txt:237:                "Provide them in ${CM0_SYSROOT} or disable with -DAPP_USE_DRM=OFF."
    CMakeLists.txt:240:        cm0_add_imported_library(CM0::DRM "${DRM_LIBRARY}"
    CMakeLists.txt:241:            "${DRM_XF86_INCLUDE_DIR};${DRM_XF86_MODE_INCLUDE_DIR};${DRM_MODE_INCLUDE_DIR}"
    CMakeLists.txt:243:        message(STATUS "CM0 DRM display support enabled")
    CMakeLists.txt:354:    if(APP_USE_DRM)
    CMakeLists.txt:356:            ${DRM_XF86_INCLUDE_DIR}
    CMakeLists.txt:357:            ${DRM_XF86_MODE_INCLUDE_DIR}
    CMakeLists.txt:358:            ${DRM_MODE_INCLUDE_DIR}
    CMakeLists.txt:360:        list(APPEND LVGL_LIBS CM0::DRM)
    CMakeLists.txt:371:            APP_USE_DRM=$<BOOL:${APP_USE_DRM}>
    CMakeLists.txt:422:        APP_DRM_DEVICE="${APP_DRM_DEVICE}"
    CMakeLists.txt:423:        APP_DRM_CONNECTOR_ID=${APP_DRM_CONNECTOR_ID}
    CMakeLists.txt:590:        APP_DRM_DEVICE="${APP_DRM_DEVICE}"
    CMakeLists.txt:591:        APP_DRM_CONNECTOR_ID=${APP_DRM_CONNECTOR_ID}
    CMakeLists.txt:608:    if(TARGET SDL2::SDL2)
    CMakeLists.txt:609:        target_link_libraries(${PROJECT_NAME}_core PRIVATE SDL2::SDL2)
    CMakeLists.txt:611:        target_include_directories(${PROJECT_NAME}_core PRIVATE ${SDL2_INCLUDE_DIRS})
    CMakeLists.txt:612:        target_link_libraries(${PROJECT_NAME}_core PRIVATE ${SDL2_LIBRARIES})
    ✓ • 0ms

## Activity

    $ rg -n 'audio|mutex|lock|Key|Display|Storage|Recorder|render|rate' .local/miniacid/platform_sdl/sdl_main.cpp; cat .local/miniacid/display.h .local/miniacid/scene_storage.h; git -C .local/miniacid rev-parse HEAD; git -C .local/miniacid status --short; head -6 .local/miniacid/LICENSE; rg '^#' .local/miniacid/MANUAL.md
    17:#include "../src/audio/desktop_audio_recorder.h"
    19:#include "../src/audio/wasm_audio_recorder.h"
    24:  SceneStorageSdl storage;
    28:  DesktopAudioRecorder recorder;
    30:  WasmAudioRecorder recorder;
    35:  AppState() : audio(SAMPLE_RATE) {}
    36:  AudioContext audio;
    38:  SDLDisplay* sdl = nullptr;
    39:  CardputerDisplay* card = nullptr;
    40:  MiniAcidDisplay* ui = nullptr;
    46:static void audioCallback(void *userdata, Uint8 *stream, int len) {
    52:  ctx->synth.generateAudioBuffer(out, frames);
    155:      SDL_Keycode keycode = e.key.keysym.sym;
    181:  if (s.audio.recorder.isRecording()) {
    182:    SDL_LockAudioDevice(s.audio.device);
    183:    s.audio.recorder.stop();
    184:    SDL_UnlockAudioDevice(s.audio.device);
    185:    printf("WAV Recording stopped: %s\n", s.audio.recorder.filename().c_str());
    187:  SDL_CloseAudioDevice(s.audio.device);
    226:    state.card = new CardputerDisplay();
    229:    state.sdl = new SDLDisplay(winw, winh, "MiniAcid");
    240:  state.audio.synth.init();
    247:  desired.callback = audioCallback;
    248:  desired.userdata = &state.audio;
    251:  state.audio.device = SDL_OpenAudioDevice(nullptr, 0, &desired, &obtained, 0);
    252:  if (state.audio.device == 0) {
    253:    fprintf(stderr, "Failed to open audio: %s\n", SDL_GetError());
    258:  SDL_PauseAudioDevice(state.audio.device, 0); // start playback
    260:  state.ui = new MiniAcidDisplay(*state.gfx, state.audio.synth);
    262:    SDL_LockAudioDevice(state.audio.device);
    264:    SDL_UnlockAudioDevice(state.audio.device);
    266:  state.ui->setAudioRecorder(&state.audio.recorder);
    // modeled after a minimal subset from https://docs.m5stack.com/en/arduino/m5gfx/m5gfx_functions
    #pragma once
    #ifndef MINIACID_DISPLAY_H
    #define MINIACID_DISPLAY_H
    #include <cstdint>
    class IGfxColor {
    public:
    
        // ===== Constructors =====
        IGfxColor() : color_(0x000000) {}                        // Default: black (RGB888)
        constexpr IGfxColor(uint32_t rgb888) : color_(rgb888) {} // From 24-bit RGB888
    
        // ===== Public Methods =====
    
        /// Convert internal 24-bit color to RGB565 (optimized)
        constexpr uint16_t color16() const {
            return rgb888_to_565(color_);
        }
    
        constexpr uint16_t toCardputerColor() const {
            uint16_t c = color16();
            return (c >> 8) | (c << 8);   // swap byte order for cardputer
        }
    
        constexpr uint32_t color24() const {
            return color_;
        }
    
        // ===== Common Colors =====
        static constexpr IGfxColor Black()   { return IGfxColor(0x000000); }
        static constexpr IGfxColor White()   { return IGfxColor(0xFFFFFF); }
        static constexpr IGfxColor Red()     { return IGfxColor(0xFF0000); }
        static constexpr IGfxColor Green()   { return IGfxColor(0x00FF00); }
        static constexpr IGfxColor Blue()    { return IGfxColor(0x0000FF); }
        static constexpr IGfxColor Yellow()  { return IGfxColor(0xFFFF00); }
        static constexpr IGfxColor Cyan()    { return IGfxColor(0x00FFFF); }
        static constexpr IGfxColor Magenta() { return IGfxColor(0xFF00FF); }
        static constexpr IGfxColor Gray()    { return IGfxColor(0x808080); }
        static constexpr IGfxColor DarkGray(){ return IGfxColor(0x404040); }
        static constexpr IGfxColor Orange()  { return IGfxColor(0xFFA500); }
      static constexpr IGfxColor Purple()  { return IGfxColor(0x800080); }
    
    private:
        uint32_t color_;  // Stored as 24-bit RGB888 (0xRRGGBB)
    
        // ===== Private Compile-Time Converter =====
        static constexpr uint16_t rgb888_to_565(uint32_t c) {
            uint8_t r = (c >> 16) & 0xFF;
            uint8_t g = (c >>  8) & 0xFF;
            uint8_t b =  c        & 0xFF;
            return ((r >> 3) << 11) |
                   ((g >> 2) << 5)  |
                   (b >> 3);
        }
    };
    
    enum class GfxFont {
        kFont5x7 = 0,
        kFreeSerif18pt,
        kFreeMono24pt,
    };
    
    class IGfx {
    public:
        virtual void begin() = 0;
        virtual void clear(IGfxColor color) = 0;
        virtual void drawPixel(int x, int y, IGfxColor color) = 0;
        virtual void drawText(int x, int y, const char* text) = 0;
        virtual void drawImage(int x, int y, const uint16_t* pixels,
                               int w, int h) = 0;
        virtual void drawRect(int x, int y, int w, int h, IGfxColor color) = 0;
        virtual void drawCircle(int x, int y, int r, IGfxColor color) = 0;
        virtual void drawKnobFace(int cx, int cy, int radius, IGfxColor ringColor,
                                  IGfxColor bgColor) = 0;
        virtual void fillRect(int x, int y, int w, int h, IGfxColor color) = 0;
        virtual void drawLine(int32_t x0, int32_t y0, int32_t x1, int32_t y1) = 0;
        virtual void setRotation(int rot) = 0;
        virtual void setTextColor(IGfxColor color) = 0;
        virtual void setFont(GfxFont font) = 0;
        virtual void startWrite() = 0;
        virtual void endWrite() = 0;
        virtual void flush() = 0; // present buffered content, if applicable
        virtual int textWidth(const char* text) const = 0;
        virtual int fontHeight() const = 0;
        virtual int width() const = 0;
        virtual int height() const = 0;
        virtual ~IGfx() = default;
    };
    
    #endif // MINIACID_DISPLAY_H
    #pragma once
    #ifndef SCENE_STORAGE_H
    #define SCENE_STORAGE_H
    
    #include <string>
    #include <vector>
    
    class SceneManager;
    
    // Abstract interface for loading and saving scene JSON blobs.
    class SceneStorage {
    public:
      virtual ~SceneStorage() = default;
      virtual void initializeStorage() = 0;
    
      // Returns true on success and fills 'out' with the serialized scene JSON.
      virtual bool readScene(std::string& out) = 0;
    
      // Returns true on success after writing the provided JSON string.
      // it should also always write to a general, to persist the name of the current scene being opened.
      virtual bool writeScene(const std::string& data) = 0;
      virtual bool readScene(SceneManager& manager) = 0;
      virtual bool writeScene(const SceneManager& manager) = 0;
    
      // return the scenes currently found on the storage
      virtual std::vector<std::string> getAvailableSceneNames() const = 0;
      // return the name of the current scene
      virtual std::string getCurrentSceneName() const = 0;
      // set the name of the current scene.
      virtual bool setCurrentSceneName(const std::string& name) = 0;
    };
    
    #endif  // SCENE_STORAGE_H
    d6b8ab50c5b78802f62da29bd166fbd70e83a5a3
    Copyright (c) 2025 Hector Urtubia
    
    Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
    
    The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
    
    # MiniAcid User Manual
    ## Table of Contents
    ## Introduction
    ### Key Features
    ## Getting Started
    ### Quick Start
    ## Installation
    ### Web
    ### Cardputer
    ## Interface Overview
    ### Screen Layout
    #### Transport Bar
    #### Page Content
    #### Mute Section
    ### Pages
    ## Transport & Playback
    ### Starting and Stopping
    ### Tempo Control
    ### Playback Modes
    ## TB-303 Synthesizer
    ### Overview
    ### Parameters
    #### Filter Section
    #### Envelope Section
    #### Oscillator
    #### Effects
    ### Mouse Control (Desktop/Web)
    ## Pattern Editing
    ### Overview
    ### Navigation
    ### Editing Steps
    ### Visual Indicators
    ### Pattern Banks
    ### Pattern Operations
    ### Pattern Automation (303)
    ### Mouse Control (Desktop/Web)
    ## Drum Sequencer
    ### Overview
    ### Drum Voices
    ### Drum Kits
    ### Navigation
    ### Editing
    ### Drum Settings (subpage)
    ### Drum Automation (subpage)
    ### Mouse Control (Desktop/Web)
    ## Song Mode
    ### Overview
    ### Accessing Song Mode
    ### Song Structure
    ### Navigation
    ### Editing Pattern Assignments
    ### Playback Control
    ### Song Length
    ### Integration with Other Pages
    ## Project Management
    ### Scenes
    ### Saving
    ### Loading
    ### File Locations
    ## Recording Audio
    ### Overview
    ### Starting Recording
    ### Stopping Recording
    ### Recording Format
    ### File Locations
    ### Tips for Recording
    ## Keyboard Shortcuts Reference
    ### Global Controls
    ### Pattern Randomization
    ### Mute Controls
    ### TB-303 Parameters (on 303 pages)
    ### Pattern Editing (303 & Drum pages)
    ### 303 Step Editing (when step focused)
    ### Drum Step Editing (when grid focused)
    ### Automation Editing (303 & drum automation pages)
    ### Drum Settings (Drum Sequencer subpage)
    ### Song Mode (on Song page)
    ### Application Events (Ctrl/Cmd modifiers)
    ## Mouse Controls
    ### TB-303 Parameter Pages
    ### Pattern Editors (303 & Drums)
    ### Pattern Automation (303)
    ### Drum Automation
    ### Drum Sequencer
    ### Song Page
    ### Components
    ## Tips & Tricks
    ### Creating Acid Basslines
    ### Drum Programming
    ### Performance Techniques
    ✓ • 0ms

## Activity

    $ ls .agents/skills/cardputerzero-peripherals/references; cat .agents/skills/cardputerzero-peripherals/references/peripheral-map.md; cat src/platform/linux_input.h; rg -n 'KEY_|repeat|modifier' src/platform/linux_input.cpp | head -80; cat .gitignore; cat LICENSE | head -6
    connectivity.md
    hardware-io-and-system.md
    media-and-sensors.md
    peripheral-map.md
    # Peripheral Capability Index
    
    Use this file as a router. Read only the reference containing the requested capability. The API
    patterns are self-contained guidance for implementing services under src/platform; inspect the
    repository first because some services may already exist or use different names.
    
    | Capability | Read next | Target backend | Upload permission |
    | --- | --- | --- | --- |
    | Camera preview | [media-and-sensors.md](media-and-sensors.md) | libcamera; RGB565 frames | camera |
    | Recording, playback, UI sounds | [media-and-sensors.md](media-and-sensors.md) | miniaudio | microphone for capture |
    | Headphone detection | [media-and-sensors.md](media-and-sensors.md) | GPIO or input-switch state | Confirm upload schema |
    | BMI270/BMM150 IMU | [media-and-sensors.md](media-and-sensors.md) | Linux IIO and I2C sysfs | imu |
    | Wi-Fi and Ethernet | [connectivity.md](connectivity.md) | NetworkManager/libnm | network |
    | Internet and throughput test | [connectivity.md](connectivity.md) | HTTPS probe, libiperf, libsctp | network |
    | Bluetooth scan | [connectivity.md](connectivity.md) | BlueZ over GIO/D-Bus | Confirm upload schema |
    | GPIO | [hardware-io-and-system.md](hardware-io-and-system.md) | libgpiod; selected sysfs controls | additional_hardware |
    | I2C | [hardware-io-and-system.md](hardware-io-and-system.md) | /dev/i2c-*; Linux ioctl | additional_hardware |
    | SPI | [hardware-io-and-system.md](hardware-io-and-system.md) | /dev/spidev*; Linux ioctl | additional_hardware |
    | UART | [hardware-io-and-system.md](hardware-io-and-system.md) | libserialport | additional_hardware |
    | USB enumeration | [hardware-io-and-system.md](hardware-io-and-system.md) | libudev and sysfs | additional_hardware |
    | HDMI status/output | [hardware-io-and-system.md](hardware-io-and-system.md) | DRM connector sysfs and LVGL DRM | external_display |
    | IR send/receive | [hardware-io-and-system.md](hardware-io-and-system.md) | Linux LIRC | additional_hardware |
    | Battery and power actions | [hardware-io-and-system.md](hardware-io-and-system.md) | power-supply sysfs; systemd/logind | Confirm upload schema |
    | Backlight | [hardware-io-and-system.md](hardware-io-and-system.md) | backlight sysfs | Confirm upload schema |
    | Device identity/status | [hardware-io-and-system.md](hardware-io-and-system.md) | device tree and sysfs | None by default |
    | Keyboard/input routing | [hardware-io-and-system.md](hardware-io-and-system.md) | evdev and LVGL input | None |
    | Internal LCD | [hardware-io-and-system.md](hardware-io-and-system.md) | fbdev or DRM/KMS | None |
    
    Permission values describe shipped behavior. They do not install libraries, grant access to device
    nodes, create udev/polkit rules, or prove physical support.
    #pragma once
    
    #include "lvgl.h"
    
    #include <cstddef>
    #include <cstdint>
    
    namespace platform {
    
    constexpr size_t kNavKeyCount = 5;
    constexpr uint32_t kSpecialKeyBase = 0x200000U;
    constexpr uint32_t kKeyPrintScreen = kSpecialKeyBase | 18U;
    constexpr uint32_t kKeyHelp = kSpecialKeyBase | 19U;
    
    using KeyReleaseListener = void (*)(uint32_t key, const char* key_name, void* user_data);
    using GlobalKeyListener = bool (*)(uint32_t key,
                                       const char* key_name,
                                       bool long_pressed,
                                       void* user_data);
    
    void init_key_input(lv_display_t* display);
    void attach_key_router(lv_indev_t* indev);
    void set_nav_shortcut_mode(bool enabled);
    void register_nav_button(size_t index, lv_obj_t* button);
    void unregister_nav_button(size_t index, lv_obj_t* button);
    void set_key_release_listener(KeyReleaseListener listener, void* user_data);
    void clear_key_release_listener(KeyReleaseListener listener, void* user_data);
    void set_global_key_listener(GlobalKeyListener listener, void* user_data);
    void clear_global_key_listener(GlobalKeyListener listener, void* user_data);
    const char* describe_key(uint32_t key);
    
    } // namespace platform
    18:#ifndef APP_KEY_INPUT_DEVICE
    19:#define APP_KEY_INPUT_DEVICE ""
    55:            case LV_KEY_ESC:
    59:            case LV_KEY_LEFT:
    63:            case LV_KEY_RIGHT:
    72:        case LV_KEY_ESC:
    188:        case KEY_ESC:
    189:            return LV_KEY_ESC;
    190:        case KEY_LEFT:
    191:            return LV_KEY_LEFT;
    192:        case KEY_RIGHT:
    193:            return LV_KEY_RIGHT;
    194:        case KEY_Z:
    196:        case KEY_C:
    198:        case KEY_4:
    200:        case KEY_5:
    202:        case KEY_6:
    204:        case KEY_7:
    206:        case KEY_8:
    208:        case KEY_SYSRQ:
    210:        case KEY_HELP:
    218:    unsigned long key_bits[(KEY_MAX / (sizeof(unsigned long) * 8)) + 1] = {};
    228:    return has_key(KEY_ESC) || has_key(KEY_LEFT) || has_key(KEY_RIGHT) || has_key(KEY_Z) ||
    229:           has_key(KEY_C) || has_key(KEY_4) || has_key(KEY_5) || has_key(KEY_6) ||
    230:           has_key(KEY_7) || has_key(KEY_8) || has_key(KEY_SYSRQ) || has_key(KEY_HELP);
    318:    const char* configured_device = APP_KEY_INPUT_DEVICE;
    416:        case LV_KEY_ESC:
    418:        case LV_KEY_LEFT:
    420:        case LV_KEY_RIGHT:
    # =========================
    # Local reference files
    # =========================
    
    # VS Code
    .local/
    
    # =========================
    # Editors / IDEs
    # =========================
    
    # VS Code
    .vscode/
    
    # JetBrains IDEs: CLion / IntelliJ / PyCharm ...
    .idea/
    *.iml
    
    # Visual Studio
    .vs/
    *.suo
    *.user
    *.userossc
    *.sln.docstates
    
    # Vim
    *.swp
    *.swo
    *~
    
    # Emacs
    \#*\#
    .\#*
    
    # Sublime Text
    *.sublime-workspace
    *.sublime-project
    
    # Qt Creator
    *.pro.user
    *.pro.user.*
    *.qbs.user
    *.qbs.user.*
    
    # Code::Blocks
    *.cbp
    *.layout
    *.depend
    
    # Eclipse / CDT
    .project
    .cproject
    .settings/
    
    # =========================
    # macOS
    # =========================
    .DS_Store
    ._*
    
    
    # =========================
    # Build directories
    # =========================
    /build/
    /build-*/
    /cmake-build-*/
    /out/
    /bin/
    /lib/
    /dist/
    
    # =========================
    # CMake
    # =========================
    CMakeFiles/
    CMakeCache.txt
    cmake_install.cmake
    install_manifest.txt
    compile_commands.json
    CTestTestfile.cmake
    Testing/
    Makefile
    CMakeScripts/
    CPackConfig.cmake
    CPackSourceConfig.cmake
    cmake_uninstall.cmake
    
    # Generated by some generators
    *.cmake.user
    CMakeUserPresets.json
    
    # Keep shared presets if needed
    # !CMakePresets.json
    
    # =========================
    # Ninja
    # =========================
    .ninja_deps
    .ninja_log
    build.ninja
    rules.ninja
    
    # =========================
    # Make
    # =========================
    *.d
    *.o
    *.obj
    *.lo
    *.la
    *.a
    *.lib
    *.so
    *.so.*
    *.dll
    *.dylib
    *.exe
    *.out
    *.app
    *.i*86
    *.x86_64
    *.hex
    
    # Debug / symbol / profiling
    *.dbg
    *.pdb
    *.ilk
    *.map
    *.gcno
    *.gcda
    *.gcov
    gmon.out
    
    # =========================
    # clangd / clang / LLVM
    # =========================
    .cache/
    .clangd
    *.plist
    
    # If you generate compile_commands.json in build dir, usually no need to ignore root one
    # Remove this line if you intentionally commit it:
    compile_commands.json
    
    # clang-format / clang-tidy temp or backup files
    *.tmp
    *.bak
    
    # =========================
    # GCC / Clang sanitizers / coverage
    # =========================
    temp/
    
    
    # TODOS
    TODO
    MIT License
    
    Copyright (c) 2026 M5Stack CardputerZero Community
    
    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    ✓ • 0ms

## Activity

    $ rg -n 'SAMPLE_RATE|AUDIO_BUFFER_SAMPLES|240|135|width\(|height\(' .local/miniacid/src/dsp/miniacid_engine.h .local/miniacid/src/ui/miniacid_display.cpp .local/miniacid/platform_sdl/sdl_main.cpp | head -65; rg -n 'Path|json|directory' .local/miniacid/platform_sdl/scene_storage_sdl.cpp | head -50
    .local/miniacid/platform_sdl/sdl_main.cpp:35:  AppState() : audio(SAMPLE_RATE) {}
    .local/miniacid/platform_sdl/sdl_main.cpp:222:  int winw = 240;
    .local/miniacid/platform_sdl/sdl_main.cpp:223:  int winh = 135;
    .local/miniacid/platform_sdl/sdl_main.cpp:243:  desired.freq = SAMPLE_RATE;
    .local/miniacid/platform_sdl/sdl_main.cpp:246:  desired.samples = AUDIO_BUFFER_SAMPLES;
    .local/miniacid/src/dsp/miniacid_engine.h:20:static const int SAMPLE_RATE = 22050;        // Hz
    .local/miniacid/src/dsp/miniacid_engine.h:21:static const int AUDIO_BUFFER_SAMPLES = 256; // per buffer, mono
    .local/miniacid/src/dsp/miniacid_engine.h:309:  int16_t lastBuffer[AUDIO_BUFFER_SAMPLES];
    .local/miniacid/src/ui/miniacid_display.cpp:82:    int fill_w = width() - kFillInset * 2;
    .local/miniacid/src/ui/miniacid_display.cpp:83:    int fill_h = height();
    .local/miniacid/src/ui/miniacid_display.cpp:191:  int content_w = gfx_.width() - margin * 2;
    .local/miniacid/src/ui/miniacid_display.cpp:253:  drawMutesSection(margin, content_h + margin, gfx_.width() - margin * 2, gfx_.height() - content_h - margin );
    .local/miniacid/src/ui/miniacid_display.cpp:265:    int x = (gfx_.width() - textWidth(gfx_, text)) / 2;
    .local/miniacid/src/ui/miniacid_display.cpp:278:  int start_y = (gfx_.height() - total_h) / 2;
    108:std::string SceneStorageSdl::sceneFilePath() const {
    165:  std::ifstream file(sceneFilePath(), std::ios::in);
    193:  std::ofstream file(sceneFilePath(), std::ios::out | std::ios::trunc);
    207:  for (const auto& entry : fs::directory_iterator(fs::current_path(), ec)) {
    ✓ • 0ms

## Activity

    $ cat .agents/skills/cardputerzero-ui-feature/references/architecture.md; ls -a; rg -n 'APP_USE_DRM|APP_FRAMEBUFFER_DEVICE|APP_INSTALL_SYSTEMD' CMakePresets.json; rg -n 'keyboard|240|135|320|170|sample|Space' .local/miniacid/MANUAL.md | head -40; head -55 .local/miniacid/platform_sdl/sdl_display.cpp; git remote -v
    # Template UI Architecture
    
    ## Stable Constraints
    
    - Language: C++17.
    - UI: LVGL 9.5.
    - Desktop preview: SDL2 compositor around a 320x170 LVGL display.
    - Device display: Linux fbdev by default, optional DRM/KMS.
    - Build entrypoint: repository `CMakePresets.json`.
    
    ## Layer Map
    
    | Concern | Location | Rule |
    | --- | --- | --- |
    | Application state | `src/model` | Keep LVGL types out unless an existing contract requires them. |
    | UI actions and observable state | `src/viewmodel` | Publish model state through the existing subject wrappers. |
    | Subject and binding helpers | `src/reactive` | Reuse before writing custom observer plumbing. |
    | Screens | `src/view/screens` | Derive from `BaseScreen`; build page content under its content root. |
    | Reusable widgets | `src/view/widgets` | Derive from `BaseWidgets`; make ownership and teardown explicit. |
    | Theme and layout constants | `src/view/theme.*`, `src/view/ui_const.h` | Preserve light/dark behavior and the fixed device viewport. |
    | Lifecycle and screen routing | `src/app` | Keep deferred screen switching and application lifetime here. |
    | Hardware-facing behavior | `src/platform` | Separate desktop and device behavior with existing compile guards. |
    
    The intended data flow is:
    
    ```text
    input -> widget callback -> BaseViewModel action -> BaseModel update
          -> LVGL subject -> reactive binding/observer -> rendered object
    ```
    
    ## Adding A Screen
    
    Inspect the current implementations before editing. A normal screen addition touches:
    
    1. `model::AppPage` and any durable state;
    2. `BaseViewModel` actions and subjects;
    3. a `BaseScreen` subclass under `src/view/screens`;
    4. `ScreenManager` construction and deferred page dispatch;
    5. navigation icons, callbacks, and keyboard behavior;
    6. help text or screenshots when user-visible controls change.
    
    `ScreenManager` uses deferred switching. Preserve that behavior instead of deleting the current
    screen from inside an LVGL observer callback.
    
    ## Adding A Widget
    
    - Build under `parent_` and store the top-level object in `core_obj_`.
    - Prefer object-bound observers such as `reactive::observe_obj`.
    - Use the shared theme roles and palette rather than duplicating colors.
    - Unregister global input listeners, timers, or non-object-bound observers in teardown.
    - Keep button labels and hit targets usable at 320x170.
    
    ## Verification
    
    Select the existing host preset from `CMakePresets.json`, then configure and build its Debug
    variant. For visual work, run the simulator and check:
    
    - both light and dark themes;
    - navigation with keys `4` through `8`;
    - `ESC`, left/right, help, and screenshot behavior when relevant;
    - page transitions, overlays, long press, and focus states;
    - text clipping and layout at the native 320x170 viewport.
    
    There is no general Template test suite at present. Compile and interactive verification are the
    minimum evidence; platform work may additionally require `cp0-cross`.
    
    .
    ..
    .agents
    .aws
    .cache
    .codex
    .git
    .gitignore
    .local
    CMakeLists.txt
    CMakePresets.json
    LICENSE
    README.md
    app-builder.json
    assets
    build
    cmake
    config
    deploy.sh
    screenshot
    src
    vcpkg-configuration.json
    vcpkg.json
    38:                "APP_USE_DRM": "OFF"
    17:14. [Keyboard Shortcuts Reference](#keyboard-shortcuts-reference)
    47:4. Use **'ESC'** to open the help page for keyboard shortcuts on each page
    48:5. Adjust parameters using the keyboard shortcuts
    560:- **Stop recording cleanly** using the keyboard shortcut
    748:- Use keyboard after clicking cell to assign patterns
    #include "sdl_display.h"
    // FreeFont sources:
    // https://github.com/adafruit/Adafruit-GFX-Library/blob/master/Fonts/FreeMono24pt7b.h
    // https://github.com/adafruit/Adafruit-GFX-Library/blob/master/Fonts/FreeSerif18pt7b.h
    // 5x7 font source (Adafruit GFX default):
    // https://github.com/adafruit/Adafruit-GFX-Library/blob/master/glcdfont.c
    #include "../fonts/FreeMono24pt7b.h"
    #include "../fonts/FreeSerif18pt7b.h"
    #include "../fonts/Adafruit5x7.h"
    #include <algorithm>
    #include <iterator>
    #if __has_include(<SDL2/SDL.h>)
      #include <SDL2/SDL.h>
    #else
      #include <SDL.h>
    #endif
    #if __has_include(<SDL2/SDL2_gfxPrimitives.h>)
      #include <SDL2/SDL2_gfxPrimitives.h>
    #else
      #include <SDL2_gfxPrimitives.h>
    #endif
    #include <iostream>
    
    SDLDisplay::SDLDisplay(int w, int h, const char* title)
        : w_(w), h_(h), title_(title) {}
    
    SDLDisplay::~SDLDisplay() {
      if (render_target_) {
        if (renderer_) {
          SDL_SetRenderTarget(renderer_, nullptr);
        }
        SDL_DestroyTexture(render_target_);
        render_target_ = nullptr;
      }
      if (renderer_) {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
      }
      if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
      }
      if (owns_sdl_) SDL_Quit();
    }
    
    void SDLDisplay::begin() {
      if (SDL_WasInit(0) == 0) {
        if (SDL_Init(SDL_INIT_VIDEO) != 0) {
          std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
          return;
        }
        owns_sdl_ = true;
      }
    
      window_ = SDL_CreateWindow(title_, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
    origin    https://github.com/CardputerZero/template (fetch)
    origin    https://github.com/CardputerZero/template (push)
    ✓ • 0ms

## Activity

    $ rg -n -i 'audio|miniaudio|alsa' .agents/skills/cardputerzero-peripherals/references/media-and-sensors.md CMakeLists.txt; ls build .cache; rg -n 'Keyboard|LCD|evdev' .agents/skills/cardputerzero-peripherals/references/hardware-io-and-system.md
    .agents/skills/cardputerzero-peripherals/references/media-and-sensors.md:39:## Audio And Headphone State
    .agents/skills/cardputerzero-peripherals/references/media-and-sensors.md:44:namespace platform::audio {
    .agents/skills/cardputerzero-peripherals/references/media-and-sensors.md:45:struct AudioDevice {
    .agents/skills/cardputerzero-peripherals/references/media-and-sensors.md:52:bool find_audio_device(AudioDevice& device, std::string& error);
    .agents/skills/cardputerzero-peripherals/references/media-and-sensors.md:53:bool record_wav(const AudioDevice& device, const std::string& path, int seconds);
    .agents/skills/cardputerzero-peripherals/references/media-and-sensors.md:54:bool play_wav(const AudioDevice& device, const std::string& path);
    .agents/skills/cardputerzero-peripherals/references/media-and-sensors.md:61:instead of treating silence as success. The backend uses miniaudio; capture requires upload
    .agents/skills/cardputerzero-peripherals/references/media-and-sensors.md:66:audio engine down during application teardown.
    .cache:
    linux-x86_64-deps
    
    build:
    linux-x86-64
    151:## Keyboard And Input Routing
    158:Input normally uses evdev on the target. Exclusive device grabs, modal capture, long-press state,
    ✓ • 0ms

## Activity

    $ sed -n '505,590p' .local/miniacid/MANUAL.md; rg -n 'lastBuffer|generateAudioBuffer' .local/miniacid/src/dsp/miniacid_engine.cpp; cat .local/miniacid/src/audio/desktop_audio_recorder.cpp | head -100; rg -n 'scene_|\.json|general' .local/miniacid/scene_storage_{cardputer.cpp,h} .local/miniacid/platform_sdl/scene_storage_sdl.cpp |head -55
    
    ### File Locations
    
    **Cardputer**:
    - Saves to SD card root. For example: `/miniacid_scene.json`
    
    **Web Browser**:
    - Uses browser local storage
    - Persists between sessions
    
    ---
    
    ## Recording Audio
    
    ### Overview
    
    MiniAcid can record your sessions to WAV audio files. Recording captures the master output including all voices, live changes and effects.
    
    ### Starting Recording
    
    **Keyboard Shortcut**:
    - **CTRL+R** or **CMD+R** - Start recording
    
    **What Happens**:
    - Recording indicator appears (red square) in the transport bar
    - Audio begins writing to WAV file
    - All generated audio is captured in real-time
    
    ### Stopping Recording
    
    **Keyboard Shortcut**:
    - **CTRL+R** or **CMD+R** again - Stop recording
    - Or press **SPACE** to stop playback (also stops recording)
    
    ### Recording Format
    
    - **Sample Rate**: 22050 Hz (22.05 kHz)
    - **Bit Depth**: 16-bit PCM
    - **Channels**: Mono
    - **Format**: WAV (uncompressed)
    
    ### File Locations
    
    **Cardputer**:
    - Saves to SD card: `/miniacid_YYYYMMDD_HHMMSS.wav`
    - Example: `miniacid_20260109_143045.wav`
    
    **Web Browser**:
    - Automatically downloads when recording stops
    - Filename: `miniacid_recording.wav`
    
    ### Tips for Recording
    
    - **Start playback first**, then start recording for a clean start
    - **Let patterns loop** at least once for complete bars
    - **Stop recording cleanly** using the keyboard shortcut
    - **Check SD card space** on Cardputer before long recordings
    - Typical file size: ~1.3 MB per minute of audio
    
    ---
    
    ## Keyboard Shortcuts Reference
    
    ### Global Controls
    
    | Key | Action |
    |-----|--------|
    | **SPACE** | Play/Stop (auto-saves on stop) |
    | **K** | Decrease BPM (-5) |
    | **L** | Increase BPM (+5) |
    | **`[`** | Previous page |
    | **`]`** | Next page |
    | **ENTER** | Dismiss splash / Confirm action |
    | **ESC** | Open page help |
    | **`-` `=`** | Decrease/Increase main volume |
    | **TAB** | Move focus to next panel/control |
    | **SHIFT+TAB** | Move focus to previous panel/control |
    | **CTRL/CMD+UP** | Switch subpage up (when available) |
    | **CTRL/CMD+DOWN** | Switch subpage down (when available) |
    
    ### Pattern Randomization
    
    | Key | Action |
    |-----|--------|
    | **I** | Randomize 303A pattern |
    | **O** | Randomize 303B pattern |
    362:  lastBufferCount = 0;
    363:  for (int i = 0; i < AUDIO_BUFFER_SAMPLES; ++i) lastBuffer[i] = 0;
    788:  size_t n = lastBufferCount;
    790:  for (size_t i = 0; i < n; ++i) dst[i] = lastBuffer[i];
    1345:void MiniAcid::generateAudioBuffer(int16_t *buffer, size_t numSamples) {
    1438:  for (size_t i = 0; i < copyCount; ++i) lastBuffer[i] = buffer[i];
    1439:  lastBufferCount = copyCount;
    #include "desktop_audio_recorder.h"
    
    #include <cstring>
    #include <ctime>
    
    namespace {
    
    void writeLE16(std::uint8_t* dst, std::uint16_t value) {
      dst[0] = static_cast<std::uint8_t>(value & 0xFF);
      dst[1] = static_cast<std::uint8_t>((value >> 8) & 0xFF);
    }
    
    void writeLE32(std::uint8_t* dst, std::uint32_t value) {
      dst[0] = static_cast<std::uint8_t>(value & 0xFF);
      dst[1] = static_cast<std::uint8_t>((value >> 8) & 0xFF);
      dst[2] = static_cast<std::uint8_t>((value >> 16) & 0xFF);
      dst[3] = static_cast<std::uint8_t>((value >> 24) & 0xFF);
    }
    
    }  // namespace
    
    DesktopAudioRecorder::DesktopAudioRecorder() = default;
    
    DesktopAudioRecorder::~DesktopAudioRecorder() {
      stop();
    }
    
    bool DesktopAudioRecorder::start(int sampleRate, int channels) {
      if (file_) {
        return false;
      }
    
      filename_ = generateTimestampFilename();
      file_ = std::fopen(filename_.c_str(), "wb");
      if (!file_) {
        filename_.clear();
        return false;
      }
    
      sampleRate_ = sampleRate;
      channels_ = channels;
      dataBytes_ = 0;
      writeHeaderPlaceholder();
      return true;
    }
    
    void DesktopAudioRecorder::stop() {
      if (!file_) {
        return;
      }
    
      finalizeHeader();
      std::fclose(file_);
      file_ = nullptr;
      dataBytes_ = 0;
    }
    
    bool DesktopAudioRecorder::isRecording() const {
      return file_ != nullptr;
    }
    
    void DesktopAudioRecorder::writeSamples(const int16_t* samples, size_t sampleCount) {
      if (!file_ || !samples || sampleCount == 0) {
        return;
      }
    
      size_t written = std::fwrite(samples, sizeof(int16_t), sampleCount, file_);
      dataBytes_ += static_cast<std::uint32_t>(written * sizeof(int16_t));
    }
    
    const std::string& DesktopAudioRecorder::filename() const {
      return filename_;
    }
    
    std::string DesktopAudioRecorder::generateTimestampFilename() const {
      char timestamp[32] = "unknown";
      std::time_t now = std::time(nullptr);
      std::tm tm{};
    #if defined(_WIN32)
      localtime_s(&tm, &now);
    #else
      localtime_r(&now, &tm);
    #endif
    
      if (std::strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", &tm) == 0) {
        std::snprintf(timestamp, sizeof(timestamp), "unknown");
      }
    
      std::string filename = "miniacid_";
      filename += timestamp;
      filename += ".wav";
      return filename;
    }
    
    void DesktopAudioRecorder::writeHeaderPlaceholder() {
      std::uint8_t header[44];
      std::memcpy(header, "RIFF", 4);
      writeLE32(header + 4, 36 + dataBytes_);
      std::memcpy(header + 8, "WAVE", 4);
      std::memcpy(header + 12, "fmt ", 4);
    rg: .local/miniacid/scene_storage_h: No such file or directory (os error 2)
    .local/miniacid/platform_sdl/scene_storage_sdl.cpp:1:#include "scene_storage_sdl.h"
    .local/miniacid/platform_sdl/scene_storage_sdl.cpp:42:EM_JS(int, wasm_read_current_scene_name, (char* out, int maxLen), {
    .local/miniacid/platform_sdl/scene_storage_sdl.cpp:57:EM_JS(int, wasm_write_current_scene_name, (const char* name), {
    .local/miniacid/platform_sdl/scene_storage_sdl.cpp:68:EM_JS(int, wasm_list_scene_names, (char* out, int maxLen), {
    .local/miniacid/platform_sdl/scene_storage_sdl.cpp:116:  int length = wasm_read_current_scene_name(nullptr, 0);
    .local/miniacid/platform_sdl/scene_storage_sdl.cpp:120:  int written = wasm_read_current_scene_name(buffer.data(), length);
    .local/miniacid/platform_sdl/scene_storage_sdl.cpp:136:  return wasm_write_current_scene_name(currentSceneName_.c_str()) > 0;
    .local/miniacid/platform_sdl/scene_storage_sdl.cpp:222:  int length = wasm_list_scene_names(nullptr, 0);
    .local/miniacid/platform_sdl/scene_storage_sdl.cpp:226:  int count = wasm_list_scene_names(buffer.data(), length);
    .local/miniacid/scene_storage_cardputer.cpp:1:#include "scene_storage_cardputer.h"
    ✓ • 0ms

## Activity

    $ rg -n 'miniaudio.h|libasound.so' --files --hidden --no-ignore .cache 2>/dev/null |head -18; cat CMakePresets.json |head -90; rg -n 'CANVAS|DRAW_SW' src/config/*.h; sed -n '180,260p' .local/miniacid/src/ui/miniacid_display.cpp
    .cache/linux-x86_64-deps/lvgl-build/cmake_install.cmake
    .cache/linux-x86_64-deps/lvgl-build/lvgl.pc
    .cache/linux-x86_64-deps/lvgl-build/lv_version.h
    .cache/linux-x86_64-deps/lvgl-src/zephyr/module.yml
    .cache/linux-x86_64-deps/lvgl-src/zephyr/Kconfig
    .cache/linux-x86_64-deps/lvgl-src/tests/.gitignore
    .cache/linux-x86_64-deps/lvgl-src/docs/Doxyfile
    .cache/linux-x86_64-deps/lvgl-src/docs/CODE_OF_CONDUCT.md
    .cache/linux-x86_64-deps/lvgl-src/docs/.gitignore
    .cache/linux-x86_64-deps/lvgl-src/lv_conf_template.h
    .cache/linux-x86_64-deps/lvgl-src/tests/unity/yaml_helper.rb
    .cache/linux-x86_64-deps/lvgl-src/tests/unity/unity_support.h
    .cache/linux-x86_64-deps/lvgl-src/tests/unity/unity_internals.h
    .cache/linux-x86_64-deps/lvgl-src/tests/unity/unity.h
    .cache/linux-x86_64-deps/lvgl-src/tests/unity/unity.c
    .cache/linux-x86_64-deps/lvgl-src/tests/unity/type_sanitizer.rb
    .cache/linux-x86_64-deps/lvgl-src/tests/unity/run_test.erb
    .cache/linux-x86_64-deps/lvgl-src/tests/unity/generate_test_runner.rb
    {
        "version": 6,
        "cmakeMinimumRequired": {
            "major": 3,
            "minor": 31,
            "patch": 0
        },
        "configurePresets": [
            {
                "name": "cp0-cross",
                "displayName": "CardputerZero Cross Build",
                "description": "Configure cross build for CardputerZero with Ninja Multi-Config",
                "generator": "Ninja Multi-Config",
                "binaryDir": "${sourceDir}/build/${presetName}",
                "inherits": [
                    "cp0-native"
                ],
                "cacheVariables": {
                    "CMAKE_TOOLCHAIN_FILE": "${sourceDir}/cmake/toolchains/cp0-aarch64-linux-gnu.cmake",
                    "CM0_SDK_ROOT": "${sourceDir}/.cache/sdk_bsp-src",
                    "CMAKE_SYSROOT": "${sourceDir}/.cache/sdk_bsp-src",
                    "CM0_ALLOW_FETCH_DEPS": "ON"
                }
            },
            {
                "name": "cp0-native",
                "displayName": "CardputerZero Native Build",
                "description": "Configure native build for CardputerZero with Ninja Multi-Config",
                "generator": "Ninja Multi-Config",
                "binaryDir": "${sourceDir}/build/${presetName}",
                "cacheVariables": {
                    "CMAKE_C_COMPILER": "/usr/bin/gcc",
                    "CMAKE_CXX_COMPILER": "/usr/bin/g++",
                    "CMAKE_CONFIGURATION_TYPES": "Debug;Release",
                    "FETCHCONTENT_BASE_DIR": "${sourceDir}/.cache/cp0-deps",
                    "CMAKE_INSTALL_PREFIX": "${sourceDir}/build/${presetName}/install",
                    "USE_DESKTOP": "OFF",
                    "APP_USE_DRM": "OFF"
                }
            },
            {
                "name": "darwin-arm64",
                "displayName": "Apple Silicon Desktop Builds",
                "description": "Configure for Apple Silicon using Ninja Multi-Config",
                "binaryDir": "${sourceDir}/build/${presetName}",
                "generator": "Ninja Multi-Config",
                "cacheVariables": {
                    "CMAKE_OSX_ARCHITECTURES": "arm64",
                    "CMAKE_CONFIGURATION_TYPES": "Debug;Release",
                    "FETCHCONTENT_BASE_DIR": "${sourceDir}/.cache/darwin-arm64-deps",
                    "CMAKE_INSTALL_PREFIX": "${sourceDir}/build/${presetName}/install",
                    "CMAKE_C_COMPILER": "/usr/bin/clang",
                    "CMAKE_CXX_COMPILER": "/usr/bin/clang++",
                    "USE_DESKTOP": "ON"
                }
            },
            {
                "name": "darwin-x86-64",
                "displayName": "Apple Intel Desktop Builds",
                "description": "Configure for Apple Intel using Ninja Multi-Config",
                "binaryDir": "${sourceDir}/build/${presetName}",
                "generator": "Ninja Multi-Config",
                "inherits": [
                    "darwin-arm64"
                ],
                "cacheVariables": {
                    "CMAKE_OSX_ARCHITECTURES": "x86_64",
                    "FETCHCONTENT_BASE_DIR": "${sourceDir}/.cache/darwin-x86_64-deps"
                }
            },
            {
                "name": "linux-x86-64",
                "displayName": "Linux Desktop Builds",
                "description": "Configure for x86_64 Linux using Ninja Multi-Config",
                "generator": "Ninja Multi-Config",
                "binaryDir": "${sourceDir}/build/${presetName}",
                "cacheVariables": {
                    "CMAKE_CONFIGURATION_TYPES": "Debug;Release",
                    "FETCHCONTENT_BASE_DIR": "${sourceDir}/.cache/linux-x86_64-deps",
                    "CMAKE_INSTALL_PREFIX": "${sourceDir}/build/${presetName}/install",
                    "CMAKE_C_COMPILER": "/usr/bin/gcc",
                    "CMAKE_CXX_COMPILER": "/usr/bin/g++",
                    "USE_DESKTOP": "ON"
                }
            },
            {
                "name": "win32-msvc",
                "displayName": "Windows Desktop Builds (MSVC)",
                "description": "Configure for x86_64 Windows using Ninja Multi-Config",
                "generator": "Ninja Multi-Config",
    src/config/lv_conf_desktop.h:57:#define LV_DRAW_SW_DRAW_UNIT_CNT           4
    src/config/lv_conf_desktop.h:61:#define LV_USE_DRAW_SW_ASM                 LV_DRAW_SW_ASM_NEON
    src/config/lv_conf_desktop.h:63:#define LV_USE_DRAW_SW_ASM                 LV_DRAW_SW_ASM_NONE
    src/config/lv_conf_desktop.h:67:#define LV_DRAW_SW_SHADOW_CACHE_SIZE       32
    src/config/lv_conf_desktop.h:68:#define LV_DRAW_SW_CIRCLE_CACHE_SIZE       8
      }
    
      gfx_.setFont(GfxFont::kFont5x7);
      gfx_.startWrite();
      gfx_.clear(COLOR_BLACK);
      gfx_.setTextColor(COLOR_WHITE);
      char buf[128];
    
      int margin = 4;
    
      int content_x = margin;
      int content_w = gfx_.width() - margin * 2;
      int content_y = margin;
      int content_h = 110;
      if (content_h < 0) content_h = 0;
    
      if (pages_[page_index_]) {
        int kTitleHeight = 11;
        auto title_h = kTitleHeight;
        auto headerRect = Rect(content_x, content_y, content_w, kTitleHeight);
    
        // draw transport bpm bar header
    
        int pagesHintWidth = textWidth(gfx_, "[< 0/0 >]");
        if (page_hint_navigator_) {
          auto pagesHintRect = headerRect.removeFromRight(pagesHintWidth);
          page_hint_navigator_->updateLayout(gfx_, pagesHintRect.x, pagesHintRect.y, pagesHintRect.w );
          page_hint_navigator_->draw(gfx_);
          headerRect.removeFromRight(2);
        }
    
        if (transport_bpm_header_) {
          auto transportBpmHeaderRect = headerRect.removeFromRight(50);
          transport_bpm_header_->setBoundaries(transportBpmHeaderRect);
          transport_bpm_header_->draw(gfx_);
          headerRect.removeFromRight(2);
        }
    
    
        MultiPage* multiPage = pages_[page_index_]->asMultiPage();
        if (multiPage && multiPage->pageCount() > 1) {
          auto multiPageSwitcherComponentRect = headerRect.removeFromRight(15);
          multipage_indicator_->setVisible(true);
          multipage_indicator_->setBoundaries(multiPageSwitcherComponentRect);
          multipage_indicator_->draw(gfx_);
          headerRect.removeFromRight(2);
        }
    
    
        auto title = pages_[page_index_]->getTitle();
        title_label_->setText(title);
        title_label_->setBoundaries(headerRect);
        gfx_.fillRect(headerRect.x, headerRect.y, headerRect.w, headerRect.h, COLOR_WHITE);
        gfx_.setTextColor(COLOR_BLACK);
        title_label_->draw(gfx_);
    
        // Draw recording indicator (red square) on the left if recording
        if (audio_recorder_ && audio_recorder_->isRecording()) {
          int indicator_size = 6;
          int indicator_x = headerRect.x + 3;
          int indicator_y = headerRect.y + (kTitleHeight - indicator_size) / 2;
          gfx_.fillRect(indicator_x, indicator_y, indicator_size, indicator_size, IGfxColor::Red());
        }
    
        // we don't need to do this each time, but for simplicity we do it here
        pages_[page_index_]->setBoundaries(Rect(content_x, content_y + title_h, content_w, content_h - title_h));
        pages_[page_index_]->draw(gfx_);
        if (help_dialog_visible_ && help_dialog_) {
          help_dialog_->setBoundaries(Rect(content_x, content_y + title_h, content_w, content_h - title_h));
          help_dialog_->draw(gfx_);
        }
      }
    
      drawMutesSection(margin, content_h + margin, gfx_.width() - margin * 2, gfx_.height() - content_h - margin );
    
      gfx_.flush();
      gfx_.endWrite();
    }
    
    void MiniAcidDisplay::drawSplashScreen() {
      gfx_.startWrite();
    ✓ • 0ms

## Activity

    $ rg -n 'audioGuard|AudioGuard|\.save|\.stop\(' .local/miniacid/src/ui/miniacid_display.cpp; sed -n '42,66p' .local/miniacid/platform_sdl/sdl_main.cpp; cat .local/miniacid/README.md; cat .local/miniacid/scene_storage_cardputer.cpp |head -55
    141:void MiniAcidDisplay::setAudioGuard(AudioGuard guard) {
    401:  auto withAudioGuard = [this](const std::function<void()>& fn) {
    448:      withAudioGuard([this]()
    451:          mini_acid_.stop();
    464:        withAudioGuard([this]()
    471:        withAudioGuard([this]()
    478:        withAudioGuard([this]()
    487:      withAudioGuard([this]()
    494:      withAudioGuard([this]()
    503:      withAudioGuard([this]()
    508:      withAudioGuard([this]()
    513:      withAudioGuard([this]()
    518:      withAudioGuard([this]()
    523:      withAudioGuard([this]()
    528:      withAudioGuard([this]()
    533:      withAudioGuard([this]()
    538:      withAudioGuard([this]()
    543:      withAudioGuard([this]()
    548:      withAudioGuard([this]()
    553:      withAudioGuard([this]()
    558:      withAudioGuard([this]()
    573:  auto withAudioGuard = [this](const std::function<void()>& fn) {
    589:        mini_acid_.saveSceneAs(mini_acid_.currentSceneName());
      bool cleaned_up = false;
      unsigned long lastUIUpdate = 0;
    };
    
    static void audioCallback(void *userdata, Uint8 *stream, int len) {
      AudioContext *ctx = static_cast<AudioContext *>(userdata);
      int16_t *out = reinterpret_cast<int16_t *>(stream);
      size_t frames = static_cast<size_t>(len) / sizeof(int16_t);
    
      // Fill the output buffer using the synth
      ctx->synth.generateAudioBuffer(out, frames);
      ctx->recorder.writeSamples(out, frames);
    }
    
    static void handleEvents(AppState& s) {
      SDL_Event e;
      auto scaleMouse = [&](int value) {
        if (!s.sdl) return value;
        int scale = s.sdl->windowScale();
        if (scale <= 0) return value;
        return value / scale;
      };
      while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
          s.running = false;
    # MiniAcid
    
    MiniAcid is a tiny acid groovebox for the M5Stack Cardputer. It runs two squelchy TB-303 style voices plus a punchy TR-808 inspired drum section on the Cardputer's built-in keyboard and screen, so you can noodle basslines and beats anywhere.
    
    > Go play with it: https://miniacid.mrbook.org
    
    ## What it does
    - Two independent 303 voices with filter/env controls and optional tempo-synced delay
    - 16-step sequencers for both acid lines and drums, with quick randomize actions
    - Live mutes for every part (two synths + eight drum lanes)
    - Pattern and song arrangement system
    
    ## Using it
    
    On the M5Stack Cardputer:
    
    1) Flash `miniacid.ino` to your M5Stack Cardputer ADV (Arduino IDE)
    2) Use the keyboard shortcuts below to play, navigate pages, and tweak sounds.
    3) Jam, tweak synths, sequence, randomize, and mute on the fly
    
    On the web:
    1) Go to https://miniacid.mrbook.org
    
    For more detailed instructions, see the [Manual](MANUAL.md).
    
    #include "scene_storage_cardputer.h"
    
    #include <cctype>
    #include <cstring>
    #include <M5Cardputer.h>
    #include <SPI.h>
    #include <SD.h>
    
    #include "scenes.h"
    #include "src/miniacid_config.h"
    
    #define SD_SPI_SCK_PIN  40
    #define SD_SPI_MISO_PIN 39
    #define SD_SPI_MOSI_PIN 14
    #define SD_SPI_CS_PIN   12
    
    namespace {
    
    bool endsWith(const std::string& value, const char* suffix) {
      size_t suffixLen = std::strlen(suffix);
      return value.size() >= suffixLen &&
             value.compare(value.size() - suffixLen, suffixLen, suffix) == 0;
    }
    
    std::string trimWhitespace(const std::string& value) {
      size_t start = 0;
      while (start < value.size() && std::isspace(static_cast<unsigned char>(value[start]))) {
        ++start;
      }
      size_t end = value.size();
      while (end > start && std::isspace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
      }
      return value.substr(start, end - start);
    }
    
    }
    
    std::string SceneStorageCardputer::normalizeSceneName(const std::string& name) const {
      std::string cleaned = name;
      if (cleaned.empty()) cleaned = kDefaultSceneName;
      if (!cleaned.empty() && cleaned.front() == '/') cleaned.erase(0, 1);
      if (endsWith(cleaned, kSceneExtension)) {
        cleaned.resize(cleaned.size() - std::strlen(kSceneExtension));
      }
      if (cleaned.empty()) cleaned = kDefaultSceneName;
      return cleaned;
    }
    
    std::string SceneStorageCardputer::scenePathFor(const std::string& name) const {
      std::string path = "/";
      path += normalizeSceneName(name);
      path += kSceneExtension;
      return path;
    }
    ✓ • 0ms

## Activity

    $ cat .local/miniacid/scene_storage_cardputer.h .local/miniacid/platform_sdl/scene_storage_sdl.h; rg -n 'sceneFile|\.macid|\.json|\.txt|\.m[as]' .local/miniacid/scenes.h .local/miniacid/scene_storage_cardputer.cpp |head -50; rg -n 'linux-x86-64|cp0-cross-package' CMakePresets.json
    #pragma once
    
    #include <string>
    #include <vector>
    #include "scene_storage.h"
    
    class SceneStorageCardputer : public SceneStorage {
    public:
      SceneStorageCardputer() : isInitialized_(false), currentSceneName_(kDefaultSceneName) {}
      bool readScene(std::string& out) override;
      bool writeScene(const std::string& data) override;
      bool readScene(SceneManager& manager) override;
      bool writeScene(const SceneManager& manager) override;
      void initializeStorage() override;
      std::vector<std::string> getAvailableSceneNames() const override;
      std::string getCurrentSceneName() const override;
      bool setCurrentSceneName(const std::string& name) override;
    
    private:
      static constexpr const char* kDefaultSceneName = "miniacid_scene";
      static constexpr const char* kSceneNamePath = "/miniacid_scene_name.txt";
      static constexpr const char* kSceneExtension = ".json";
    
      std::string scenePathFor(const std::string& name) const;
      std::string currentScenePath() const;
      std::string normalizeSceneName(const std::string& name) const;
      void loadStoredSceneName();
      bool persistCurrentSceneName() const;
    
      bool isInitialized_;
      std::string currentSceneName_;
    
    };
    #pragma once
    
    #include <string>
    #include <vector>
    #include "../scene_storage.h"
    
    class SceneStorageSdl : public SceneStorage {
    public:
      SceneStorageSdl();
      bool readScene(std::string& out) override;
      bool writeScene(const std::string& data) override;
      bool writeScene(const SceneManager& manager) override;
      bool readScene(SceneManager& manager) override;
      void initializeStorage() override;
      std::vector<std::string> getAvailableSceneNames() const override;
      std::string getCurrentSceneName() const override;
      bool setCurrentSceneName(const std::string& name) override;
    
    private:
      static constexpr const char* kDefaultSceneName = "miniacid_scene";
      static constexpr const char* kSceneNameFile = "miniacid_scene_name.txt";
      static constexpr const char* kSceneExtension = ".json";
    
      std::string normalizeSceneName(const std::string& name) const;
      std::string sceneFilePath() const;
      void loadStoredSceneName();
      bool persistCurrentSceneName() const;
      std::vector<std::string> findSceneNamesOnDisk() const;
      std::vector<std::string> findSceneNamesLocalStorage() const;
      std::string sceneKeyForStorage(const std::string& name) const;
    
      std::string currentSceneName_;
    };
    72:            "name": "linux-x86-64",
    164:            "name": "linux-x86-64-dbg",
    165:            "configurePreset": "linux-x86-64",
    169:            "name": "linux-x86-64-rel",
    170:            "configurePreset": "linux-x86-64",
    212:            "name": "cp0-cross-package",
    ✓ • 0ms

## Assistant

**I’d port miniacid as a foreground Zero app, keeping its music engine, scene format, and editor pages.** Use the Zero template for the Linux application lifecycle, display, keyboard access, launcher entry, and Debian packaging. The first milestone should be a `.deb` that launches from the home screen, plays a miniacid pattern through the speaker, and exits cleanly back to the launcher. That tests the two most important assumptions before Imp spends time fitting every editor to the screen.

### What the source tells us

| Finding | Consequence for the port |
|---|---|
| Miniacid already has a desktop build. Its SDL entry point constructs `MiniAcid`, calls `generateAudioBuffer()`, and connects the same `MiniAcidDisplay` used on the ADV. | Reuse the C++ engine and editors. The Arduino sketch is a reference for device behavior. [SDL entry point](/home/rev/dev/zeroacid/.local/miniacid/platform_sdl/sdl_main.cpp) · [ADV entry point](/home/rev/dev/zeroacid/.local/miniacid/miniacid.ino) |
| The engine uses 22,050 Hz mono, signed 16-bit samples, with a nominal 256-sample buffer. The desktop audio callback also writes directly to the WAV file. | Preserve the engine rate and sound for the first release. Adapt to the Linux output device at the playback boundary. Move recording writes off the audio thread. [Engine contract](/home/rev/dev/zeroacid/.local/miniacid/src/dsp/miniacid_engine.h) · [Desktop recorder](/home/rev/dev/zeroacid/.local/miniacid/src/audio/desktop_audio_recorder.cpp) |
| Miniacid draws through `IGfx`. Its reference viewport is 240×135, and its main renderer fixes the content height at 110 pixels. The Zero template provides a 320×170 LVGL display, with fbdev selected by the device preset. | Host the existing editor in one LVGL canvas. First reproduce the original layout, then use the extra space for the pattern grids, automation lanes, and song view. Verify each page individually. [Graphics interface](/home/rev/dev/zeroacid/.local/miniacid/display.h) · [Page layout](/home/rev/dev/zeroacid/.local/miniacid/src/ui/miniacid_display.cpp) · [Device preset](/home/rev/dev/zeroacid/CMakePresets.json) |
| The Zero template’s Linux key translator recognizes a small subset of keys. Miniacid uses letters, punctuation, modifiers, repeat, and context-sensitive shortcuts. For example, `Esc` opens page help and `Space` controls transport. | Extend the existing input route early. A working desktop keyboard is insufficient evidence that someone can operate the instrument on the Zero. [Zero input](/home/rev/dev/zeroacid/src/platform/linux_input.cpp) · [Miniacid controls](/home/rev/dev/zeroacid/.local/miniacid/MANUAL.md) |
| The template already installs an APPLaunch `.desktop` file and icon, builds an arm64 `.deb`, and defaults to installing a systemd service. The local upstream checkout is under ignored `.local/`. | Keep the launcher and packaging machinery, disable the service for zeroacid, and bring the required upstream sources into the tracked project. Someone downloading the source must be able to build without your private checkout. [Debian packaging](/home/rev/dev/zeroacid/cmake/cm0-package.cmake) · [Launcher entry](/home/rev/dev/zeroacid/cmake/templates/app.desktop.in) · [Ignore rules](/home/rev/dev/zeroacid/.gitignore) |

### Proposed release scope

The first distributable release should include both 303 voices, drums and mutes, pattern and song editing, automation, waveform and help views, project save/load, and master-output WAV recording. An ADV owner should be able to copy an existing scene JSON to the Zero, edit it with the built-in keyboard, and reopen it after quitting. I’d defer the optional external 8Encoder accessory. It has a separate hardware integration and isn’t needed for the built-in instrument.

I’d use `zeroacid` for the executable and Debian package, and `ZeroAcid` for the launcher label. I’d distribute the `.deb` directly. Store publication can be a later decision requiring a real publisher identity and store metadata. The template’s maintainer and repository values still point to placeholders or the template itself.

### Prompts for Imp

Send these **one at a time in the same implementation thread**. Each ends at a point where the result can be checked independently.

**1. Build the first playable launcher package**

> Work in `~/dev/zeroacid`. Port the smallest playable slice of miniacid into the Zero template. The upstream reference is `.local/miniacid` at commit `d6b8ab50c5b78802f62da29bd166fbd70e83a5a3`. Bring the needed portable sources into the tracked project, preserve attribution and applicable notices, and record the upstream revision. Keep the final build independent of `.local/`.
>
> Use `zeroacid` as the binary and package name and `ZeroAcid` as the launcher label. Keep the template’s desktop simulator, device display path, and CMake presets. Give the app a launcher icon, disable the systemd service, and provide a discoverable exit back to the launcher.
>
> Get one actual miniacid pattern playing and stopping with the keyboard. Preserve the engine’s 22,050 Hz mono PCM and drive transport timing from rendered samples. Use SDL audio for the desktop build if convenient. For the Zero, check the BSP and choose a streaming playback backend available on the target. The peripheral guide’s miniaudio example is a starting point. Handle the device’s negotiated format and show an actionable error if playback cannot open.
>
> Build the Linux desktop version and an arm64 `.deb`. Inspect the packaged executable, launcher `Exec`, and icon path. Report separately what ran on desktop, what cross-built, and what was exercised on a physical Zero. The hardware checkpoint is launch from home, audible pattern, stop, exit, and successful relaunch. If no device is available, provide the exact package and short test procedure so I can run that checkpoint.

**2. Port the editor and keyboard workflow**

> Starting from the playable package, integrate `MiniAcidDisplay` and its existing pages through an `IGfx` adapter backed by an LVGL canvas. Keep the miniacid engine as the single source of musical state. Let the template own application lifetime and the outer screen. Match the upstream editor at 240×135 first, then adapt layout to 320×170. Give the instrument the full viewport. Check bitmap text, colors, focus indicators, grids, help overlays, and the bottom mute row.
>
> Extend the existing desktop and evdev input routes to deliver miniacid `UIEvent`s, including printable characters, modifiers, punctuation, navigation, and repeat. Resolve template shortcut collisions explicitly. Preserve `Esc` for contextual help and keep app exit separately discoverable. Check the actual page handlers against the manual when they disagree.
>
> Audit concurrent access while connecting the UI. Account for edits during playback and reads of waveform, step, and transport state. Keep drawing, file I/O, and unbounded waits off the audio path. Verify from the keyboard that I can edit both basslines, change a drum step, edit automation, arrange a song, mute parts, and open help while playback continues. Report any shortcut that still requires a physical-keyboard check.

**3. Make scenes and recordings safe to keep**

> Implement Linux scene persistence using miniacid’s existing `SceneStorage` and serializer. Preserve ADV scene JSON compatibility, named scenes, the remembered current scene, and upstream save-on-stop behavior. Use a documented per-user data directory such as `$XDG_DATA_HOME/zeroacid`, with `~/.local/share/zeroacid` as fallback. Resolve paths independently of the launcher’s working directory. Use atomic scene replacement, validate scene names, and preserve the previous good scene if parsing or saving fails.
>
> Implement master-output recording as 22,050 Hz, 16-bit mono PCM WAV. Hand rendered samples to a bounded writer queue. Surface queue overflow or disk failure, avoid filename collisions, and finalize the file on recording stop and normal app exit. This feature records the synthesized mix and needs no microphone input.
>
> Verify an upstream-format scene with edited synth, drum, automation, and song data. Load it, edit it, save it, restart, and compare the musical contents. Test malformed input and an unwritable destination. Record while editing, inspect the WAV header and duration, and play the file back. Document where a user copies ADV scenes and retrieves recordings.

**4. Qualify the downloadable release**

> Prepare the direct-download `zeroacid` Debian release. Use the agreed version and actual maintainer details. Run `cmake --workflow --preset cp0-cross-package` from a clean source checkout without `.local/miniacid`. Inspect the package with `dpkg-deb -f` and `dpkg-deb -c`, extract it, verify the binary is AArch64, and check its runtime dependencies against the target image. Confirm the launcher entry resolves to `/usr/bin/zeroacid`, its icon exists, required assets and notices are installed, and the package contains no background service.
>
> On an available Zero, test installation through the normal package manager, launch from the M5Stack home screen, and play a busy song with both synths, drums, and automation while navigating and recording. Check audible continuity, input responsiveness, recording integrity, scene persistence, clean exit, and relaunch. Verify a package upgrade preserves user work. Record the OS/image version and distinguish physical-device results from simulator results.
>
> Deliver the `.deb`, its SHA-256 checksum, short install/upgrade instructions, a keyboard quick reference including exit, and known limitations. Report any missing release metadata or unverified device checks. Stop at a validated local release artifact; publication is a separate decision.

I inspected the two source trees for this plan and made no repository changes. **The first physical-Zero checkpoint is the decision point I’d keep:** a successful cross-build proves the package can be produced. Launching it from home and hearing the first pattern establishes that the launcher session can actually access the display, keyboard, and audio output the rest of the port depends on.

## User

I've got Imp started on the first prompt. I forgot miniacid is running at 22050 Hz - I think I'll want an upgrade to 44.1khz as a part of this port.

## Assistant

I’ll check where miniacid uses the sample rate so you can give Imp a focused amendment while the first milestone is still underway.

## Activity

    $ rg -n '22050|11025|44100|SAMPLE_RATE|AUDIO_BUFFER_SAMPLES|AUTOMATION_SAMPLE_STRIDE' .local/miniacid/src .local/miniacid/platform_sdl --glob '!*.md' | head -140
    .local/miniacid/platform_sdl/sdl_main.cpp:35:  AppState() : audio(SAMPLE_RATE) {}
    .local/miniacid/platform_sdl/sdl_main.cpp:243:  desired.freq = SAMPLE_RATE;
    .local/miniacid/platform_sdl/sdl_main.cpp:246:  desired.samples = AUDIO_BUFFER_SAMPLES;
    .local/miniacid/src/ui/pages/waveform_page.cpp:37:  int16_t samples[AUDIO_BUFFER_SAMPLES/2];
    .local/miniacid/src/ui/pages/waveform_page.cpp:38:  size_t sampleCount = mini_acid_.copyLastAudio(samples, AUDIO_BUFFER_SAMPLES/2);
    .local/miniacid/src/dsp/transient_shaper.h:26:    float sampleRate = 44100.0f;
    .local/miniacid/src/dsp/transient_shaper.h:33:  float sampleRate_ = 44100.0f;
    .local/miniacid/src/dsp/miniacid_engine.h:20:static const int SAMPLE_RATE = 22050;        // Hz
    .local/miniacid/src/dsp/miniacid_engine.h:21:static const int AUDIO_BUFFER_SAMPLES = 256; // per buffer, mono
    .local/miniacid/src/dsp/miniacid_engine.h:44:  // for 2 voices at 22050 Hz, this is the max that the cardputer can handle.
    .local/miniacid/src/dsp/miniacid_engine.h:309:  int16_t lastBuffer[AUDIO_BUFFER_SAMPLES];
    .local/miniacid/src/dsp/mini_tb303.cpp:42:  if (sampleRateHz <= 0.0f) sampleRateHz = 44100.0f;
    .local/miniacid/src/dsp/mini_drumvoices.cpp:118:  if (sampleRateHz <= 0.0f) sampleRateHz = 44100.0f;
    .local/miniacid/src/dsp/mini_drumvoices.cpp:634:  if (sampleRateHz <= 0.0f) sampleRateHz = 44100.0f;
    .local/miniacid/src/dsp/mini_drumvoices.cpp:1097:  if (sampleRateHz <= 0.0f) sampleRateHz = 44100.0f;
    .local/miniacid/src/dsp/drum_reverb.h:82:  float sampleRate_ = 44100.0f;
    .local/miniacid/src/dsp/miniacid_engine.cpp:56:constexpr uint8_t kAutomationSampleStride = static_cast<uint8_t>(MINIACID_AUTOMATION_SAMPLE_STRIDE);
    .local/miniacid/src/dsp/miniacid_engine.cpp:162:  if (sr <= 0.0f) sr = 44100.0f;
    .local/miniacid/src/dsp/miniacid_engine.cpp:272:  if (sampleRateValue <= 0.0f) sampleRateValue = 44100.0f;
    .local/miniacid/src/dsp/miniacid_engine.cpp:363:  for (int i = 0; i < AUDIO_BUFFER_SAMPLES; ++i) lastBuffer[i] = 0;
    .local/miniacid/src/dsp/miniacid_engine.cpp:1437:  if (copyCount > AUDIO_BUFFER_SAMPLES) copyCount = AUDIO_BUFFER_SAMPLES;
    .local/miniacid/src/dsp/filter.cpp:7:  if (_sampleRate <= 0.0f) _sampleRate = 44100.0f;
    .local/miniacid/src/dsp/filter.cpp:17:  if (sr <= 0.0f) sr = 44100.0f;
    .local/miniacid/src/miniacid_config.h:17:#ifndef MINIACID_AUTOMATION_SAMPLE_STRIDE
    .local/miniacid/src/miniacid_config.h:19:// #define MINIACID_AUTOMATION_SAMPLE_STRIDE 8
    .local/miniacid/src/miniacid_config.h:20:// #define MINIACID_AUTOMATION_SAMPLE_STRIDE 16
    .local/miniacid/src/miniacid_config.h:21:// #define MINIACID_AUTOMATION_SAMPLE_STRIDE 32
    .local/miniacid/src/miniacid_config.h:22:#define MINIACID_AUTOMATION_SAMPLE_STRIDE 255
    .local/miniacid/src/miniacid_config.h:25:#if MINIACID_AUTOMATION_SAMPLE_STRIDE < 1
    .local/miniacid/src/miniacid_config.h:26:#undef MINIACID_AUTOMATION_SAMPLE_STRIDE
    .local/miniacid/src/miniacid_config.h:27:#define MINIACID_AUTOMATION_SAMPLE_STRIDE 1
    ✓ • 0ms

## Activity

    $ rg -n 'sampleRate|sample_rate|delayBuffer|delayLine|samplesPerStep|0\.99[0-9]|\bsr\b' .local/miniacid/src/dsp | head -115
    .local/miniacid/src/dsp/transient_shaper.h:10:  void setSampleRate(float sr);
    .local/miniacid/src/dsp/transient_shaper.h:19:    void setSampleRate(float sr);
    .local/miniacid/src/dsp/transient_shaper.h:26:    float sampleRate = 44100.0f;
    .local/miniacid/src/dsp/transient_shaper.h:33:  float sampleRate_ = 44100.0f;
    .local/miniacid/src/dsp/mini_tb303.cpp:11:TB303Voice::TB303Voice(float sampleRate)
    .local/miniacid/src/dsp/mini_tb303.cpp:12:  : sampleRate(sampleRate),
    .local/miniacid/src/dsp/mini_tb303.cpp:17:  setSampleRate(sampleRate);
    .local/miniacid/src/dsp/mini_tb303.cpp:41:void TB303Voice::setSampleRate(float sampleRateHz) {
    .local/miniacid/src/dsp/mini_tb303.cpp:42:  if (sampleRateHz <= 0.0f) sampleRateHz = 44100.0f;
    .local/miniacid/src/dsp/mini_tb303.cpp:43:  sampleRate = sampleRateHz;
    .local/miniacid/src/dsp/mini_tb303.cpp:44:  invSampleRate = 1.0f / sampleRate;
    .local/miniacid/src/dsp/mini_tb303.cpp:45:  nyquist = sampleRate * 0.5f;
    .local/miniacid/src/dsp/mini_tb303.cpp:47:    filter->setSampleRate(sampleRate);
    .local/miniacid/src/dsp/mini_tb303.cpp:128:    float decaySamples = decayMs * sampleRate * 0.001f;
    .local/miniacid/src/dsp/mini_tb303.cpp:208:      filter = std::make_unique<ChamberlinFilterLp>(sampleRate);
    .local/miniacid/src/dsp/mini_tb303.cpp:211:      filter = std::make_unique<ChamberlinFilterBp>(sampleRate);
    .local/miniacid/src/dsp/mini_tb303.cpp:214:      filter = std::make_unique<ChamberlinFilterHp>(sampleRate);
    .local/miniacid/src/dsp/mini_tb303.cpp:217:      filter = std::make_unique<ChamberlinFilterLp>(sampleRate);
    .local/miniacid/src/dsp/transient_shaper.cpp:21:void TransientShaper::setSampleRate(float sr) {
    .local/miniacid/src/dsp/transient_shaper.cpp:22:  if (sr <= 0.0f) return;
    .local/miniacid/src/dsp/transient_shaper.cpp:23:  sampleRate_ = sr;
    .local/miniacid/src/dsp/transient_shaper.cpp:24:  fastEnv_.setSampleRate(sr);
    .local/miniacid/src/dsp/transient_shaper.cpp:25:  slowEnv_.setSampleRate(sr);
    .local/miniacid/src/dsp/transient_shaper.cpp:60:void TransientShaper::EnvelopeFollower::setSampleRate(float sr) {
    .local/miniacid/src/dsp/transient_shaper.cpp:61:  if (sr <= 0.0f) return;
    .local/miniacid/src/dsp/transient_shaper.cpp:62:  sampleRate = sr;
    .local/miniacid/src/dsp/transient_shaper.cpp:70:  attackCoeff = std::exp(-1.0f / (attackTime * sampleRate));
    .local/miniacid/src/dsp/transient_shaper.cpp:71:  releaseCoeff = std::exp(-1.0f / (releaseTime * sampleRate));
    .local/miniacid/src/dsp/mini_drumvoices.h:18:  virtual void setSampleRate(float sampleRate) = 0;
    .local/miniacid/src/dsp/mini_drumvoices.h:45:  explicit TR808DrumSynthVoice(float sampleRate);
    .local/miniacid/src/dsp/mini_drumvoices.h:48:  void setSampleRate(float sampleRate) override;
    .local/miniacid/src/dsp/mini_drumvoices.h:183:  float sampleRate;
    .local/miniacid/src/dsp/mini_drumvoices.h:193:  explicit TR909DrumSynthVoice(float sampleRate);
    .local/miniacid/src/dsp/mini_drumvoices.h:196:  void setSampleRate(float sampleRate) override;
    .local/miniacid/src/dsp/mini_drumvoices.h:331:  float sampleRate;
    .local/miniacid/src/dsp/mini_drumvoices.h:341:  explicit TR606DrumSynthVoice(float sampleRate);
    .local/miniacid/src/dsp/mini_drumvoices.h:344:  void setSampleRate(float sampleRate) override;
    .local/miniacid/src/dsp/mini_drumvoices.h:457:  float sampleRate;
    .local/miniacid/src/dsp/miniacid_engine.h:30:  explicit TempoDelay(float sampleRate);
    .local/miniacid/src/dsp/miniacid_engine.h:33:  void setSampleRate(float sr);
    .local/miniacid/src/dsp/miniacid_engine.h:50:  float sampleRate;
    .local/miniacid/src/dsp/miniacid_engine.h:75:  MiniAcid(float sampleRate, SceneStorage* sceneStorage);
    .local/miniacid/src/dsp/miniacid_engine.h:83:  float sampleRate() const;
    .local/miniacid/src/dsp/miniacid_engine.h:264:  float sampleRateValue;
    .local/miniacid/src/dsp/miniacid_engine.h:292:  float samplesPerStep;
    .local/miniacid/src/dsp/drum_reverb.h:11:  void setSampleRate(float sr);
    .local/miniacid/src/dsp/drum_reverb.h:23:    void setCutoff(float cutoffHz, float sampleRate);
    .local/miniacid/src/dsp/drum_reverb.h:39:    void setCutoff(float cutoffHz, float sampleRate);
    .local/miniacid/src/dsp/drum_reverb.h:82:  float sampleRate_ = 44100.0f;
    .local/miniacid/src/dsp/drum_reverb.cpp:13:float clampCutoff(float cutoff, float sampleRate) {
    .local/miniacid/src/dsp/drum_reverb.cpp:14:  float maxCutoff = sampleRate * 0.45f;
    .local/miniacid/src/dsp/drum_reverb.cpp:32:void DrumReverb::OnePoleLP::setCutoff(float cutoffHz, float sampleRate) {
    .local/miniacid/src/dsp/drum_reverb.cpp:33:  float cutoff = clampCutoff(cutoffHz, sampleRate);
    .local/miniacid/src/dsp/drum_reverb.cpp:34:  float omega = 2.0f * kPi * cutoff / sampleRate;
    .local/miniacid/src/dsp/drum_reverb.cpp:38:void DrumReverb::OnePoleHPF::setCutoff(float cutoffHz, float sampleRate) {
    .local/miniacid/src/dsp/drum_reverb.cpp:39:  float cutoff = clampCutoff(cutoffHz, sampleRate);
    .local/miniacid/src/dsp/drum_reverb.cpp:40:  float omega = 2.0f * kPi * cutoff / sampleRate;
    .local/miniacid/src/dsp/drum_reverb.cpp:81:  setSampleRate(sampleRate_);
    .local/miniacid/src/dsp/drum_reverb.cpp:100:void DrumReverb::setSampleRate(float sr) {
    .local/miniacid/src/dsp/drum_reverb.cpp:101:  if (sr <= 0.0f) return;
    .local/miniacid/src/dsp/drum_reverb.cpp:102:  sampleRate_ = sr;
    .local/miniacid/src/dsp/drum_reverb.cpp:103:  inputHpf_.setCutoff(3000.0f, sampleRate_);
    .local/miniacid/src/dsp/drum_reverb.cpp:104:  outputHpf_.setCutoff(2000.0f, sampleRate_);
    .local/miniacid/src/dsp/drum_reverb.cpp:105:  outputLpf_.setCutoff(12000.0f, sampleRate_);
    .local/miniacid/src/dsp/drum_reverb.cpp:131:    float delaySeconds = static_cast<float>(combDelay_[i].size()) / sampleRate_;
    .local/miniacid/src/dsp/drum_reverb.cpp:136:    combDamp_[i].setCutoff(dampCutoff, sampleRate_);
    .local/miniacid/src/dsp/miniacid_engine.cpp:136:TempoDelay::TempoDelay(float sampleRate)
    .local/miniacid/src/dsp/miniacid_engine.cpp:140:    sampleRate(0.0f),
    .local/miniacid/src/dsp/miniacid_engine.cpp:146:  setSampleRate(sampleRate);
    .local/miniacid/src/dsp/miniacid_engine.cpp:161:void TempoDelay::setSampleRate(float sr) {
    .local/miniacid/src/dsp/miniacid_engine.cpp:162:  if (sr <= 0.0f) sr = 44100.0f;
    .local/miniacid/src/dsp/miniacid_engine.cpp:163:  sampleRate = sr;
    .local/miniacid/src/dsp/miniacid_engine.cpp:164:  maxDelaySamples = static_cast<int>(sampleRate * kMaxDelaySeconds);
    .local/miniacid/src/dsp/miniacid_engine.cpp:179:  int samples = static_cast<int>(delaySeconds * sampleRate);
    .local/miniacid/src/dsp/miniacid_engine.cpp:232:MiniAcid::MiniAcid(float sampleRate, SceneStorage* sceneStorage)
    .local/miniacid/src/dsp/miniacid_engine.cpp:233:  : voice303(sampleRate),
    .local/miniacid/src/dsp/miniacid_engine.cpp:234:    voice3032(sampleRate),
    .local/miniacid/src/dsp/miniacid_engine.cpp:235:    sampleRateValue(sampleRate),
    .local/miniacid/src/dsp/miniacid_engine.cpp:256:    samplesPerStep(0.0f),
    .local/miniacid/src/dsp/miniacid_engine.cpp:264:    delay303(sampleRate),
    .local/miniacid/src/dsp/miniacid_engine.cpp:265:    delay3032(sampleRate),
    .local/miniacid/src/dsp/miniacid_engine.cpp:272:  if (sampleRateValue <= 0.0f) sampleRateValue = 44100.0f;
    .local/miniacid/src/dsp/miniacid_engine.cpp:274:  drumTransientShaper.setSampleRate(sampleRateValue);
    .local/miniacid/src/dsp/miniacid_engine.cpp:275:  drumReverb.setSampleRate(sampleRateValue);
    .local/miniacid/src/dsp/miniacid_engine.cpp:375:  samplesIntoStep = static_cast<unsigned long>(samplesPerStep);
    .local/miniacid/src/dsp/miniacid_engine.cpp:410:float MiniAcid::sampleRate() const { return sampleRateValue; }
    .local/miniacid/src/dsp/miniacid_engine.cpp:417:  if (samplesPerStep <= 0.0f) return 0.0f;
    .local/miniacid/src/dsp/miniacid_engine.cpp:418:  float frac = static_cast<float>(samplesIntoStep) / samplesPerStep;
    .local/miniacid/src/dsp/miniacid_engine.cpp:771:      drums = new (&drum_storage_) TR808DrumSynthVoice(sampleRateValue);
    .local/miniacid/src/dsp/miniacid_engine.cpp:774:      drums = new (&drum_storage_) TR909DrumSynthVoice(sampleRateValue);
    .local/miniacid/src/dsp/miniacid_engine.cpp:777:      drums = new (&drum_storage_) TR606DrumSynthVoice(sampleRateValue);
    .local/miniacid/src/dsp/miniacid_engine.cpp:1245:  samplesPerStep = sampleRateValue * 60.0f / (bpmValue * 4.0f);
    .local/miniacid/src/dsp/miniacid_engine.cpp:1356:      if (samplesIntoStep >= (unsigned long)samplesPerStep) {
    .local/miniacid/src/dsp/miniacid_engine.cpp:1364:      float frac = samplesPerStep > 0.0f ? static_cast<float>(samplesIntoStep) / samplesPerStep : 0.0f;
    .local/miniacid/src/dsp/filter.h:10:  virtual void setSampleRate(float sr) = 0;
    .local/miniacid/src/dsp/filter.h:16:  explicit ChamberlinFilterBase(float sampleRate);
    .local/miniacid/src/dsp/filter.h:18:  void setSampleRate(float sr);
    .local/miniacid/src/dsp/filter.h:25:  float _sampleRate;
    .local/miniacid/src/dsp/filter.h:30:  explicit ChamberlinFilterLp(float sampleRate) : ChamberlinFilterBase(sampleRate) {}
    .local/miniacid/src/dsp/filter.h:32:  void setSampleRate(float sr) override { ChamberlinFilterBase::setSampleRate(sr); }
    .local/miniacid/src/dsp/filter.h:38:  explicit ChamberlinFilterBp(float sampleRate) : ChamberlinFilterBase(sampleRate) {}
    .local/miniacid/src/dsp/filter.h:40:  void setSampleRate(float sr) override { ChamberlinFilterBase::setSampleRate(sr); }
    .local/miniacid/src/dsp/filter.h:46:  explicit ChamberlinFilterHp(float sampleRate) : ChamberlinFilterBase(sampleRate) {}
    .local/miniacid/src/dsp/filter.h:48:  void setSampleRate(float sr) override { ChamberlinFilterBase::setSampleRate(sr); }
    .local/miniacid/src/dsp/mini_drumvoices.cpp:6:TR808DrumSynthVoice::TR808DrumSynthVoice(float sampleRate)
    .local/miniacid/src/dsp/mini_drumvoices.cpp:7:  : sampleRate(sampleRate),
    .local/miniacid/src/dsp/mini_drumvoices.cpp:9:  setSampleRate(sampleRate);
    .local/miniacid/src/dsp/mini_drumvoices.cpp:21:  kickAmpDecay = 0.9995f;
    .local/miniacid/src/dsp/mini_drumvoices.cpp:117:void TR808DrumSynthVoice::setSampleRate(float sampleRateHz) {
    .local/miniacid/src/dsp/mini_drumvoices.cpp:118:  if (sampleRateHz <= 0.0f) sampleRateHz = 44100.0f;
    .local/miniacid/src/dsp/mini_drumvoices.cpp:119:  sampleRate = sampleRateHz;
    .local/miniacid/src/dsp/mini_drumvoices.cpp:120:  invSampleRate = 1.0f / sampleRate;
    .local/miniacid/src/dsp/mini_drumvoices.cpp:132:  kickAmpDecay = accent ? 0.99965f : 0.9995f;
    .local/miniacid/src/dsp/mini_drumvoices.cpp:162:  openHatEnvAmp = accent ? 0.999f : 0.9f;
    .local/miniacid/src/dsp/mini_drumvoices.cpp:278:  kickEnvPitch *= 0.997f;
    ✓ • 0ms

## Assistant

I’d make **44.1 kHz the native synthesis and WAV recording rate** starting with Imp’s first milestone. The sequencer already calculates step length from the engine rate, but some drum envelopes use fixed multipliers per sample. At twice the rate, those envelopes decay in half the time unless Imp adjusts them. The ADV sound is a good reference for that check. [Sequencer timing](/home/rev/dev/zeroacid/.local/miniacid/src/dsp/miniacid_engine.cpp:1245) · [Drum envelope](/home/rev/dev/zeroacid/.local/miniacid/src/dsp/mini_drumvoices.cpp:278)

**Send this to Imp now.** It updates both the playable-package milestone and the later recording prompt.

> Amend the zeroacid port to synthesize at **44,100 Hz** on desktop and Zero. Keep the master output signed 16-bit mono. Use one engine-rate setting for synthesis, transport, and WAV export. If the Linux playback device negotiates another rate or channel count, convert at the output boundary.
>
> Preserve the musical behavior of existing ADV scenes. Compare a fixed scene at upstream 22,050 Hz and ZeroAcid 44,100 Hz. Check note pitch, pattern duration, drum decay, slides, delay/reverb timing, and automation. Audit fixed per-sample coefficients and sample-count constants. A useful first check is that a 16-step pattern at 120 BPM still takes two seconds and an isolated 808 kick rings for roughly the same duration at both rates.
>
> For the first package, report the engine rate, negotiated device format, and playback buffer size. For the recording milestone, verify an exported WAV is 44,100 Hz, 16-bit mono and plays back at the expected pitch and duration. At release qualification, check for underruns on the physical Zero while a busy song plays, records, and is edited.

## User

Plesae look at the current state of the project. I suspect it got interrupted and didn't finish an implementation round. Look for usaility and UI improvements and create a prompt for me to give to Imp. It'd be nice to find a key combo that is more natural on the Zero. I suspect we'll do a lot of remapping of keys. The keys are a ortho grid vs a staggered keyboard on the ADV, so the MiniAcid key placement doesn't feel quite right.

## Assistant

I’ll review the current checkout against the port milestones, then trace how the editor handles keys on the Zero. I’ll use the CardputerZero UI and peripheral skills to ground Imp’s prompt in the implemented controls and the physical layout.

## Activity

    $ cat .agents/skills/cardputerzero-{ui-feature,peripherals}/SKILL.md; cat .agents/skills/cardputerzero-{ui-feature/references/architecture,peripherals/references/peripheral-map}.md
    ---
    name: cardputerzero-ui-feature
    description: Implement or modify CardputerZero Template LVGL screens, widgets, state, navigation, themes, and keyboard interactions while preserving the repository's MVVM and reactive-binding architecture. Do not use for packaging or low-level peripheral integration.
    ---
    
    # CardputerZero UI Feature
    
    Implement UI work in the existing C++17/LVGL 9.5 structure. Read
    [references/architecture.md](references/architecture.md) before changing a screen, widget,
    navigation flow, theme behavior, or shared UI state.
    
    ## Workflow
    
    1. Inspect the current screen, related model/view-model state, reactive bindings, and input routes.
    2. Put durable application state in `src/model`, UI-facing actions and subjects in
       `src/viewmodel`, LVGL objects in `src/view`, and hardware-facing behavior in `src/platform`.
    3. Prefer existing `reactive::bind_*`, `reactive::observe_obj`, theme roles, and shared widgets.
    4. Keep LVGL ownership explicit. Bind observers to LVGL objects when possible and release any
       manually owned observer, timer, input listener, or resource during teardown.
    5. Preserve the 320x170 device viewport, title/navigation regions, light and dark themes, and
       keyboard-only operation.
    6. Build with the current host preset. Run the desktop simulator for visual or interaction work.
    7. Exercise every changed state with keyboard input and verify both themes. For platform-guarded
       code, also configure or build the relevant device preset when its toolchain is available.
    
    ## Boundaries
    
    - Do not place business state directly in LVGL callbacks when it belongs in the model or view model.
    - Do not add a second reactive framework or UI toolkit.
    - Do not edit generated files under `build/`, `.cache/`, `dist/`, or `temp/`.
    - Do not claim hardware support from a desktop simulation. Use the peripheral skill for hardware
      behavior and the package-release skill for release metadata.
    
    ---
    name: cardputerzero-peripherals
    description: Explain or integrate CardputerZero display, keyboard, camera, audio, IMU, network, Bluetooth, GPIO, I2C, SPI, UART, USB, HDMI, IR, power, backlight, and device-status APIs using repository-contained interface and lifecycle guidance. Do not infer hardware support from app-builder.json permissions alone.
    ---
    
    # CardputerZero Peripherals
    
    Use the current repository as the source of truth. Read
    [references/peripheral-map.md](references/peripheral-map.md), then load only the bundled reference
    for the requested capability.
    
    ## Portability
    
    - Refer only to files in this Skill or paths relative to the repository root.
    - Do not require another checkout, a sibling repository, a user home directory, or an absolute
      workstation path.
    - Target Linux interfaces such as /dev, /sys, and D-Bus names are runtime contracts, not
      workstation paths. Label them as device-only when explaining them.
    
    ## Source Priority
    
    1. Existing implementation and callers in the current repository.
    2. The matching API pattern and lifecycle guidance bundled under references/.
    3. Current CMake dependency detection and Debian runtime setup in this repository.
    4. The target device's actual interfaces and runtime state when on-device diagnosis is requested.
    
    Bundled API patterns describe known integration shapes. They are not proof that the corresponding
    headers, libraries, kernel nodes, or physical peripherals already exist in the current application.
    
    ## Explain A Peripheral
    
    Describe:
    
    - support status: implemented, reference-pattern, simulated, unknown, or unsupported;
    - the target Linux interface and physical connection;
    - the public C++ API and ownership model;
    - build and runtime dependencies;
    - initialization, normal operation, error handling, and cleanup;
    - desktop behavior versus real-device behavior;
    - a minimal usage sequence based on the bundled reference;
    - package permission and service implications.
    
    ## Integrate A Peripheral
    
    1. Inspect src/platform, its callers, and the relevant CMake/package files before adding code.
    2. Read only the matching bundled reference and reconcile its API pattern with existing repository
       conventions.
    3. Add the smallest platform abstraction and only the required system library or Linux interface.
    4. Provide a desktop implementation or an explicit unsupported result. Never return fake hardware
       success.
    5. Keep blocking I/O and long scans out of the LVGL event path. Define ownership and cancellation
       for sessions, threads, file descriptors, GPIO lines, requests, and callbacks.
    6. Verify the desktop build when applicable and the cp0-cross build for device-only code. Use a
       real device only when requested and available.
    7. Record the required upload permission, but update app-builder.json only during final release
       preparation after the feature is shipped.
    
    ## Safety Boundaries
    
    - Camera and microphone use requires clear user-facing privacy behavior.
    - Confirm board revision, connector, pin, voltage, direction, bus, address, and ownership before
      driving GPIO, I2C, SPI, UART, IR, or external modules.
    - Poweroff, reboot, firmware updates, destructive writes, network transmission, deployment, and
      upload require separate explicit authorization.
    - A header, library, device-tree node, or permission flag alone does not prove that physical
      hardware is present or usable.
    # Template UI Architecture
    
    ## Stable Constraints
    
    - Language: C++17.
    - UI: LVGL 9.5.
    - Desktop preview: SDL2 compositor around a 320x170 LVGL display.
    - Device display: Linux fbdev by default, optional DRM/KMS.
    - Build entrypoint: repository `CMakePresets.json`.
    
    ## Layer Map
    
    | Concern | Location | Rule |
    | --- | --- | --- |
    | Application state | `src/model` | Keep LVGL types out unless an existing contract requires them. |
    | UI actions and observable state | `src/viewmodel` | Publish model state through the existing subject wrappers. |
    | Subject and binding helpers | `src/reactive` | Reuse before writing custom observer plumbing. |
    | Screens | `src/view/screens` | Derive from `BaseScreen`; build page content under its content root. |
    | Reusable widgets | `src/view/widgets` | Derive from `BaseWidgets`; make ownership and teardown explicit. |
    | Theme and layout constants | `src/view/theme.*`, `src/view/ui_const.h` | Preserve light/dark behavior and the fixed device viewport. |
    | Lifecycle and screen routing | `src/app` | Keep deferred screen switching and application lifetime here. |
    | Hardware-facing behavior | `src/platform` | Separate desktop and device behavior with existing compile guards. |
    
    The intended data flow is:
    
    ```text
    input -> widget callback -> BaseViewModel action -> BaseModel update
          -> LVGL subject -> reactive binding/observer -> rendered object
    ```
    
    ## Adding A Screen
    
    Inspect the current implementations before editing. A normal screen addition touches:
    
    1. `model::AppPage` and any durable state;
    2. `BaseViewModel` actions and subjects;
    3. a `BaseScreen` subclass under `src/view/screens`;
    4. `ScreenManager` construction and deferred page dispatch;
    5. navigation icons, callbacks, and keyboard behavior;
    6. help text or screenshots when user-visible controls change.
    
    `ScreenManager` uses deferred switching. Preserve that behavior instead of deleting the current
    screen from inside an LVGL observer callback.
    
    ## Adding A Widget
    
    - Build under `parent_` and store the top-level object in `core_obj_`.
    - Prefer object-bound observers such as `reactive::observe_obj`.
    - Use the shared theme roles and palette rather than duplicating colors.
    - Unregister global input listeners, timers, or non-object-bound observers in teardown.
    - Keep button labels and hit targets usable at 320x170.
    
    ## Verification
    
    Select the existing host preset from `CMakePresets.json`, then configure and build its Debug
    variant. For visual work, run the simulator and check:
    
    - both light and dark themes;
    - navigation with keys `4` through `8`;
    - `ESC`, left/right, help, and screenshot behavior when relevant;
    - page transitions, overlays, long press, and focus states;
    - text clipping and layout at the native 320x170 viewport.
    
    There is no general Template test suite at present. Compile and interactive verification are the
    minimum evidence; platform work may additionally require `cp0-cross`.
    
    # Peripheral Capability Index
    
    Use this file as a router. Read only the reference containing the requested capability. The API
    patterns are self-contained guidance for implementing services under src/platform; inspect the
    repository first because some services may already exist or use different names.
    
    | Capability | Read next | Target backend | Upload permission |
    | --- | --- | --- | --- |
    | Camera preview | [media-and-sensors.md](media-and-sensors.md) | libcamera; RGB565 frames | camera |
    | Recording, playback, UI sounds | [media-and-sensors.md](media-and-sensors.md) | miniaudio | microphone for capture |
    | Headphone detection | [media-and-sensors.md](media-and-sensors.md) | GPIO or input-switch state | Confirm upload schema |
    | BMI270/BMM150 IMU | [media-and-sensors.md](media-and-sensors.md) | Linux IIO and I2C sysfs | imu |
    | Wi-Fi and Ethernet | [connectivity.md](connectivity.md) | NetworkManager/libnm | network |
    | Internet and throughput test | [connectivity.md](connectivity.md) | HTTPS probe, libiperf, libsctp | network |
    | Bluetooth scan | [connectivity.md](connectivity.md) | BlueZ over GIO/D-Bus | Confirm upload schema |
    | GPIO | [hardware-io-and-system.md](hardware-io-and-system.md) | libgpiod; selected sysfs controls | additional_hardware |
    | I2C | [hardware-io-and-system.md](hardware-io-and-system.md) | /dev/i2c-*; Linux ioctl | additional_hardware |
    | SPI | [hardware-io-and-system.md](hardware-io-and-system.md) | /dev/spidev*; Linux ioctl | additional_hardware |
    | UART | [hardware-io-and-system.md](hardware-io-and-system.md) | libserialport | additional_hardware |
    | USB enumeration | [hardware-io-and-system.md](hardware-io-and-system.md) | libudev and sysfs | additional_hardware |
    | HDMI status/output | [hardware-io-and-system.md](hardware-io-and-system.md) | DRM connector sysfs and LVGL DRM | external_display |
    | IR send/receive | [hardware-io-and-system.md](hardware-io-and-system.md) | Linux LIRC | additional_hardware |
    | Battery and power actions | [hardware-io-and-system.md](hardware-io-and-system.md) | power-supply sysfs; systemd/logind | Confirm upload schema |
    | Backlight | [hardware-io-and-system.md](hardware-io-and-system.md) | backlight sysfs | Confirm upload schema |
    | Device identity/status | [hardware-io-and-system.md](hardware-io-and-system.md) | device tree and sysfs | None by default |
    | Keyboard/input routing | [hardware-io-and-system.md](hardware-io-and-system.md) | evdev and LVGL input | None |
    | Internal LCD | [hardware-io-and-system.md](hardware-io-and-system.md) | fbdev or DRM/KMS | None |
    
    Permission values describe shipped behavior. They do not install libraries, grant access to device
    nodes, create udev/polkit rules, or prove physical support.
    ✓ • 0ms

## Activity

    $ rg --files | rg -v 'vendor|third_party|assets/' |head -230
    README.md
    tests/rate_probe.cpp
    tests/compare-rates.sh
    CMakeLists.txt
    vcpkg.json
    deploy.sh
    screenshot/zeroacid-song-editor.png
    screenshot/zeroacid-bass-editor.png
    screenshot/zeroacid-stopped-dark.png
    screenshot/zeroacid-playing-light.png
    screenshot/win_screenshot.png
    screenshot/linux_screenshot.png
    screenshot/darwin_screenshot.png
    screenshot/app-simulator-light-darwin.png
    screenshot/app-simulator-dark-darwin.png
    config/zeroacid.conf
    cmake/cm0-package.cmake
    cmake/toolchains/cp0-aarch64-linux-gnu.cmake
    cmake/templates/app.desktop.in
    cmake/templates/conffiles.in
    cmake/templates/app.service.in
    app-builder.json
    LICENSE
    CMakePresets.json
    vcpkg-configuration.json
    src/viewmodel/base_viewmodel.h
    src/viewmodel/base_viewmodel.cpp
    src/model/scene_session.cpp
    src/model/scene_session.h
    src/model/pattern.cpp
    src/model/pattern.h
    src/model/wav_export.cpp
    src/model/wav_export.h
    src/model/base_model.h
    src/model/base_model.cpp
    src/main.cpp
    src/view/canvas_gfx.cpp
    src/view/canvas_gfx.h
    src/logger/logger.h
    src/logger/logger.cpp
    src/config/lv_conf_desktop.h
    src/config/lv_conf_cm0.h
    src/config/lv_conf.h
    src/view/widgets/navbar.cpp
    src/view/widgets/toast.h
    src/view/widgets/toast.cpp
    src/view/widgets/titlebar.h
    src/view/widgets/titlebar.cpp
    src/view/widgets/navbar.h
    src/view/widgets/icon_button.h
    src/view/widgets/icon_button.cpp
    src/view/widgets/help_popup.h
    src/view/widgets/help_popup.cpp
    src/view/widgets/base_widget.h
    src/view/ui_const.h
    src/view/theme.h
    src/view/theme.cpp
    src/view/screens/editor_screen.cpp
    src/view/screens/editor_screen.h
    src/view/screens/base_screen.h
    src/view/screens/base_screen.cpp
    src/app/desktop_simulator_frame.cpp
    src/app/app.cpp
    src/app/asset_manager.cpp
    src/app/desktop_virtual_keypad.h
    src/app/desktop_virtual_keypad.cpp
    src/app/desktop_simulator_frame.h
    src/app/asset_manager.h
    src/app/application_config.h
    src/app/application_config.cpp
    src/app/app.h
    src/reactive/subjects.h
    src/reactive/subjects.cpp
    src/reactive/bindings.h
    src/reactive/bindings.cpp
    src/platform/device_status.h
    src/platform/device_status.cpp
    src/platform/screenshot_service.h
    src/platform/linux_input.h
    src/platform/screenshot_service.cpp
    src/platform/pattern_playback.cpp
    src/platform/pattern_playback.h
    src/platform/linux_input.cpp
    ✓ • 0ms

## Activity

    $ git status --short --branch && git log -6 --oneline && ls -la
    ## main...origin/main [ahead 1]
     M CMakeLists.txt
     M README.md
     M app-builder.json
     M cmake/cm0-package.cmake
     M cmake/templates/app.desktop.in
     M cmake/templates/conffiles.in
     D config/template-app.conf
     M deploy.sh
     M src/app/app.cpp
     M src/app/app.h
     M src/app/asset_manager.cpp
     M src/app/desktop_simulator_frame.cpp
     M src/app/desktop_simulator_frame.h
     M src/app/desktop_virtual_keypad.cpp
     M src/app/desktop_virtual_keypad.h
     D src/app/screen_manager.h
     D src/app/screen_namager.cpp
     M src/config/lv_conf_desktop.h
     M src/main.cpp
     M src/model/base_model.cpp
     M src/model/base_model.h
     M src/platform/linux_input.cpp
     M src/platform/linux_input.h
     M src/platform/screenshot_service.cpp
     D src/view/screens/apple_screen.cpp
     D src/view/screens/apple_screen.h
     M src/view/screens/base_screen.cpp
     M src/view/screens/base_screen.h
     D src/view/screens/butter_screen.cpp
     D src/view/screens/butter_screen.h
     M src/view/widgets/help_popup.cpp
     M src/view/widgets/help_popup.h
     M src/view/widgets/navbar.cpp
     M src/view/widgets/navbar.h
     M src/viewmodel/base_viewmodel.cpp
     M src/viewmodel/base_viewmodel.h
     M vcpkg.json
    ?? assets/images/zeroacid.png
    ?? config/zeroacid.conf
    ?? screenshot/zeroacid-bass-editor.png
    ?? screenshot/zeroacid-playing-light.png
    ?? screenshot/zeroacid-song-editor.png
    ?? screenshot/zeroacid-stopped-dark.png
    ?? src/model/pattern.cpp
    ?? src/model/pattern.h
    ?? src/model/scene_session.cpp
    ?? src/model/scene_session.h
    ?? src/model/wav_export.cpp
    ?? src/model/wav_export.h
    ?? src/platform/pattern_playback.cpp
    ?? src/platform/pattern_playback.h
    ?? src/view/canvas_gfx.cpp
    ?? src/view/canvas_gfx.h
    ?? src/view/screens/editor_screen.cpp
    ?? src/view/screens/editor_screen.h
    ?? tests/
    ?? third_party/
    22c9d6f ignore .local/
    477fa6d Change revision placeholder from m5stack1 to rev1
    80ca83e fix: popup hint
    014130f fix the fmt compatibility issue
    b6e5435 feat: ship deliberately invalid placeholder metadata in the template
    860a2f7 feat: migrate app-builder.json to store-nested metadata schema
    total 68
    drwxr-xr-x 1 rev rev   408 Dec  1 23:19 .
    drwxr-xr-x 1 rev rev   518 Dec  1 17:54 ..
    drwxr-xr-x 1 rev rev    12 Dec  1 17:36 .agents
    dr-xr-xr-x 2 rev rev    40 Dec  1 23:19 .aws
    drwxr-xr-x 1 rev rev   580 Dec  1 21:19 .cache
    dr-xr-xr-x 2 rev rev    40 Dec  1 23:19 .codex
    drwxr-xr-x 1 rev rev   150 Dec  1 17:43 .git
    -rw-r--r-- 1 rev rev  1975 Dec  1 17:42 .gitignore
    drwxr-xr-x 1 rev rev    16 Dec  1 17:54 .local
    -rw-r--r-- 1 rev rev 21647 Dec  1 21:15 CMakeLists.txt
    -rw-r--r-- 1 rev rev  8563 Dec  1 17:36 CMakePresets.json
    -rw-r--r-- 1 rev rev  1088 Dec  1 17:36 LICENSE
    -rw-r--r-- 1 rev rev  5646 Dec  1 21:23 README.md
    -rw-r--r-- 1 rev rev   948 Dec  1 21:30 app-builder.json
    drwxr-xr-x 1 rev rev    32 Dec  1 17:36 assets
    drwxr-xr-x 1 rev rev    96 Dec  1 18:07 build
    drwxr-xr-x 1 rev rev    72 Dec  1 20:28 cmake
    drwxr-xr-x 1 rev rev    26 Dec  1 18:04 config
    -rwxr-xr-x 1 rev rev  1119 Dec  1 18:04 deploy.sh
    drwxr-xr-x 1 rev rev   216 Dec  1 23:13 dist
    drwxr-xr-x 1 rev rev   434 Dec  1 21:30 screenshot
    drwxr-xr-x 1 rev rev   114 Dec  1 17:36 src
    drwxr-xr-x 1 rev rev    60 Dec  1 20:20 tests
    drwxr-xr-x 1 rev rev    16 Dec  1 18:04 third_party
    -rw-r--r-- 1 rev rev   166 Dec  1 17:36 vcpkg-configuration.json
    -rw-r--r-- 1 rev rev   556 Dec  1 18:04 vcpkg.json
    ✓ • 0ms

## Activity

    $ rg -n -i 'shortcut|keyboard|exit|transport|milestone|record|known|TODO|44100|44,100' README* docs* 2>/dev/null |head -180; ls build dist screenshot
    README.md:5:## Keyboard
    README.md:15:| Ctrl+Q | Exit to the launcher |
    README.md:18:On the Zero's documented keymap, Fn+F/Z/X/C emits Up/Left/Down/Right. Sym+U/I emits brackets and Fn+L/M emits Page Up/Down. Fn+H opens contextual help and Fn+J takes a screenshot. The small `^Q EXIT` label in the instrument header is the Ctrl+Q shortcut.
    README.md:30:The editor and sound producer share one MiniAcid instance. Keyboard edits, drawing and waveform reads run on the UI thread under the same engine lock. The producer tries the lock between 256-frame blocks and leaves queued audio available while the UI holds it. The device callback drains a preallocated single-producer queue with no engine access, allocation or file I/O. It fills any shortage with silence and reports missing engine frames after playback closes.
    README.md:32:The master format is 44,100 Hz signed 16-bit mono. SDL handles desktop output conversion. On the Zero, miniaudio streams to the default PulseAudio sink. The audio queue holds up to 2,048 rendered frames before output. The backend separately requests three 512-frame periods and logs the negotiated stream and buffer attributes.
    README.md:56:3. Check the built-in keyboard's Sym brackets, Fn arrows, modifiers, repeat, Esc help, Fn+H and Fn+J. Press **Ctrl+Q** to return to Home, then relaunch and confirm play and stop.
    README.md:57:4. For audio qualification, inspect the ZeroAcid stream format and buffer attributes from its stderr and record the missing-frame count after stopping. PulseAudio reports `tlength` as the target buffer length in bytes. Run `pactl list sink-inputs` and `pactl list sinks` while playing to inspect the stream and output. On PipeWire, `pw-top` shows output errors.
    README.md:59:A physical busy-song run with live recording and concurrent edits remains a later qualification milestone.
    build:
    cp0-cross
    linux-x86-64
    linux-x86-64-template-cache
    
    dist:
    _CPack_Packages
    direct-download
    zeroacid-default.wav
    zeroacid_0.2.1_rev1_arm64.deb
    zeroacid_0.2.1_rev2_arm64.deb
    
    screenshot:
    app-simulator-dark-darwin.png
    app-simulator-light-darwin.png
    darwin_screenshot.png
    linux_screenshot.png
    win_screenshot.png
    zeroacid-bass-editor.png
    zeroacid-playing-light.png
    zeroacid-song-editor.png
    zeroacid-stopped-dark.png
    ✓ • 0ms

## Activity

    $ cat README.md; ls -lR dist/direct-download; cat src/view/screens/editor_screen.cpp
    # ZeroAcid
    
    ZeroAcid runs miniacid's instrument editor on CardputerZero and in the template's desktop simulator. The editor fills the 320×170 display with the upstream 5×7 bitmap text, controls, sequencer grids, help overlays and mute row. It opens the built-in two-303 and 808 scene at 100 BPM.
    
    ## Keyboard
    
    | Key | Action |
    | --- | --- |
    | Space | Play or stop |
    | `[` / `]`, Page Up / Page Down, or Ctrl+Left / Right | Previous or next main page |
    | Ctrl+Up / Down | Change subpage, including pattern automation and drum settings |
    | Tab / Shift+Tab | Move focus forward or backward |
    | Esc or F1 | Open or close contextual help |
    | 1–0 | Mute 303A, 303B, kick, snare, closed hat, open hat, mid tom, high tom, rim, clap |
    | Ctrl+Q | Exit to the launcher |
    | Print Screen | Save a screenshot |
    
    On the Zero's documented keymap, Fn+F/Z/X/C emits Up/Left/Down/Right. Sym+U/I emits brackets and Fn+L/M emits Page Up/Down. Fn+H opens contextual help and Fn+J takes a screenshot. The small `^Q EXIT` label in the instrument header is the Ctrl+Q shortcut.
    
    Follow the page handlers where the upstream manual differs.
    
    - On a bass pattern, use the arrows to reach a step. A/Z edits by semitone, S/X edits by octave, Q toggles slide and W toggles accent. Q/W select pattern slots with focus on the pattern row.
    - On the drum grid, Enter toggles a hit and W toggles accent. Backspace clears a bass note or a song cell.
    - On an automation subpage, press Tab until the graph is focused. Arrow keys move the cursor, Enter adds or removes a node, Backspace removes it, and Alt+Left/Right jumps between nodes.
    - On Song, use Q–I to assign a pattern to the focused cell. Alt+Up/Down changes its combined bank and slot, or moves the playhead when the PLAYHD control is focused. Shift+arrows selects cells for copy, cut or paste. M toggles Song mode and Ctrl+L toggles the selected loop.
    - Pattern randomization uses Alt+I, Alt+O and Alt+P. The Project page keeps named scenes for the current session. WAV export is available from the command line.
    
    ## Audio and editor access
    
    The editor and sound producer share one MiniAcid instance. Keyboard edits, drawing and waveform reads run on the UI thread under the same engine lock. The producer tries the lock between 256-frame blocks and leaves queued audio available while the UI holds it. The device callback drains a preallocated single-producer queue with no engine access, allocation or file I/O. It fills any shortage with silence and reports missing engine frames after playback closes.
    
    The master format is 44,100 Hz signed 16-bit mono. SDL handles desktop output conversion. On the Zero, miniaudio streams to the default PulseAudio sink. The audio queue holds up to 2,048 rendered frames before output. The backend separately requests three 512-frame periods and logs the negotiated stream and buffer attributes.
    
    ## Build and package
    
    On Linux, install CMake 3.31 or newer, Ninja, GCC, and the SDL2, FreeType, libpng, libjpeg, zlib and fmt development packages. Build and run the simulator.
    
    ```sh
    cmake --preset linux-x86-64
    cmake --build --preset linux-x86-64-dbg
    ./build/linux-x86-64/Debug/zeroacid
    ```
    
    The existing macOS and Windows presets are listed by `cmake --list-presets`. For a CardputerZero package, put `aarch64-linux-gnu-gcc` and `aarch64-linux-gnu-g++` on `PATH`. The cross toolchain downloads the Zero BSP sysroot on first configure. Build the release and Debian package with the existing workflow.
    
    ```sh
    cmake --workflow --preset cp0-cross-package
    ```
    
    Use `--editor-240` with the simulator to compare the original 240×135 editor layout. The editor package is `dist/zeroacid_0.2.1_rev2_arm64.deb`. It installs `/usr/bin/zeroacid`, the ZeroAcid APPLaunch entry and icon, and the default theme configuration in `/etc/zeroacid.conf`. The systemd service is disabled by default.
    
    ## Physical Zero checkpoint
    
    1. Copy `dist/zeroacid_0.2.1_rev2_arm64.deb` to the Zero and run `sudo apt install ./zeroacid_0.2.1_rev2_arm64.deb`.
    2. Launch **ZeroAcid** from Home and press **Space**. Check the audible pattern while editing each bassline, a drum hit, automation and the song grid.
    3. Check the built-in keyboard's Sym brackets, Fn arrows, modifiers, repeat, Esc help, Fn+H and Fn+J. Press **Ctrl+Q** to return to Home, then relaunch and confirm play and stop.
    4. For audio qualification, inspect the ZeroAcid stream format and buffer attributes from its stderr and record the missing-frame count after stopping. PulseAudio reports `tlength` as the target buffer length in bytes. Run `pactl list sink-inputs` and `pactl list sinks` while playing to inspect the stream and output. On PipeWire, `pw-top` shows output errors.
    
    A physical busy-song run with live recording and concurrent edits remains a later qualification milestone.
    
    ## WAV export and timing checks
    
    Use the executable to render one loop of the default scene to a PCM WAV. The export uses the engine's master format and lasts 2.4 seconds.
    
    ```sh
    ./build/linux-x86-64/Debug/zeroacid --export-wav pattern.wav
    ```
    
    The comparison probe builds the pinned upstream reference and ZeroAcid's engine, then loads the same serialized ADV scene at both rates. Pass a checkout of miniacid holding the pinned revision. The checkout is only needed for the comparison.
    
    ```sh
    bash tests/compare-rates.sh /path/to/miniacid
    ```
    
    ## Attribution
    
    ZeroAcid uses CardputerZero Template and the miniacid editor, engine and default scene by Hector Urtubia. The vendored sources, revision and applicable license notices are included in the repository, with notices in the package. [miniacid source and notices](third_party/miniacid/README.md)
    dist/direct-download:
    total 2284
    -rw-r--r-- 1 rev rev 2330912 Dec  1 23:13 zeroacid_0.2.1_rev2_arm64.deb
    -rw-r--r-- 1 rev rev      96 Dec  1 23:13 zeroacid_0.2.1_rev2_arm64.deb.sha256
    // SPDX-License-Identifier: MIT
    #include "editor_screen.h"
    
    #include "theme.h"
    
    namespace screen {
    
    EditorScreen::EditorScreen(viewmodel::BaseViewModel& model, app::AssetManager& assets, bool reference_size)
        : BaseScreen(model, assets, false), reference_size_(reference_size) {
        init();
    }
    
    EditorScreen::~EditorScreen() {
        if (timer_) lv_timer_delete(timer_);
    }
    
    void EditorScreen::build_content(lv_obj_t* content) {
        const int width = reference_size_ ? 240 : view::kScreenWidth;
        const int height = reference_size_ ? 135 : view::kScreenHeight;
        gfx_ = std::make_unique<view::CanvasGfx>(content, width, height);
        editor_ = view_model().with_engine([&](MiniAcid& engine) {
            return std::make_unique<MiniAcidDisplay>(*gfx_, engine);
        });
        draw();
        timer_ = lv_timer_create([](lv_timer_t* timer) {
            static_cast<EditorScreen*>(lv_timer_get_user_data(timer))->draw();
        }, 33, this);
    }
    
    void EditorScreen::draw() {
        // Upstream pages read the engine directly, including their waveform and
        // automation pointers. Keep the entire frame on one side of a render block.
        view_model().with_engine([this](MiniAcid&) { editor_->update(); });
    }
    
    bool EditorScreen::handle_event(UIEvent event) {
        bool handled;
        const bool playing = view_model().with_engine([&](MiniAcid& engine) {
            editor_->dismissSplash();
            handled = editor_->handleEvent(event);
            return engine.isPlaying();
        });
        view_model().set_playing(playing);
        return handled;
    }
    
    } // namespace screen
    ✓ • 0ms

## Activity

    $ cat src/platform/linux_input.cpp |head -370; cat src/app/desktop_virtual_keypad.cpp | head -175
    #include "linux_input.h"
    
    #include <array>
    #include <cstdint>
    #include <cstdio>
    #include <cstring>
    
    #if !USE_DESKTOP
    #include <bitset>
    #include <cerrno>
    #include <dirent.h>
    #include <fcntl.h>
    #include <linux/input.h>
    #include <string>
    #include <sys/ioctl.h>
    #include <unistd.h>
    #endif
    
    #ifndef APP_KEY_INPUT_DEVICE
    #define APP_KEY_INPUT_DEVICE ""
    #endif
    
    namespace platform {
    namespace {
    
    std::array<lv_obj_t*, kNavKeyCount> nav_buttons{};
    KeyboardListener keyboard_listener = nullptr;
    void* keyboard_listener_data = nullptr;
    uint32_t last_key = 0;
    bool last_key_pressed = false;
    bool nav_shortcut_mode = false;
    uint32_t pressed_key = 0;
    uint32_t press_started_at = 0;
    bool long_press_sent = false;
    bool pressed_key_consumed = false;
    lv_timer_t* long_press_timer = nullptr;
    KeyReleaseListener key_release_listener = nullptr;
    void* key_release_listener_user_data = nullptr;
    GlobalKeyListener global_key_listener = nullptr;
    void* global_key_listener_user_data = nullptr;
    
    constexpr uint32_t kLongPressMs = 700;
    
    #if !USE_DESKTOP
    struct EvdevKeypad {
        int fd{-1};
        lv_indev_state_t state{LV_INDEV_STATE_RELEASED};
        uint32_t key{0};
        bool router_event_pending{false};
        uint32_t router_key{0};
        bool router_pressed{false};
        std::bitset<KEY_CNT> held;
        uint16_t repeating = 0;
        uint32_t last_repeat = 0;
        bool repeat_started = false;
        bool kernel_repeat = false;
        bool cardputer = false;
        bool caps_lock = false;
        bool sync_lost = false;
    };
    #endif
    
    size_t nav_key_to_index(uint32_t key) {
        if (nav_shortcut_mode) {
            switch (key) {
                case LV_KEY_ESC:
                    return 4;
                case 'z':
                case 'Z':
                case LV_KEY_LEFT:
                    return 1;
                case 'c':
                case 'C':
                case LV_KEY_RIGHT:
                    return 3;
                default:
                    return kNavKeyCount;
            }
        }
    
        switch (key) {
            case '4':
            case LV_KEY_ESC:
                return 0;
            case '5':
                return 1;
            case '6':
                return 2;
            case '7':
                return 3;
            case '8':
                return 4;
            default:
                return kNavKeyCount;
        }
    }
    
    void dispatch_nav_key(uint32_t key) {
        const auto index = nav_key_to_index(key);
        if (index >= nav_buttons.size()) {
            return;
        }
    
        auto* button = nav_buttons[index];
        if (!button || !lv_obj_is_valid(button) || !lv_obj_has_flag(button, LV_OBJ_FLAG_CLICKABLE)) {
            return;
        }
    
        lv_obj_send_event(button, LV_EVENT_CLICKED, nullptr);
    }
    
    bool emit_global_key(uint32_t key, bool long_pressed) {
        return global_key_listener &&
               global_key_listener(key, describe_key(key), long_pressed, global_key_listener_user_data);
    }
    
    void long_press_timer_cb(lv_timer_t*) {
        if (!pressed_key || long_press_sent || lv_tick_elaps(press_started_at) < kLongPressMs) {
            return;
        }
    
        long_press_sent = true;
        if (emit_global_key(pressed_key, true)) {
            pressed_key_consumed = true;
        }
    }
    
    void ensure_long_press_timer() {
        if (!long_press_timer) {
            long_press_timer = lv_timer_create(long_press_timer_cb, 40, nullptr);
        }
        if (long_press_timer) {
            lv_timer_resume(long_press_timer);
            lv_timer_reset(long_press_timer);
        }
    }
    
    void route_key_state(uint32_t key, bool pressed) {
        const bool new_hold = pressed && (!last_key_pressed || pressed_key != key);
        if (new_hold) {
            pressed_key = key;
            press_started_at = lv_tick_get();
            long_press_sent = false;
            pressed_key_consumed = emit_global_key(key, false);
            ensure_long_press_timer();
            if (!pressed_key_consumed) {
                dispatch_nav_key(key);
            }
        }
        else if (!pressed && last_key_pressed && pressed_key == key) {
            if (key_release_listener) {
                key_release_listener(key, describe_key(key), key_release_listener_user_data);
            }
            pressed_key = 0;
            pressed_key_consumed = false;
            if (long_press_timer) {
                lv_timer_pause(long_press_timer);
            }
        }
    
        last_key = key;
        last_key_pressed = pressed;
    }
    
    void key_event_cb(lv_event_t* event) {
        LV_UNUSED(event);
    
        auto* indev = lv_indev_active();
        if (!indev) {
            return;
        }
    
    #if !USE_DESKTOP
        auto* keypad = static_cast<EvdevKeypad*>(lv_indev_get_driver_data(indev));
        if (keypad) {
            // LVGL emits LV_EVENT_KEY on every poll, even when evdev had no new event.
            if (!keypad->router_event_pending) {
                return;
            }
    
            keypad->router_event_pending = false;
            const auto key = keypad->router_key;
            const bool pressed = keypad->router_pressed;
    
            route_key_state(key, pressed);
            return;
        }
    #endif
    
        const auto key = lv_indev_get_key(indev);
        const bool pressed = lv_indev_get_state(indev) == LV_INDEV_STATE_PRESSED;
    
        route_key_state(key, pressed);
    }
    
    #if !USE_DESKTOP
    uint32_t cardputer_symbol(uint16_t code) {
        // Vendor tca8418_keypad_m5stack_keymap.map. These codes mean something
        // different on ordinary USB keyboards.
        switch (code) {
            case 26: return '!';
            case 27: return '@';
            case 39: return '#';
            case 40: return '$';
            case 41: return '%';
            case 43: return '^';
            case 51: return '&';
            case 52: return '*';
            case 53: return '(';
            case 94: return ')';
            case 55: return '~';
            case 69: return '`';
            case 70: return '_';
            case 71: return '-';
            case 72: return '+';
            case 73: return '=';
            case 74: return '[';
            case 75: return ']';
            case 76: return '{';
            case 77: return '}';
            case 79: return ';';
            case 80: return ':';
            case 81: return '\'';
            case 82: return '"';
            case 83: return '<';
            case 85: return '>';
            case 86: return '\\';
            case 89: return '|';
            case 90: return ',';
            case 91: return '.';
            case 92: return '/';
            case 93: return '?';
            default: return 0;
        }
    }
    
    uint32_t map_evdev_key(uint16_t code, bool shift, bool caps) {
        if (code >= KEY_Q && code <= KEY_P)
            return (shift != caps ? "QWERTYUIOP" : "qwertyuiop")[code - KEY_Q];
        if (code >= KEY_A && code <= KEY_L)
            return (shift != caps ? "ASDFGHJKL" : "asdfghjkl")[code - KEY_A];
        if (code >= KEY_Z && code <= KEY_M)
            return (shift != caps ? "ZXCVBNM" : "zxcvbnm")[code - KEY_Z];
        if (code >= KEY_1 && code <= KEY_0)
            return (shift ? "!@#$%^&*()" : "1234567890")[code - KEY_1];
    
        switch (code) {
            case KEY_SPACE: return ' ';
            case KEY_ESC: return LV_KEY_ESC;
            case KEY_LEFT: return LV_KEY_LEFT;
            case KEY_RIGHT: return LV_KEY_RIGHT;
            case KEY_UP: return LV_KEY_UP;
            case KEY_DOWN: return LV_KEY_DOWN;
            case KEY_ENTER:
            case KEY_KPENTER: return LV_KEY_ENTER;
            case KEY_TAB: return LV_KEY_NEXT;
            case KEY_BACKSPACE: return LV_KEY_BACKSPACE;
            case KEY_DELETE: return LV_KEY_DEL;
            case KEY_PAGEUP: return kKeyPageUp;
            case KEY_PAGEDOWN: return kKeyPageDown;
            case KEY_SYSRQ: return kKeyPrintScreen;
            case KEY_HELP:
            case KEY_F1: return kKeyHelp;
            case KEY_MINUS: return shift ? '_' : '-';
            case KEY_EQUAL: return shift ? '+' : '=';
            case KEY_GRAVE: return shift ? '~' : '`';
            case KEY_LEFTBRACE: return shift ? '{' : '[';
            case KEY_RIGHTBRACE: return shift ? '}' : ']';
            case KEY_SEMICOLON: return shift ? ':' : ';';
            case KEY_APOSTROPHE: return shift ? '"' : '\'';
            case KEY_BACKSLASH: return shift ? '|' : '\\';
            case KEY_COMMA: return shift ? '<' : ',';
            case KEY_DOT: return shift ? '>' : '.';
            case KEY_SLASH: return shift ? '?' : '/';
            default: return 0;
        }
    }
    
    KeyboardEvent evdev_keyboard_event(const EvdevKeypad& keypad, uint16_t code, bool repeat) {
        KeyboardEvent event;
        event.shift = keypad.held[KEY_LEFTSHIFT] || keypad.held[KEY_RIGHTSHIFT];
        event.ctrl = keypad.held[KEY_LEFTCTRL] || keypad.held[KEY_RIGHTCTRL];
        event.alt = keypad.held[KEY_LEFTALT] || keypad.held[KEY_RIGHTALT];
        event.meta = keypad.held[KEY_LEFTMETA] || keypad.held[KEY_RIGHTMETA];
        event.repeat = repeat;
        if (keypad.cardputer) event.key = cardputer_symbol(code);
        if (!event.key) event.key = map_evdev_key(code, event.shift, keypad.caps_lock);
        return event;
    }
    
    bool has_nav_keys(int fd) {
        unsigned long key_bits[(KEY_MAX / (sizeof(unsigned long) * 8)) + 1] = {};
        if (ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(key_bits)), key_bits) < 0) {
            return false;
        }
    
        auto has_key = [&](int code) {
            const auto bits_per_word = static_cast<int>(sizeof(unsigned long) * 8);
            return (key_bits[code / bits_per_word] & (1UL << (code % bits_per_word))) != 0;
        };
    
        return has_key(KEY_ESC) || has_key(KEY_LEFT) || has_key(KEY_RIGHT) || has_key(KEY_Z) ||
               has_key(KEY_C) || has_key(KEY_4) || has_key(KEY_5) || has_key(KEY_6) ||
               has_key(KEY_7) || has_key(KEY_8) || has_key(KEY_SYSRQ) || has_key(KEY_HELP);
    }
    
    void evdev_read_cb(lv_indev_t* indev, lv_indev_data_t* data) {
        auto* keypad = static_cast<EvdevKeypad*>(lv_indev_get_driver_data(indev));
        data->continue_reading = false;
        if (!keypad) {
            data->state = LV_INDEV_STATE_RELEASED;
            return;
        }
    
        input_event input{};
        for (int count = 0; count < 32 && read(keypad->fd, &input, sizeof(input)) == sizeof(input); ++count) {
            if (input.type == EV_SYN && input.code == SYN_DROPPED) {
                keypad->sync_lost = true;
                keypad->held.reset();
                keypad->repeating = 0;
                continue;
            }
            if (keypad->sync_lost) {
                if (input.type == EV_SYN && input.code == SYN_REPORT) keypad->sync_lost = false;
                continue;
            }
            if (input.type != EV_KEY || input.code >= KEY_CNT) continue;
    
            keypad->held[input.code] = input.value != 0;
            if (input.code == KEY_CAPSLOCK && input.value == 1) keypad->caps_lock = !keypad->caps_lock;
            if (input.value == 0 && input.code == keypad->repeating) keypad->repeating = 0;
    
            const auto event = evdev_keyboard_event(*keypad, input.code, input.value == 2);
            if (!event.key) continue;
            if (keyboard_listener) {
                if (input.value > 0) dispatch_keyboard(event);
                if (!keypad->kernel_repeat && input.value == 1) {
                    keypad->repeating = input.code;
                    keypad->last_repeat = lv_tick_get();
                    keypad->repeat_started = false;
                }
                continue;
            }
            if (input.value == 2) continue;
            keypad->key = event.key;
            keypad->state = input.value ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
            keypad->router_event_pending = true;
            keypad->router_key = keypad->key;
            keypad->router_pressed = keypad->state == LV_INDEV_STATE_PRESSED;
            data->continue_reading = true;
            break;
        }
    
        if (keyboard_listener && keypad->repeating != 0 &&
            lv_tick_elaps(keypad->last_repeat) >= (keypad->repeat_started ? 55U : 375U)) {
            dispatch_keyboard(evdev_keyboard_event(*keypad, keypad->repeating, true));
            keypad->last_repeat = lv_tick_get();
            keypad->repeat_started = true;
        }
    
        data->key = keypad->key;
        data->state = keypad->state;
    }
    
    void evdev_delete_cb(lv_event_t* event) {
        auto* indev = static_cast<lv_indev_t*>(lv_event_get_target(event));
        auto* keypad = static_cast<EvdevKeypad*>(lv_indev_get_driver_data(indev));
        if (!keypad) {
            return;
        }
    /*
     * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
     *
     * SPDX-License-Identifier: MIT
     */
    
    #include "desktop_virtual_keypad.h"
    
    #if USE_DESKTOP
    
    #include "logger.h"
    #include "linux_input.h"
    
    #include <SDL_keycode.h>
    #include <SDL_render.h>
    
    #include <array>
    #include <cstddef>
    #include <string>
    
    namespace app {
    namespace {
    
    enum class KeyKind : uint8_t {
        Character,
        Backspace,
        Enter,
        Escape,
        Tab,
        Shift,
        Sym,
        Fn,
        Ctrl,
        Alt,
    };
    
    struct KeySpec {
        KeyKind kind;
        char base;
        char sym;
    };
    
    constexpr int32_t kColumnCount = 11;
    constexpr int32_t kRowCount    = 4;
    constexpr int32_t kKeyX        = 8;
    constexpr int32_t kKeyY        = 195;
    constexpr int32_t kKeyWidth    = 50;
    constexpr int32_t kKeyHeight   = 47;
    constexpr int32_t kColumnStep  = 57;
    constexpr int32_t kRowStep     = 49;
    
    constexpr size_t kMatrixKeyCount = kColumnCount * kRowCount;
    constexpr uint8_t kEscapeKeyIndex = kMatrixKeyCount;
    constexpr uint8_t kTabKeyIndex    = kMatrixKeyCount + 1;
    
    constexpr std::array<KeySpec, kMatrixKeyCount + 2> kKeys = {{
        {KeyKind::Character, '1', '!'},
        {KeyKind::Character, '2', '@'},
        {KeyKind::Character, '3', '#'},
        {KeyKind::Character, '4', '$'},
        {KeyKind::Character, '5', '%'},
        {KeyKind::Character, '6', '^'},
        {KeyKind::Character, '7', '&'},
        {KeyKind::Character, '8', '*'},
        {KeyKind::Character, '9', '('},
        {KeyKind::Character, '0', ')'},
        {KeyKind::Backspace, 0, 0},
    
        {KeyKind::Sym, 0, 0},
        {KeyKind::Character, 'q', '~'},
        {KeyKind::Character, 'w', '`'},
        {KeyKind::Character, 'e', '_'},
        {KeyKind::Character, 'r', '-'},
        {KeyKind::Character, 't', '+'},
        {KeyKind::Character, 'y', '='},
        {KeyKind::Character, 'u', '['},
        {KeyKind::Character, 'i', ']'},
        {KeyKind::Character, 'o', '{'},
        {KeyKind::Character, 'p', '}'},
    
        {KeyKind::Shift, 0, 0},
        {KeyKind::Character, 'a', ';'},
        {KeyKind::Character, 's', ':'},
        {KeyKind::Character, 'd', '\''},
        {KeyKind::Character, 'f', 0},
        {KeyKind::Character, 'g', '"'},
        {KeyKind::Character, 'h', '<'},
        {KeyKind::Character, 'j', '>'},
        {KeyKind::Character, 'k', '\\'},
        {KeyKind::Character, 'l', '|'},
        {KeyKind::Enter, 0, 0},
    
        {KeyKind::Fn, 0, 0},
        {KeyKind::Ctrl, 0, 0},
        {KeyKind::Alt, 0, 0},
        {KeyKind::Character, 'z', 0},
        {KeyKind::Character, 'x', 0},
        {KeyKind::Character, 'c', 0},
        {KeyKind::Character, 'v', ','},
        {KeyKind::Character, 'b', '.'},
        {KeyKind::Character, 'n', '/'},
        {KeyKind::Character, 'm', '?'},
        {KeyKind::Character, ' ', ' '},
    
        {KeyKind::Escape, 0, 0},
        {KeyKind::Tab, 0, 0},
    }};
    
    constexpr uint32_t kShiftColor = 0xa000a0;
    constexpr uint32_t kSymColor   = 0x3976a8;
    constexpr uint32_t kFnColor    = 0xff6542;
    constexpr uint32_t kCtrlColor  = 0xf2c500;
    constexpr uint32_t kAltColor   = 0x35c99a;
    
    SDL_Rect key_rect(size_t index) {
        if (index < kMatrixKeyCount) {
            const auto row = static_cast<int32_t>(index) / kColumnCount;
            const auto column = static_cast<int32_t>(index) % kColumnCount;
            return {kKeyX + column * kColumnStep,
                    kKeyY + row * kRowStep,
                    kKeyWidth,
                    kKeyHeight};
        }
        if (index == kEscapeKeyIndex) {
            return {8, 142, 67, 52};
        }
        return {575, 142, 48, 52};
    }
    
    int16_t key_at(int32_t x, int32_t y) {
        for (size_t index = 0; index < kKeys.size(); ++index) {
            const auto rect = key_rect(index);
            if (x >= rect.x && x < rect.x + rect.w && y >= rect.y && y < rect.y + rect.h) {
                return static_cast<int16_t>(index);
            }
        }
        return -1;
    }
    
    void fill_key(SDL_Renderer* renderer, size_t index, uint32_t color, uint8_t alpha) {
        const auto rect = key_rect(index);
        SDL_SetRenderDrawColor(renderer,
                               static_cast<uint8_t>(color >> 16U),
                               static_cast<uint8_t>(color >> 8U),
                               static_cast<uint8_t>(color),
                               alpha);
        SDL_RenderFillRect(renderer, &rect);
    }
    
    uint32_t fn_key_for(char key) {
        switch (key) {
            case '1':
                return SDLK_F1;
            case '2':
                return SDLK_F2;
            case '3':
                return SDLK_F3;
            case '4':
                return SDLK_F4;
            case '5':
                return SDLK_F5;
            case '6':
                return SDLK_F6;
            case '7':
                return SDLK_F7;
            case '8':
                return SDLK_F8;
            case '9':
                return SDLK_F9;
            case '0':
                return SDLK_F10;
            case 'q':
                return SDLK_AUDIOPLAY;
            case 'w':
                return SDLK_AUDIOPREV;
    ✓ • 0ms

## Activity

    $ rg -n 'key|help|record|save|error|shortcut' src/app/app.cpp src/model/scene_session.cpp third_party/miniacid/src/ui/miniacid_display.cpp |tail -160; cat .agents/skills/cardputerzero-peripherals/references/hardware-io-and-system.md |tail -45; ls -l build/linux-x86-64/{Debug,Release} 2>/dev/null
    third_party/miniacid/src/ui/miniacid_display.cpp:16:#include "../audio/audio_recorder.h"
    third_party/miniacid/src/ui/miniacid_display.cpp:20:#include "pages/help_page.h"
    third_party/miniacid/src/ui/miniacid_display.cpp:21:#include "pages/help_dialog.h"
    third_party/miniacid/src/ui/miniacid_display.cpp:49:  const auto key = std::tolower(static_cast<unsigned char>(event.key));
    third_party/miniacid/src/ui/miniacid_display.cpp:50:  return key != 0 && std::strchr("azsxdcfvgbtkl-=\b", key) != nullptr;
    third_party/miniacid/src/ui/miniacid_display.cpp:156:void MiniAcidDisplay::setAudioRecorder(IAudioRecorder* recorder) {
    third_party/miniacid/src/ui/miniacid_display.cpp:157:  audio_recorder_ = recorder;
    third_party/miniacid/src/ui/miniacid_display.cpp:166:  help_dialog_visible_ = false;
    third_party/miniacid/src/ui/miniacid_display.cpp:167:  help_dialog_.reset();
    third_party/miniacid/src/ui/miniacid_display.cpp:172:  help_dialog_visible_ = false;
    third_party/miniacid/src/ui/miniacid_display.cpp:173:  help_dialog_.reset();
    third_party/miniacid/src/ui/miniacid_display.cpp:253:    // Draw recording indicator (red square) on the left if recording
    third_party/miniacid/src/ui/miniacid_display.cpp:254:    if (audio_recorder_ && audio_recorder_->isRecording()) {
    third_party/miniacid/src/ui/miniacid_display.cpp:264:    if (help_dialog_visible_ && help_dialog_) {
    third_party/miniacid/src/ui/miniacid_display.cpp:265:      help_dialog_->setBoundaries(Rect(content_x, content_y + title_h, content_w, content_h - title_h));
    third_party/miniacid/src/ui/miniacid_display.cpp:266:      help_dialog_->draw(gfx_);
    third_party/miniacid/src/ui/miniacid_display.cpp:294:  centerText(top + 3 * line, "ESC  Contextual help", COLOR_WHITE);
    third_party/miniacid/src/ui/miniacid_display.cpp:354:    const int key = std::tolower(static_cast<unsigned char>(event.key));
    third_party/miniacid/src/ui/miniacid_display.cpp:364:    if (key == 'c' && (event.ctrl || event.meta)) {
    third_party/miniacid/src/ui/miniacid_display.cpp:368:    } else if (key == 'v' && (event.ctrl || event.meta)) {
    third_party/miniacid/src/ui/miniacid_display.cpp:372:    } else if (key == 'x' && (event.ctrl || event.meta)) {
    third_party/miniacid/src/ui/miniacid_display.cpp:376:    } else if (key == 'z' && (event.ctrl || event.meta)) {
    third_party/miniacid/src/ui/miniacid_display.cpp:380:    } else if (key == 'p' && (event.ctrl || event.meta)) {
    third_party/miniacid/src/ui/miniacid_display.cpp:384:    } else if (key == 's' && (event.ctrl || event.meta)) {
    third_party/miniacid/src/ui/miniacid_display.cpp:388:    } else if (key == 'j' && (event.ctrl || event.meta)) {
    third_party/miniacid/src/ui/miniacid_display.cpp:390:      if (audio_recorder_ && audio_recorder_->isRecording()) {
    third_party/miniacid/src/ui/miniacid_display.cpp:402:  // handle global key events
    third_party/miniacid/src/ui/miniacid_display.cpp:423:    char key = event.key;
    third_party/miniacid/src/ui/miniacid_display.cpp:424:    if (!key)
    third_party/miniacid/src/ui/miniacid_display.cpp:427:    if (key == '\n' || key == '\r')
    third_party/miniacid/src/ui/miniacid_display.cpp:433:    if (key == '[')
    third_party/miniacid/src/ui/miniacid_display.cpp:438:    if (key == ']')
    third_party/miniacid/src/ui/miniacid_display.cpp:443:    if (key == ' ')
    third_party/miniacid/src/ui/miniacid_display.cpp:455:    char lowerKey = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
    third_party/miniacid/src/ui/miniacid_display.cpp:491:    switch (key)
    third_party/miniacid/src/ui/miniacid_display.cpp:550:  if (!help_dialog_visible_ && event.event_type == MINIACID_KEY_DOWN &&
    third_party/miniacid/src/ui/miniacid_display.cpp:564:        mini_acid_.saveSceneAs(mini_acid_.currentSceneName());
    third_party/miniacid/src/ui/miniacid_display.cpp:570:        if (audio_recorder_ && !audio_recorder_->isRecording()) {
    third_party/miniacid/src/ui/miniacid_display.cpp:573:              if (audio_recorder_->start(static_cast<int>(mini_acid_.sampleRate()), 1)) {
    third_party/miniacid/src/ui/miniacid_display.cpp:580:                Serial.println("Failed to start recording");
    third_party/miniacid/src/ui/miniacid_display.cpp:591:        if (audio_recorder_ && audio_recorder_->isRecording()) {
    third_party/miniacid/src/ui/miniacid_display.cpp:594:              audio_recorder_->stop();
    third_party/miniacid/src/ui/miniacid_display.cpp:607:  // Handle mute button clicks (only mouse events, not keyboard)
    third_party/miniacid/src/ui/miniacid_display.cpp:614:  // Handle multipage indicator clicks (only mouse events, not keyboard)
    third_party/miniacid/src/ui/miniacid_display.cpp:621:  // Handle page hint clicks (only mouse events, not keyboard)
    third_party/miniacid/src/ui/miniacid_display.cpp:628:  if (help_dialog_visible_) {
    third_party/miniacid/src/ui/miniacid_display.cpp:629:    if (help_dialog_) {
    third_party/miniacid/src/ui/miniacid_display.cpp:630:      help_dialog_->handleEvent(event);
    third_party/miniacid/src/ui/miniacid_display.cpp:631:      if (!help_dialog_visible_) help_dialog_.reset();
    third_party/miniacid/src/ui/miniacid_display.cpp:640:        help_dialog_ = std::move(dialog);
    third_party/miniacid/src/ui/miniacid_display.cpp:641:        help_dialog_visible_ = true;
    third_party/miniacid/src/ui/miniacid_display.cpp:642:        help_dialog_->setExitRequestedCallback([this]() {
    third_party/miniacid/src/ui/miniacid_display.cpp:643:          help_dialog_visible_ = false;
    src/app/app.cpp:88:        platform::set_keyboard_listener(keyboard_listener, this);
    src/app/app.cpp:92:        platform::clear_keyboard_listener(keyboard_listener, this);
    src/app/app.cpp:95:    void show_audio_error() {
    src/app/app.cpp:100:    void handle_key(const platform::KeyboardEvent& key) {
    src/app/app.cpp:101:        const auto lower = key.key < 128 ? std::tolower(static_cast<unsigned char>(key.key)) : 0;
    src/app/app.cpp:102:        if ((key.ctrl || key.meta) && lower == 'q') {
    src/app/app.cpp:103:            if (!key.repeat) model_.request_quit();
    src/app/app.cpp:106:        if (key.key == platform::kKeyPrintScreen) {
    src/app/app.cpp:107:            if (!key.repeat) {
    src/app/app.cpp:109:                toast_.show(result.success ? "Saved to " + result.path : "Screenshot failed: " + result.error,
    src/app/app.cpp:118:        event.shift = key.shift;
    src/app/app.cpp:119:        event.ctrl = key.ctrl;
    src/app/app.cpp:120:        event.alt = key.alt;
    src/app/app.cpp:121:        event.meta = key.meta;
    src/app/app.cpp:122:        event.repeat = key.repeat;
    src/app/app.cpp:123:        switch (key.key) {
    src/app/app.cpp:130:            case platform::kKeyPageUp: event.key = '['; break;
    src/app/app.cpp:131:            case platform::kKeyPageDown: event.key = ']'; break;
    src/app/app.cpp:132:            case LV_KEY_ENTER: event.key = '\n'; break;
    src/app/app.cpp:134:            case LV_KEY_NEXT: event.key = '\t'; break;
    src/app/app.cpp:136:            case LV_KEY_BACKSPACE: event.key = '\b'; break;
    src/app/app.cpp:138:                if (key.key >= 32 && key.key < 127) event.key = static_cast<char>(key.key);
    src/app/app.cpp:142:        if (!event.key && event.scancode == MINIACID_NO_SCANCODE) return;
    src/app/app.cpp:146:    static void keyboard_listener(const platform::KeyboardEvent& key, void* user_data) {
    src/app/app.cpp:147:        static_cast<ShortcutController*>(user_data)->handle_key(key);
    src/app/app.cpp:168:    platform::init_key_input(display);
    src/app/app.cpp:181:    platform::init_key_input(display);
    src/app/app.cpp:204:        std::error_code filesystem_error;
    src/app/app.cpp:205:        if (std::filesystem::is_regular_file(user_config_path, filesystem_error)) {
    src/app/app.cpp:211:    std::string config_error;
    src/app/app.cpp:212:    if (load_application_config(loaded_config_path, config, config_error)) {
    src/app/app.cpp:218:        LOG_WARN("failed to load config {}: {}; using defaults", loaded_config_path, config_error);
    src/app/app.cpp:243:    ShortcutController shortcuts(view_model, assets, editor);
    src/app/app.cpp:260:            shortcuts.show_audio_error();
    IrDeviceInfo read_sender_info();
    IrSendResult send_nec_packet(uint16_t address, uint16_t command);
    
    class IrReceiverSession {
     public:
      bool start(uint16_t expected_address, bool filter_address = true);
      void stop();
      IrReceiveSnapshot poll();
    };
    ~~~
    
    Discover sender/receiver capabilities before use. Keep receive polling bounded, preserve queued
    packets, and stop the file-descriptor session during teardown. Never assume NEC address/command
    values are safe for an attached appliance.
    
    ## Power, Backlight, And Device Information
    
    Battery reads should return a structured PowerSupplyInfo from power-supply sysfs, preserving
    unknown values rather than replacing them with zero. safe_shutdown(error) and safe_reboot(error)
    are privileged, externally visible actions and require explicit user approval.
    
    Backlight access can use:
    
    ~~~cpp
    bool read_brightness_percent(int32_t& percent);
    bool write_brightness_percent(int32_t percent);
    ~~~
    
    Clamp values, remember the prior hardware brightness when entering a temporary test, and restore it
    on exit.
    
    Device information can expose product model, SKU, serial number, firmware version, and labeled
    fields through value-returning functions. Treat serial numbers as potentially sensitive and avoid
    logging or transmitting them without a product requirement.
    
    ## Keyboard And Input Routing
    
    Initialize LVGL input with the active display, attach the repository key router, and register
    listeners with an owner pointer. Every listener registration must have a matching clear operation
    during teardown. Global listeners should be able to decline an event so normal focused-widget
    routing continues.
    
    Input normally uses evdev on the target. Exclusive device grabs, modal capture, long-press state,
    and navigation aliases must be explicit because they can prevent other applications or widgets from
    receiving keys.
    build/linux-x86-64/Debug:
    total 29124
    -rw-r--r-- 1 rev rev   155322 Dec  1 20:14 liblogger.a
    -rw-r--r-- 1 rev rev  1510224 Dec  1 20:23 libminiacid_engine.a
    -rw-r--r-- 1 rev rev  2113998 Dec  1 21:22 libzeroacid_core.a
    -rw-r--r-- 1 rev rev   653404 Dec  1 21:23 libzeroacid_model.a
    -rw-r--r-- 1 rev rev  1020508 Dec  1 21:16 libzeroacid_platform.a
    -rw-r--r-- 1 rev rev    84738 Dec  1 20:21 libzeroacid_reactive.a
    -rw-r--r-- 1 rev rev 11652438 Dec  1 21:23 libzeroacid_view.a
    -rw-r--r-- 1 rev rev   155134 Dec  1 21:16 libzeroacid_viewmodel.a
    -rwxr-xr-x 1 rev rev 12463072 Dec  1 21:23 zeroacid
    
    build/linux-x86-64/Release:
    total 0
    ✓ • 0ms

## Activity

    $ file screenshot/zeroacid*.png; cat app-builder.json; git diff --check; find dist/direct-download -type f |head; rg --files --hidden .cache |rg -i '(keyboard|keymap)'|head -40
    screenshot/zeroacid-bass-editor.png:   PNG image data, 320 x 170, 4-bit colormap, non-interlaced
    screenshot/zeroacid-playing-light.png: PNG image data, 320 x 170, 8-bit colormap, non-interlaced
    screenshot/zeroacid-song-editor.png:   PNG image data, 320 x 170, 4-bit colormap, non-interlaced
    screenshot/zeroacid-stopped-dark.png:  PNG image data, 320 x 170, 8-bit colormap, non-interlaced
    {
      "app_name": "ZeroAcid",
      "package_name": "zeroacid",
      "version": "0.2.1",
      "description": "Miniacid pattern and song editor for CardputerZero",
      "store": {
        "summary": "Edit miniacid bass, drum, and song patterns on CardputerZero.",
        "description": "A keyboard-controlled acid instrument with two 303 lines, drums, automation, and a song arranger.",
        "categories": [
          "Media"
        ],
        "screenshots": [
          "screenshot/zeroacid-bass-editor.png",
          "screenshot/zeroacid-song-editor.png"
        ],
        "icon": "assets/images/zeroacid.png",
        "license": "MIT",
        "source_repo": "",
        "author": {
          "display_name": "Aaron Reichow"
        },
        "share_code": "",
        "permissions": {
          "camera": false,
          "microphone": false,
          "imu": false,
          "network": false,
          "additional_hardware": false,
          "background_service": false,
          "external_display": false
        }
      },
      "bin_name": "zeroacid"
    }
    dist/direct-download/zeroacid_0.2.1_rev2_arm64.deb
    dist/direct-download/zeroacid_0.2.1_rev2_arm64.deb.sha256
    .cache/sdk_bsp-src/usr/lib/console-setup/keyboard-setup.sh
    .cache/linux-x86_64-deps/lvgl-src/tests/src/test_cases/widgets/test_keyboard.c
    .cache/linux-x86_64-deps/lvgl-src/examples/widgets/keyboard/lv_example_keyboard_3.c
    .cache/linux-x86_64-deps/lvgl-src/examples/widgets/keyboard/lv_example_keyboard_2.c
    .cache/linux-x86_64-deps/lvgl-src/examples/widgets/keyboard/lv_example_keyboard_1.c
    .cache/linux-x86_64-deps/lvgl-src/examples/widgets/keyboard/index.rst
    .cache/linux-x86_64-deps/lvgl-src/tests/ref_imgs_vg_lite/widgets/keyboard_4.png
    .cache/linux-x86_64-deps/lvgl-src/tests/ref_imgs_vg_lite/widgets/keyboard_3.png
    .cache/linux-x86_64-deps/lvgl-src/tests/ref_imgs_vg_lite/widgets/keyboard_2.png
    .cache/linux-x86_64-deps/lvgl-src/tests/ref_imgs_vg_lite/widgets/keyboard_1.png
    .cache/linux-x86_64-deps/lvgl-src/docs/src/widgets/keyboard.rst
    .cache/linux-x86_64-deps/lvgl-src/tests/ref_imgs/widgets/keyboard_4.png
    .cache/linux-x86_64-deps/lvgl-src/tests/ref_imgs/widgets/keyboard_3.png
    .cache/linux-x86_64-deps/lvgl-src/tests/ref_imgs/widgets/keyboard_2.png
    .cache/linux-x86_64-deps/lvgl-src/tests/ref_imgs/widgets/keyboard_1.png
    .cache/linux-x86_64-deps/lvgl-src/src/widgets/property/lv_keyboard_properties.c
    .cache/linux-x86_64-deps/lvgl-src/src/widgets/keyboard/lv_keyboard_private.h
    .cache/linux-x86_64-deps/lvgl-src/src/widgets/keyboard/lv_keyboard.h
    .cache/linux-x86_64-deps/lvgl-src/src/widgets/keyboard/lv_keyboard.c
    .cache/sdk_bsp-src/usr/include/linux/keyboard.h
    .cache/linux-x86_64-deps/lvgl-src/src/drivers/wayland/lv_wl_keyboard.h
    .cache/linux-x86_64-deps/lvgl-src/src/drivers/wayland/lv_wl_keyboard.c
    .cache/linux-x86_64-deps/lvgl-src/src/drivers/uefi/lv_uefi_indev_keyboard.c
    .cache/linux-x86_64-deps/lvgl-src/src/drivers/sdl/lv_sdl_keyboard.h
    .cache/linux-x86_64-deps/lvgl-src/src/drivers/sdl/lv_sdl_keyboard.c
    .cache/arm-gnu-toolchain-14.3.rel1-x86_64-aarch64-none-linux-gnu/aarch64-none-linux-gnu/libc/usr/include/linux/keyboard.h
    .cache/arm-gnu-toolchain-14.3.rel1-x86_64-aarch64-none-linux-gnu/share/doc/gdb/Keyboard-Macros.html
    ✓ • 0ms

## Activity

    Viewed image /home/rev/dev/zeroacid/screenshot/zeroacid-bass-editor.png

## Activity

    Viewed image /home/rev/dev/zeroacid/screenshot/zeroacid-song-editor.png

## Activity

    $ cat src/model/scene_session.{h,cpp}; sed -n '325,411p;540,660p' third_party/miniacid/src/ui/miniacid_display.cpp; rg -n -i 'shift|ctrl|alt|acc|octave' third_party/miniacid/src/ui/pages/{pattern_edit_page,tb303_params_page}.cpp |tail -76
    // SPDX-License-Identifier: MIT
    #pragma once
    
    #include "scene_storage.h"
    
    #include <map>
    
    namespace model {
    
    // Named ADV scenes for the current editor session. No filesystem access.
    class SceneSession final : public SceneStorage {
    public:
        void initializeStorage() override {}
        bool readScene(std::string& out) override;
        bool writeScene(const std::string& data) override;
        bool readScene(SceneManager& manager) override;
        bool writeScene(const SceneManager& manager) override;
        std::vector<std::string> getAvailableSceneNames() const override;
        std::string getCurrentSceneName() const override { return current_; }
        bool setCurrentSceneName(const std::string& name) override;
    
    private:
        std::string current_ = "default";
        std::map<std::string, std::string> scenes_;
    };
    
    } // namespace model
    // SPDX-License-Identifier: MIT
    #include "scene_session.h"
    
    #include "scenes.h"
    
    namespace model {
    
    bool SceneSession::readScene(std::string& out) {
        const auto scene = scenes_.find(current_);
        if (scene == scenes_.end()) return false;
        out = scene->second;
        return true;
    }
    
    bool SceneSession::writeScene(const std::string& data) {
        scenes_.insert_or_assign(current_, data);
        return true;
    }
    
    bool SceneSession::readScene(SceneManager& manager) {
        const auto scene = scenes_.find(current_);
        return scene != scenes_.end() && manager.loadScene(scene->second);
    }
    
    bool SceneSession::writeScene(const SceneManager& manager) {
        return writeScene(manager.dumpCurrentScene());
    }
    
    std::vector<std::string> SceneSession::getAvailableSceneNames() const {
        std::vector<std::string> names;
        for (const auto& scene : scenes_) names.push_back(scene.first);
        return names;
    }
    
    bool SceneSession::setCurrentSceneName(const std::string& name) {
        current_ = name.empty() ? "default" : name;
        return true;
    }
    
    } // namespace model
        auto button = std::make_shared<MuteButton>(config.label, config.is_muted, config.toggle);
        button->setBoundaries(Rect(x + rect_w * config.index, y, rect_w, h));
        mute_buttons_container_.addChild(button);
      }
    
      mute_buttons_initialized_ = true;
    }
    
    void MiniAcidDisplay::drawMutesSection(int x, int y, int w, int h) {
      if (!mute_buttons_initialized_) {
        initMuteButtons(x, y, w, h);
      }
    
      gfx_.setTextColor(COLOR_WHITE);
      mute_buttons_container_.draw(gfx_);
    }
    
    bool MiniAcidDisplay::dispatchMultiPageEvent(ApplicationEventType type) {
      if (page_index_ >= 0 && page_index_ < static_cast<int>(pages_.size()) && pages_[page_index_]) {
        UIEvent event;
        event.event_type = MINIACID_APPLICATION_EVENT;
        event.app_event_type = type;
        return pages_[page_index_]->handleEvent(event);
      }
      return false;
    }
    
    bool MiniAcidDisplay::translateToApplicationEvent(UIEvent& event) {
      if (event.event_type == MINIACID_KEY_DOWN) {
        const int key = std::tolower(static_cast<unsigned char>(event.key));
        if ((event.ctrl || event.meta) && event.scancode == MINIACID_DOWN) {
          event.event_type = MINIACID_APPLICATION_EVENT;
          event.app_event_type = MINIACID_APP_EVENT_MULTIPAGE_DOWN;
          return true;
        } else if ((event.ctrl || event.meta) && event.scancode == MINIACID_UP) {
          event.event_type = MINIACID_APPLICATION_EVENT;
          event.app_event_type = MINIACID_APP_EVENT_MULTIPAGE_UP;
          return true;
        }
        if (key == 'c' && (event.ctrl || event.meta)) {
          event.event_type = MINIACID_APPLICATION_EVENT;
          event.app_event_type = MINIACID_APP_EVENT_COPY;
          return true;
        } else if (key == 'v' && (event.ctrl || event.meta)) {
          event.event_type = MINIACID_APPLICATION_EVENT;
          event.app_event_type = MINIACID_APP_EVENT_PASTE;
          return true;
        } else if (key == 'x' && (event.ctrl || event.meta)) {
          event.event_type = MINIACID_APPLICATION_EVENT;
          event.app_event_type = MINIACID_APP_EVENT_CUT;
          return true;
        } else if (key == 'z' && (event.ctrl || event.meta)) {
          event.event_type = MINIACID_APPLICATION_EVENT;
          event.app_event_type = MINIACID_APP_EVENT_UNDO;
          return true;
        } else if (key == 'p' && (event.ctrl || event.meta)) {
          event.event_type = MINIACID_APPLICATION_EVENT;
          event.app_event_type = MINIACID_APP_EVENT_TOGGLE_SONG_MODE;
          return true;
        } else if (key == 's' && (event.ctrl || event.meta)) {
          event.event_type = MINIACID_APPLICATION_EVENT;
          event.app_event_type = MINIACID_APP_EVENT_SAVE_SCENE;
          return true;
        } else if (key == 'j' && (event.ctrl || event.meta)) {
          event.event_type = MINIACID_APPLICATION_EVENT;
          if (audio_recorder_ && audio_recorder_->isRecording()) {
            event.app_event_type = MINIACID_APP_EVENT_STOP_RECORDING;
          } else {
            event.app_event_type = MINIACID_APP_EVENT_START_RECORDING;
          }
          return true;
        }
      }
      return false;
    }
    
    bool MiniAcidDisplay::_handleGlobalKeyEvent(UIEvent& event) {
      // handle global key events
      auto withAudioGuard = [this](const std::function<void()>& fn) {
        if (audio_guard_) {
          audio_guard_(fn);
        } else {
          fn();
        }
      };
      if (event.event_type == MINIACID_KEY_DOWN)
      {
          return true;
        default:
          break;
        }
      }
    
      return false;
    }
    
    bool MiniAcidDisplay::handleEvent(UIEvent event) {
      if (!help_dialog_visible_ && event.event_type == MINIACID_KEY_DOWN &&
          event.scancode != MINIACID_ESCAPE && pages_[page_index_]->hasModalInput()) {
        return pages_[page_index_]->handleEvent(event);
      }
      if (event.repeat && !canRepeat(event)) return true;
      translateToApplicationEvent(event);
    
      // handle any global application events first
      if (event.event_type == MINIACID_APPLICATION_EVENT) {
        switch (event.app_event_type) {
          case MINIACID_APP_EVENT_TOGGLE_SONG_MODE:
            mini_acid_.toggleSongMode();
            return true;
          case MINIACID_APP_EVENT_SAVE_SCENE:
            mini_acid_.saveSceneAs(mini_acid_.currentSceneName());
            return true;
          case MINIACID_APP_EVENT_START_RECORDING:
    #if defined(ARDUINO)
            Serial.println("Handling START_RECORDING event");
    #endif
            if (audio_recorder_ && !audio_recorder_->isRecording()) {
              if (audio_guard_) {
                audio_guard_([this]() {
                  if (audio_recorder_->start(static_cast<int>(mini_acid_.sampleRate()), 1)) {
    #if defined(ARDUINO)
                    Serial.println("Recording started successfully");
    #endif
                    // Recording started successfully
                  } else {
    #if defined(ARDUINO)
                    Serial.println("Failed to start recording");
    #endif
                  }
                });
              }
            }
            return true;
          case MINIACID_APP_EVENT_STOP_RECORDING:
    #if defined(ARDUINO)
            Serial.println("Handling STOP_RECORDING event");
    #endif
            if (audio_recorder_ && audio_recorder_->isRecording()) {
              if (audio_guard_) {
                audio_guard_([this]() {
                  audio_recorder_->stop();
    #if defined(ARDUINO)
                  Serial.println("Recording stopped");
    #endif
                });
              }
            }
            return true;
          default:
            break;
        }
      }
    
      // Handle mute button clicks (only mouse events, not keyboard)
      if (mute_buttons_initialized_ && event.event_type != MINIACID_KEY_DOWN) {
        if (mute_buttons_container_.handleEvent(event)) {
          return true;
        }
      }
    
      // Handle multipage indicator clicks (only mouse events, not keyboard)
      if (multipage_indicator_ && event.event_type != MINIACID_KEY_DOWN) {
        if (multipage_indicator_->handleEvent(event)) {
          return true;
        }
      }
    
      // Handle page hint clicks (only mouse events, not keyboard)
      if (page_hint_navigator_ && event.event_type != MINIACID_KEY_DOWN) {
        if (page_hint_navigator_->handleEvent(event)) {
          return true;
        }
      }
    
      if (help_dialog_visible_) {
        if (help_dialog_) {
          help_dialog_->handleEvent(event);
          if (!help_dialog_visible_) help_dialog_.reset();
        }
        return true;
      }
    
      if (event.event_type == MINIACID_KEY_DOWN && event.scancode == MINIACID_ESCAPE) {
        if (page_index_ >= 0 && page_index_ < static_cast<int>(pages_.size()) && pages_[page_index_]) {
          auto dialog = pages_[page_index_]->getHelpDialog();
          if (dialog) {
            help_dialog_ = std::move(dialog);
            help_dialog_visible_ = true;
            help_dialog_->setExitRequestedCallback([this]() {
              help_dialog_visible_ = false;
            });
            return true;
          }
        }
      }
    
      if (_handleGlobalKeyEvent(event)) {
        return true;
      }
    
      // dispatch event to current page
      if (page_index_ >= 0 && page_index_ < static_cast<int>(pages_.size()) && pages_[page_index_])
      {
        bool handled = pages_[page_index_]->handleEvent(event);
          return true;
      }
    
    third_party/miniacid/src/ui/pages/tb303_params_page.cpp:106:  KnobAutomationAccess automation_access;
    third_party/miniacid/src/ui/pages/tb303_params_page.cpp:107:  automation_access.lane = [this](int param_id) -> const AutomationLane* {
    third_party/miniacid/src/ui/pages/tb303_params_page.cpp:119:      automation_access, static_cast<int>(TB303ParamId::Cutoff));
    third_party/miniacid/src/ui/pages/tb303_params_page.cpp:128:      automation_access, static_cast<int>(TB303ParamId::Resonance));
    third_party/miniacid/src/ui/pages/tb303_params_page.cpp:137:      automation_access, static_cast<int>(TB303ParamId::EnvAmount));
    third_party/miniacid/src/ui/pages/tb303_params_page.cpp:146:      automation_access, static_cast<int>(TB303ParamId::EnvDecay));
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:364:  bool current_accent[SEQ_STEPS];
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:367:  bool target_accent[SEQ_STEPS];
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:370:  const bool* accent = mini_acid_.pattern303AccentSteps(voice_index_);
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:374:    current_accent[i] = accent[i];
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:378:    target_accent[target] = accent[i];
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:404:      if (current_accent[i] != target_accent[i]) {
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:405:        mini_acid_.toggle303AccentStep(voice_index_, i);
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:419:        const bool* accent = mini_acid_.pattern303AccentSteps(voice_index_);
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:423:          g_pattern_clipboard.pattern.steps[i].accent = accent[i];
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:433:        bool current_accent[SEQ_STEPS];
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:436:        const bool* accent = mini_acid_.pattern303AccentSteps(voice_index_);
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:440:          current_accent[i] = accent[i];
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:467:            if (current_accent[i] != src.steps[i].accent) {
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:468:              mini_acid_.toggle303AccentStep(voice_index_, i);
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:533:  if (ui_event.alt) {
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:596:      withAudioGuard([&]() { mini_acid_.toggle303AccentStep(voice_index_, step); });
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:621:        withAudioGuard([&]() { mini_acid_.adjust303StepOctave(voice_index_, step, 1); });
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:630:        withAudioGuard([&]() { mini_acid_.adjust303StepOctave(voice_index_, step, -1); });
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:662:  const bool* accent = mini_acid_.pattern303AccentSteps(voice_index_);
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:731:                 accent[i] ? COLOR_ACCENT : COLOR_GRAY_DARKER);
    ✓ • 0ms

## Activity

    $ dpkg-deb -f dist/direct-download/zeroacid_0.2.1_rev2_arm64.deb Package Version Architecture; cd dist/direct-download && sha256sum -c *.sha256; rg -n 'fn_key_for|SDLK_(UP|PAGEUP)|repeat|KEY_PAGEUP|case KEY_F1' src/{platform/linux_input,app/desktop_virtual_keypad,app/desktop_simulator_frame}.cpp
    /bin/bash: line 1: dpkg-deb: command not found
    zeroacid_0.2.1_rev2_arm64.deb: OK
    rg: src/platform/linux_input.cpp: No such file or directory (os error 2)
    rg: src/app/desktop_virtual_keypad.cpp: No such file or directory (os error 2)
    rg: src/app/desktop_simulator_frame.cpp: No such file or directory (os error 2)
    ✗ (2) • 0ms

## Activity

    $ cat third_party/miniacid/src/ui/pages/project_page.cpp |tail -155; sed -n '165,245p' src/app/desktop_virtual_keypad.cpp; sed -n '35,55p;202,258p' third_party/miniacid/src/ui/miniacid_display.cpp; rg -n 'A/Z|S/X|CTRL|RECORD|SAVE|Ctrl' third_party/miniacid/src/ui/{help_dialog_frames.h,pages/*cpp} |head -80
        if (main_focus_ == MainFocus::Load) {
          openLoadDialog();
          return true;
        } else if (main_focus_ == MainFocus::SaveAs) {
          openSaveDialog();
          return true;
        } else if (main_focus_ == MainFocus::New) {
          return createNewScene();
        }
      }
      return false;
    }
    
    const std::string & ProjectPage::getTitle() const {
      static std::string title = "PROJECT (SESSION)";
      return title;
    }
    
    void ProjectPage::draw(IGfx& gfx) {
      const Rect& bounds = getBoundaries();
      int x = bounds.x;
      int y = bounds.y;
      int w = bounds.w;
      int h = bounds.h;
    
      int body_y = y + 3;
      int body_h = h - 3;
      if (body_h <= 0) return;
    
      int line_h = gfx.fontHeight();
      std::string currentName = mini_acid_.currentSceneName();
      gfx.setTextColor(COLOR_LABEL);
      gfx.drawText(x, body_y, "Current Scene");
      gfx.setTextColor(COLOR_WHITE);
      gfx.drawText(x, body_y + line_h + 2, currentName.c_str());
    
      int btn_w = 70;
      if (btn_w > 90) btn_w = 90;
      if (btn_w < 60) btn_w = 60;
      int btn_h = line_h + 8;
      int btn_y = body_y + line_h * 2 + 8;
      int spacing = 6;
      int total_w = btn_w * 3 + spacing * 2;
      int start_x = x + (w - total_w) / 2;
      const char* labels[3] = {"Load", "Save As", "New"};
      for (int i = 0; i < 3; ++i) {
        int btn_x = start_x + i * (btn_w + spacing);
        bool focused = (dialog_type_ == DialogType::None && static_cast<int>(main_focus_) == i);
        gfx.fillRect(btn_x, btn_y, btn_w, btn_h, COLOR_PANEL);
        gfx.drawRect(btn_x, btn_y, btn_w, btn_h, focused ? COLOR_ACCENT : COLOR_LABEL);
        int btn_tw = textWidth(gfx, labels[i]);
        gfx.drawText(btn_x + (btn_w - btn_tw) / 2, btn_y + (btn_h - line_h) / 2, labels[i]);
      }
    
      gfx.setTextColor(COLOR_LABEL);
      gfx.drawText(x, btn_y + btn_h + 6, "Enter to act, arrows to move focus");
      gfx.setTextColor(COLOR_WHITE);
    
      if (dialog_type_ == DialogType::None) return;
    
      refreshScenes();
    
      int dialog_w = w - 16;
      if (dialog_w < 80) dialog_w = w - 4;
      if (dialog_w < 60) dialog_w = 60;
      int dialog_h = h - 16;
      if (dialog_h < 70) dialog_h = h - 4;
      if (dialog_h < 50) dialog_h = 50;
      int dialog_x = x + (w - dialog_w) / 2;
      int dialog_y = y + (h - dialog_h) / 2;
    
      gfx.fillRect(dialog_x, dialog_y, dialog_w, dialog_h, COLOR_DARKER);
      gfx.drawRect(dialog_x, dialog_y, dialog_w, dialog_h, COLOR_ACCENT);
    
      if (dialog_type_ == DialogType::Load) {
        int header_h = line_h + 4;
        gfx.setTextColor(COLOR_WHITE);
        gfx.drawText(dialog_x + 4, dialog_y + 2, "Load Scene");
    
        int row_h = line_h + 3;
        int cancel_h = line_h + 8;
        int list_y = dialog_y + header_h + 2;
        int list_h = dialog_h - header_h - cancel_h - 10;
        if (list_h < row_h) list_h = row_h;
        int visible_rows = list_h / row_h;
        if (visible_rows < 1) visible_rows = 1;
    
        ensureSelectionVisible(visible_rows);
    
        if (scenes_.empty()) {
          gfx.setTextColor(COLOR_LABEL);
          gfx.drawText(dialog_x + 4, list_y, "No scenes found");
          gfx.setTextColor(COLOR_WHITE);
        } else {
          int rowsToDraw = visible_rows;
          if (rowsToDraw > static_cast<int>(scenes_.size()) - scroll_offset_) {
            rowsToDraw = static_cast<int>(scenes_.size()) - scroll_offset_;
          }
          for (int i = 0; i < rowsToDraw; ++i) {
            int sceneIdx = scroll_offset_ + i;
            int row_y = list_y + i * row_h;
            bool selected = sceneIdx == selection_index_;
            if (selected) {
              gfx.fillRect(dialog_x + 2, row_y, dialog_w - 4, row_h, COLOR_PANEL);
              gfx.drawRect(dialog_x + 2, row_y, dialog_w - 4, row_h, COLOR_ACCENT);
            }
            gfx.drawText(dialog_x + 6, row_y + 1, scenes_[sceneIdx].c_str());
          }
        }
    
        int cancel_w = 60;
        if (cancel_w > dialog_w - 8) cancel_w = dialog_w - 8;
        int cancel_x = dialog_x + dialog_w - cancel_w - 4;
        int cancel_y = dialog_y + dialog_h - cancel_h - 4;
        bool cancelFocused = dialog_focus_ == DialogFocus::Cancel;
        gfx.fillRect(cancel_x, cancel_y, cancel_w, cancel_h, COLOR_PANEL);
        gfx.drawRect(cancel_x, cancel_y, cancel_w, cancel_h, cancelFocused ? COLOR_ACCENT : COLOR_LABEL);
        const char* cancelLabel = "Cancel";
        int cancel_tw = textWidth(gfx, cancelLabel);
        gfx.drawText(cancel_x + (cancel_w - cancel_tw) / 2, cancel_y + (cancel_h - line_h) / 2, cancelLabel);
        return;
      }
    
      if (dialog_type_ == DialogType::SaveAs) {
        int header_h = line_h + 4;
        gfx.setTextColor(COLOR_WHITE);
        gfx.drawText(dialog_x + 4, dialog_y + 2, "Save Scene As");
    
        int input_h = line_h + 8;
        int input_y = dialog_y + header_h + 4;
        gfx.fillRect(dialog_x + 4, input_y, dialog_w - 8, input_h, COLOR_PANEL);
        bool inputFocused = save_dialog_focus_ == SaveDialogFocus::Input;
        gfx.drawRect(dialog_x + 4, input_y, dialog_w - 8, input_h, inputFocused ? COLOR_ACCENT : COLOR_LABEL);
        gfx.drawText(dialog_x + 8, input_y + (input_h - line_h) / 2, save_name_.c_str());
    
        const char* btnLabels[] = {"Randomize", "Save", "Cancel"};
        SaveDialogFocus btnFocusOrder[] = {SaveDialogFocus::Randomize, SaveDialogFocus::Save, SaveDialogFocus::Cancel};
        int btnCount = 3;
        int btnAreaY = input_y + input_h + 8;
        int btnAreaH = line_h + 8;
        int btnSpacing = 6;
        int btnAreaW = dialog_w - 12;
        int btnStartX = dialog_x + 6;
        int btnWidth = (btnAreaW - btnSpacing * (btnCount - 1)) / btnCount;
        if (btnWidth < 50) btnWidth = 50;
        for (int i = 0; i < btnCount; ++i) {
          int bx = btnStartX + i * (btnWidth + btnSpacing);
          bool focused = save_dialog_focus_ == btnFocusOrder[i];
          gfx.fillRect(bx, btnAreaY, btnWidth, btnAreaH, COLOR_PANEL);
          gfx.drawRect(bx, btnAreaY, btnWidth, btnAreaH, focused ? COLOR_ACCENT : COLOR_LABEL);
          int tw = textWidth(gfx, btnLabels[i]);
          gfx.drawText(bx + (btnWidth - tw) / 2, btnAreaY + (btnAreaH - line_h) / 2, btnLabels[i]);
        }
      }
    }
                return SDLK_F7;
            case '8':
                return SDLK_F8;
            case '9':
                return SDLK_F9;
            case '0':
                return SDLK_F10;
            case 'q':
                return SDLK_AUDIOPLAY;
            case 'w':
                return SDLK_AUDIOPREV;
            case 'e':
                return SDLK_AUDIONEXT;
            case 'u':
                return SDLK_BRIGHTNESSDOWN;
            case 'i':
                return SDLK_BRIGHTNESSUP;
            case 'o':
                return SDLK_F11;
            case 'p':
                return SDLK_F12;
            case 'a':
                return SDLK_MUTE;
            case 's':
                return SDLK_VOLUMEDOWN;
            case 'd':
                return SDLK_VOLUMEUP;
            case 'f':
                return LV_KEY_UP;
            case 'h':
                return platform::kKeyHelp;
            case 'j':
                return platform::kKeyPrintScreen;
            case 'k':
                return LV_KEY_HOME;
            case 'l':
                return platform::kKeyPageUp;
            case 'z':
                return LV_KEY_LEFT;
            case 'x':
                return LV_KEY_DOWN;
            case 'c':
                return LV_KEY_RIGHT;
            case 'b':
                return SDLK_INSERT;
            case 'n':
                return LV_KEY_END;
            case 'm':
                return platform::kKeyPageDown;
            default:
                return 0;
        }
    }
    
    std::string key_kind_name(const KeySpec& key) {
        switch (key.kind) {
            case KeyKind::Character:
                return key.base == ' ' ? "space" : std::string(1, key.base);
            case KeyKind::Backspace:
                return "backspace";
            case KeyKind::Enter:
                return "enter";
            case KeyKind::Escape:
                return "esc";
            case KeyKind::Tab:
                return "tab";
            case KeyKind::Shift:
                return "shift";
            case KeyKind::Sym:
                return "sym";
            case KeyKind::Fn:
                return "fn";
            case KeyKind::Ctrl:
                return "ctrl";
            case KeyKind::Alt:
                return "alt";
        }
        return "unknown";
    }
    
    std::string output_key_name(uint32_t key) {
    #else
      using clock = std::chrono::steady_clock;
      static const auto start = clock::now();
      auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(clock::now() - start);
      return static_cast<unsigned long>(elapsed.count());
    #endif
    }
    bool canRepeat(const UIEvent& event) {
      if (event.ctrl || event.meta) return false;
      if (event.scancode != MINIACID_NO_SCANCODE)
        return event.scancode != MINIACID_ESCAPE;
    
      // Continuous adjustments and cell clearing may repeat. Transport, mutes,
      // pattern slots and other toggles remain one action per press.
      const auto key = std::tolower(static_cast<unsigned char>(event.key));
      return key != 0 && std::strchr("azsxdcfvgbtkl-=\b", key) != nullptr;
    }
    } // namespace
    
    class PageHintNavigator : public Container {
     public:
      constexpr int kMuteRowHeight = 21;
      int content_h = gfx_.height() - margin - kMuteRowHeight;
      if (content_h < 0) content_h = 0;
    
      if (pages_[page_index_]) {
        int kTitleHeight = 11;
        auto title_h = kTitleHeight;
        auto headerRect = Rect(content_x, content_y, content_w, kTitleHeight);
    
        if (gfx_.width() >= 320) {
          const auto exitHint = headerRect.removeFromRight(44);
          gfx_.setTextColor(COLOR_LABEL);
          gfx_.drawText(exitHint.x + 2, exitHint.y + 1, "^Q EXIT");
          gfx_.setTextColor(COLOR_WHITE);
        }
    
        // draw transport bpm bar header
    
        int pagesHintWidth = textWidth(gfx_, "[< 0/0 >]");
        if (page_hint_navigator_) {
          auto pagesHintRect = headerRect.removeFromRight(pagesHintWidth);
          page_hint_navigator_->updateLayout(gfx_, pagesHintRect.x, pagesHintRect.y, pagesHintRect.w );
          page_hint_navigator_->draw(gfx_);
          headerRect.removeFromRight(2);
        }
    
        if (transport_bpm_header_) {
          auto transportBpmHeaderRect = headerRect.removeFromRight(50);
          transport_bpm_header_->setBoundaries(transportBpmHeaderRect);
          transport_bpm_header_->draw(gfx_);
          headerRect.removeFromRight(2);
        }
    
    
        MultiPage* multiPage = pages_[page_index_]->asMultiPage();
        multipage_indicator_->setVisible(multiPage && multiPage->pageCount() > 1);
        if (multiPage && multiPage->pageCount() > 1) {
          auto multiPageSwitcherComponentRect = headerRect.removeFromRight(15);
          multipage_indicator_->setBoundaries(multiPageSwitcherComponentRect);
          multipage_indicator_->draw(gfx_);
          headerRect.removeFromRight(2);
        }
    
    
        auto title = pages_[page_index_]->getTitle();
        title_label_->setText(title);
        title_label_->setBoundaries(headerRect);
        gfx_.fillRect(headerRect.x, headerRect.y, headerRect.w, headerRect.h, COLOR_WHITE);
        gfx_.setTextColor(COLOR_BLACK);
        title_label_->draw(gfx_);
    
        // Draw recording indicator (red square) on the left if recording
        if (audio_recorder_ && audio_recorder_->isRecording()) {
          int indicator_size = 6;
          int indicator_x = headerRect.x + 3;
          int indicator_y = headerRect.y + (kTitleHeight - indicator_size) / 2;
          gfx_.fillRect(indicator_x, indicator_y, indicator_size, indicator_size, IGfxColor::Red());
    third_party/miniacid/src/ui/pages/drum_sequencer_page.cpp:1017:  if (distortion_knob_) drawShortcut(distortion_knob_->getBoundaries(), "A/Z");
    third_party/miniacid/src/ui/pages/drum_sequencer_page.cpp:1018:  if (compression_knob_) drawShortcut(compression_knob_->getBoundaries(), "S/X");
    third_party/miniacid/src/ui/pages/tb303_params_page.cpp:365:  print(cx1 + delta_x_for_controls, center_y_for_knobs + delta_y_for_controls, "A/Z");
    third_party/miniacid/src/ui/pages/tb303_params_page.cpp:366:  print(cx2 + delta_x_for_controls, center_y_for_knobs + delta_y_for_controls, "S/X");
    third_party/miniacid/src/ui/help_dialog_frames.h:88:    drawHelpItem(gfx, layout.right_x, right_y, "CTRL+Q", "Exit", COLOR_LABEL);
    third_party/miniacid/src/ui/help_dialog_frames.h:92:    drawHelpItem(gfx, layout.right_x, right_y, "CTRL+UP/DN", "Subpage", COLOR_LABEL);
    third_party/miniacid/src/ui/help_dialog_frames.h:249:  drawHelpItem(gfx, layout.left_x, left_y, "CTRL+L", "toggle on selection", IGfxColor::Yellow());
    ✓ • 0ms

## Activity

    $ rg -n 'case |lowerKey|key ==' third_party/miniacid/src/ui/pages/pattern_edit_page.cpp | tail -55; sed -n '410,501p' third_party/miniacid/src/ui/miniacid_display.cpp; cat third_party/miniacid/src/ui/help_dialog_frames.h |sed -n '65,120p'; rg -n 'SaveAs|save_name_|ui_event.key' third_party/miniacid/src/ui/pages/project_page.cpp |head -48
    202:    case 'q': return 0;
    203:    case 'w': return 1;
    204:    case 'e': return 2;
    205:    case 'r': return 3;
    206:    case 't': return 4;
    207:    case 'y': return 5;
    208:    case 'u': return 6;
    209:    case 'i': return 7;
    216:    case '1': return 0;
    217:    case '2': return 1;
    218:    case '3': return 2;
    219:    case '4': return 3;
    417:      case MINIACID_APP_EVENT_COPY: {
    430:      case MINIACID_APP_EVENT_PASTE: {
    508:        case MINIACID_LEFT:
    511:        case MINIACID_RIGHT:
    514:        case MINIACID_UP:
    517:        case MINIACID_DOWN:
    534:    char lowerKey = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
    535:    if (lowerKey == 'd') {
    539:    if (lowerKey == 'c') {
    543:    if (lowerKey == 'f') {
    547:    if (lowerKey == 'v') {
    566:    char lowerKey = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
    567:    patternKeyReserved = (lowerKey == 'q' || lowerKey == 'w');
    585:  char lowerKey = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
    586:  switch (lowerKey) {
    587:    case 'q': {
    593:    case 'w': {
    599:    case 'a': {
    608:    case 'z': {
    617:    case 's': {
    626:    case 'x': {
    639:  if (key == '\b') {
    790:    case 0:
      if (event.event_type == MINIACID_KEY_DOWN)
      {
        if (event.ctrl || event.meta) {
          if (event.scancode == MINIACID_LEFT) {
            previousPage();
            return true;
          }
          if (event.scancode == MINIACID_RIGHT) {
            nextPage();
            return true;
          }
        }
    
        char key = event.key;
        if (!key)
          return false;
    
        if (key == '\n' || key == '\r')
        {
          dismissSplash();
          // do not consume this specific event so that pages can also handle it
          return false;
        }
        if (key == '[')
        {
          previousPage();
          return true;
        }
        if (key == ']')
        {
          nextPage();
          return true;
        }
        if (key == ' ')
        {
          withAudioGuard([this]()
                         {
            if (mini_acid_.isPlaying()) {
              mini_acid_.stop();
            } else {
              mini_acid_.start();
            } });
          return true;
        }
    
        char lowerKey = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
        if (event.alt)
        {
          if (lowerKey == 'i')
          {
            withAudioGuard([this]()
                           { mini_acid_.randomize303Pattern(0); });
            return true;
          }
          if (lowerKey == 'o')
          {
            withAudioGuard([this]()
                           { mini_acid_.randomize303Pattern(1); });
            return true;
          }
          if (lowerKey == 'p')
          {
            withAudioGuard([this]()
                           { mini_acid_.randomizeDrumPattern(); });
            return true;
          }
        }
    
        if (lowerKey == 'k' && !(event.alt || event.ctrl || event.meta))
        {
          withAudioGuard([this]()
                         { mini_acid_.setBpm(mini_acid_.bpm() - 5.0f); });
          return true;
        }
        if (lowerKey == 'l' && !(event.alt || event.ctrl || event.meta))
        {
          withAudioGuard([this]()
                         { mini_acid_.setBpm(mini_acid_.bpm() + 5.0f); });
          return true;
        }
    
        switch (key)
        {
        case '-':
          withAudioGuard([this]()
                         { mini_acid_.adjustParameter(MiniAcidParamId::MainVolume, -5); });
          return true;
        case '=':
          withAudioGuard([this]()
                         { mini_acid_.adjustParameter(MiniAcidParamId::MainVolume, 5); });
          return true;
        case '1':
    
      drawHelpHeading(gfx, layout.left_x, left_y, "Transport");
      left_y += lh;
      drawHelpItem(gfx, layout.left_x, left_y, "SPACE", "play/stop", IGfxColor::Green());
      left_y += lh;
      drawHelpItem(gfx, layout.left_x, left_y, "K / L", "BPM -/+", IGfxColor::Cyan());
      left_y += lh;
    
      drawHelpHeading(gfx, layout.left_x, left_y, "Pages");
      left_y += lh;
      drawHelpItem(gfx, layout.left_x, left_y, "[ / ]", "prev/next page", COLOR_LABEL);
      left_y += lh;
      drawHelpItem(gfx, layout.left_x, left_y, "ESC", "Open page help", COLOR_LABEL);
    
      left_y += lh;
      drawHelpHeading(gfx, layout.left_x, left_y, "Playback");
      left_y += lh;
      drawHelpItem(gfx, layout.left_x, left_y, "ALT+I / ALT+O", "303A/303B randomize", IGfxColor::Yellow());
      left_y += lh;
      drawHelpItem(gfx, layout.left_x, left_y, "ALT+P", "drum randomize", IGfxColor::Yellow());
    
      if (w >= 280) {
        int right_y = layout.right_y;
        drawHelpItem(gfx, layout.right_x, right_y, "CTRL+Q", "Exit", COLOR_LABEL);
        right_y += lh;
        drawHelpItem(gfx, layout.right_x, right_y, "TAB", "Next focus", COLOR_LABEL);
        right_y += lh;
        drawHelpItem(gfx, layout.right_x, right_y, "CTRL+UP/DN", "Subpage", COLOR_LABEL);
      }
    }
    
    inline void drawHelpPage303(IGfx& gfx, int x, int y, int w, int h) {
      HelpLayout layout = makeHelpLayout(gfx, x, y, w, h);
      int left_y = layout.left_y;
      int right_y = layout.right_y;
      int lh = layout.line_h;
    
      drawHelpHeading(gfx, layout.left_x, left_y, "303");
      left_y += lh;
      drawHelpItem(gfx, layout.left_x, left_y, "A / Z", "cutoff +/-", COLOR_KNOB_1);
      left_y += lh;
      drawHelpItem(gfx, layout.left_x, left_y, "S / X", "res +/-", COLOR_KNOB_2);
      left_y += lh;
      drawHelpItem(gfx, layout.left_x, left_y, "D / C", "env amt +/-", COLOR_KNOB_3);
      left_y += lh;
      drawHelpItem(gfx, layout.left_x, left_y, "F / V", "decay +/-", COLOR_KNOB_4);
      left_y += lh;
      drawHelpItem(gfx, layout.left_x, left_y, "M", "toggle delay", IGfxColor::Magenta());
      left_y += lh;
      drawHelpItem(gfx, layout.left_x, left_y, "N", "toggle distortion", IGfxColor::Magenta());
    
      drawHelpHeading(gfx, layout.right_x, right_y, "Mutes");
      right_y += lh;
      drawHelpItem(gfx, layout.right_x, right_y, "1", "303A", IGfxColor::Orange());
      right_y += lh;
      drawHelpItem(gfx, layout.right_x, right_y, "2", "303B", IGfxColor::Orange());
    45:    save_name_(generateMemorableName()) {
    79:  dialog_type_ = DialogType::SaveAs;
    81:  save_name_ = mini_acid_.currentSceneName();
    82:  if (save_name_.empty()) save_name_ = generateMemorableName();
    140:  save_name_ = generateMemorableName();
    144:  if (save_name_.empty()) randomizeSaveName();
    146:  std::string name = save_name_;
    160:  std::string name = save_name_;
    172:    if (!save_name_.empty()) save_name_.pop_back();
    179:      if (save_name_.size() < 32) save_name_.push_back(c);
    218:    char key = ui_event.key;
    233:  if (dialog_type_ == DialogType::SaveAs) {
    256:    char key = ui_event.key;
    286:      if (main_focus_ == MainFocus::SaveAs) main_focus_ = MainFocus::Load;
    287:      else if (main_focus_ == MainFocus::New) main_focus_ = MainFocus::SaveAs;
    290:      if (main_focus_ == MainFocus::Load) main_focus_ = MainFocus::SaveAs;
    291:      else if (main_focus_ == MainFocus::SaveAs) main_focus_ = MainFocus::New;
    300:  char key = ui_event.key;
    305:    } else if (main_focus_ == MainFocus::SaveAs) {
    425:  if (dialog_type_ == DialogType::SaveAs) {
    435:    gfx.drawText(dialog_x + 8, input_y + (input_h - line_h) / 2, save_name_.c_str());
    ✓ • 0ms

## Activity

    $ cat src/main.cpp |tail -100; ar t dist/direct-download/zeroacid_0.2.1_rev2_arm64.deb; ldd build/linux-x86-64/Debug/zeroacid |rg 'not found'; ls /usr/bin/*zstd*; rg -n 'PageUp|MULTIPAGE|EXIT|mode' src/app/app.cpp third_party/miniacid/src/ui/miniacid_display.cpp |head -40
    /*
     * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
     *
     * SPDX-License-Identifier: MIT
     */
    
    #include "app.h"
    #include "wav_export.h"
    
    #include <cstdio>
    #include <cstring>
    
    int main(int argc, char** argv) {
        if (argc == 3 && std::strcmp(argv[1], "--export-wav") == 0) {
            if (model::export_pattern_wav(argv[2])) return 0;
            std::fprintf(stderr, "Could not write WAV to %s\n", argv[2]);
            return 1;
        }
        const bool reference_size = argc == 2 && std::strcmp(argv[1], "--editor-240") == 0;
        if (argc != 1 && !reference_size) {
            std::fprintf(stderr, "Usage: zeroacid [--editor-240 | --export-wav FILE]\n");
            return 2;
        }
    
        app::Application application;
        return application.run(reference_size);
    }
    debian-binary
    control.tar.gz
    data.tar.gz
    /usr/bin/pzstd
    /usr/bin/unzstd
    /usr/bin/zstd
    /usr/bin/zstdcat
    /usr/bin/zstdgrep
    /usr/bin/zstdless
    /usr/bin/zstdmt
    third_party/miniacid/src/ui/miniacid_display.cpp:135:      [this]() { dispatchMultiPageEvent(MINIACID_APP_EVENT_MULTIPAGE_UP); },
    third_party/miniacid/src/ui/miniacid_display.cpp:136:      [this]() { dispatchMultiPageEvent(MINIACID_APP_EVENT_MULTIPAGE_DOWN); });
    third_party/miniacid/src/ui/miniacid_display.cpp:214:      gfx_.drawText(exitHint.x + 2, exitHint.y + 1, "^Q EXIT");
    third_party/miniacid/src/ui/miniacid_display.cpp:357:      event.app_event_type = MINIACID_APP_EVENT_MULTIPAGE_DOWN;
    third_party/miniacid/src/ui/miniacid_display.cpp:361:      event.app_event_type = MINIACID_APP_EVENT_MULTIPAGE_UP;
    src/app/app.cpp:15:#include "base_viewmodel.h"
    src/app/app.cpp:85:    ShortcutController(viewmodel::BaseViewModel& model, AssetManager& assets, screen::EditorScreen& editor)
    src/app/app.cpp:86:        : model_(model), editor_(editor), toast_(lv_layer_top(), model, assets) {
    src/app/app.cpp:96:        toast_.show(lv_subject_get_string(model_.status_subject()), view::widgets::ToastTone::Error, 4500);
    src/app/app.cpp:103:            if (!key.repeat) model_.request_quit();
    src/app/app.cpp:130:            case platform::kKeyPageUp: event.key = '['; break;
    src/app/app.cpp:150:    viewmodel::BaseViewModel& model_;
    src/app/app.cpp:200:    viewmodel::BaseViewModel view_model;
    src/app/app.cpp:213:        view_model.set_dark_mode(config.dark_mode);
    src/app/app.cpp:214:        LOG_INFO("loaded config: {} (dark_mode={})",
    src/app/app.cpp:216:                 config.dark_mode ? "yes" : "no");
    src/app/app.cpp:234:                           view_model.is_dark_mode(),
    src/app/app.cpp:238:    simulator_frame.bind_dark_mode(view_model.dark_mode_subject());
    src/app/app.cpp:241:    screen::EditorScreen editor(view_model, assets, reference_size);
    src/app/app.cpp:243:    ShortcutController shortcuts(view_model, assets, editor);
    src/app/app.cpp:247:    auto* quit_observer = lv_subject_add_observer(view_model.quit_requested_subject(),
    src/app/app.cpp:258:        const auto playback = view_model.refresh_playback_status();
    src/app/app.cpp:271:    view_model.shutdown_audio();
    ✓ • 0ms

## Activity

    $ sed -n '540,558p' third_party/miniacid/src/ui/miniacid_display.cpp; sed -n '165,187p;230,278p' third_party/miniacid/src/ui/pages/project_page.cpp; sed -n '550,580p' third_party/miniacid/src/ui/pages/pattern_edit_page.cpp
          return true;
        default:
          break;
        }
      }
    
      return false;
    }
    
    bool MiniAcidDisplay::handleEvent(UIEvent event) {
      if (!help_dialog_visible_ && event.event_type == MINIACID_KEY_DOWN &&
          event.scancode != MINIACID_ESCAPE && pages_[page_index_]->hasModalInput()) {
        return pages_[page_index_]->handleEvent(event);
      }
      if (event.repeat && !canRepeat(event)) return true;
      translateToApplicationEvent(event);
    
      // handle any global application events first
      if (event.event_type == MINIACID_APPLICATION_EVENT) {
        refreshScenes();
      }
      return true;
    }
    
    bool ProjectPage::handleSaveDialogInput(char key) {
      if (key == '\b') {
        if (!save_name_.empty()) save_name_.pop_back();
        return true;
      }
      if (key >= 32 && key < 127) {
        char c = key;
        bool allowed = std::isalnum(static_cast<unsigned char>(c)) || c == '-' || c == '_';
        if (allowed) {
          if (save_name_.size() < 32) save_name_.push_back(c);
          return true;
        }
      }
      return false;
    }
    
    bool ProjectPage::handleEvent(UIEvent& ui_event) {
      if (ui_event.event_type != MINIACID_KEY_DOWN) return false;
        return false;
      }
    
      if (dialog_type_ == DialogType::SaveAs) {
        switch (ui_event.scancode) {
          case MINIACID_LEFT:
            if (save_dialog_focus_ == SaveDialogFocus::Cancel) save_dialog_focus_ = SaveDialogFocus::Save;
            else if (save_dialog_focus_ == SaveDialogFocus::Save) save_dialog_focus_ = SaveDialogFocus::Randomize;
            else if (save_dialog_focus_ == SaveDialogFocus::Randomize) save_dialog_focus_ = SaveDialogFocus::Input;
            return true;
          case MINIACID_RIGHT:
            if (save_dialog_focus_ == SaveDialogFocus::Input) save_dialog_focus_ = SaveDialogFocus::Randomize;
            else if (save_dialog_focus_ == SaveDialogFocus::Randomize) save_dialog_focus_ = SaveDialogFocus::Save;
            else if (save_dialog_focus_ == SaveDialogFocus::Save) save_dialog_focus_ = SaveDialogFocus::Cancel;
            return true;
          case MINIACID_UP:
          case MINIACID_DOWN:
            if (save_dialog_focus_ == SaveDialogFocus::Input) {
              save_dialog_focus_ = SaveDialogFocus::Randomize;
            } else {
              save_dialog_focus_ = SaveDialogFocus::Input;
            }
            return true;
          default:
            break;
        }
        char key = ui_event.key;
        if (save_dialog_focus_ == SaveDialogFocus::Input &&
            !ui_event.ctrl && !ui_event.alt && !ui_event.meta && handleSaveDialogInput(key)) {
          return true;
        }
        if (key == '\n' || key == '\r') {
          if (save_dialog_focus_ == SaveDialogFocus::Randomize) {
            randomizeSaveName();
            return true;
          }
          if (save_dialog_focus_ == SaveDialogFocus::Save || save_dialog_focus_ == SaveDialogFocus::Input) {
            return saveCurrentScene();
          }
          if (save_dialog_focus_ == SaveDialogFocus::Cancel) {
            closeDialog();
            return true;
          }
        }
        if (key == '\b') {
          if (save_dialog_focus_ == SaveDialogFocus::Input) {
            return handleSaveDialogInput(key);
          }
          closeDialog();
        }
    
      }
    
      /*
      int bankIdx = bankIndexFromKey(key);
      if (bankIdx >= 0) {
        setBankIndex(bankIdx);
        if (!mini_acid_.songModeEnabled()) focusChild(bank_bar_.get());
        return true;
      }
        */
    
      int patternIdx = patternIndexFromKey(key);
      bool patternKeyReserved = false;
      if (patternIdx >= 0) {
        char lowerKey = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
        patternKeyReserved = (lowerKey == 'q' || lowerKey == 'w');
        if (!patternKeyReserved || patternRowFocused()) {
          if (mini_acid_.songModeEnabled()) return true;
          focusChild(pattern_bar_.get());
          setPatternCursor(patternIdx);
          withAudioGuard([&]() { mini_acid_.set303PatternIndex(voice_index_, patternIdx); });
          return true;
        }
      }
    
      auto ensureStepFocusAndCursor = [&]() {
        if (patternRowFocused()) {
          focusStepGridFromPatternRow();
        } else if (bankRowFocused()) {
    ✓ • 0ms

## Activity

    $ ar p dist/direct-download/zeroacid_0.2.1_rev2_arm64.deb control.tar.gz | tar -xzO ./control |head -18; python3 - <<'PY'
        import subprocess,tempfile,wave
        with tempfile.TemporaryDirectory() as tmp:
         p=tmp+'/out.wav'; subprocess.run(['build/linux-x86-64/Debug/zeroacid','--export-wav',p],check=True,stdout=subprocess.DEVNULL); w=wave.open(p);print(w.getparams())
        PY
    Architecture: arm64
    Depends: libc6, libstdc++6, libgcc-s1, libfreetype6, libpng16-16, libjpeg62-turbo, zlib1g, libpulse0
    Description: Miniacid pattern and song editor for CardputerZero
    Maintainer: Aaron Reichow <areichow@gmail.com>
    Package: zeroacid
    Priority: optional
    Section: utils
    Version: 0.2.1-rev2
    Installed-Size: 4244
    _wave_params(nchannels=1, sampwidth=2, framerate=44100, nframes=105840, comptype='NONE', compname='not compressed')
    ✓ • 58ms

## Activity

    $ rg -n -i 'alt\+|alt \+' third_party/miniacid/src/ui |head -55; sed -n '185,210p' third_party/miniacid/src/ui/pages/project_page.cpp; sed -n '157,223p' src/app/desktop_virtual_keypad.cpp
    third_party/miniacid/src/ui/help_dialog_frames.h:82:  drawHelpItem(gfx, layout.left_x, left_y, "ALT+I / ALT+O", "303A/303B randomize", IGfxColor::Yellow());
    third_party/miniacid/src/ui/help_dialog_frames.h:84:  drawHelpItem(gfx, layout.left_x, left_y, "ALT+P", "drum randomize", IGfxColor::Yellow());
    third_party/miniacid/src/ui/help_dialog_frames.h:201:  drawHelpItem(gfx, layout.left_x, left_y, "ALT+UP/DN", "slot +/-", IGfxColor::Yellow());
    third_party/miniacid/src/ui/help_dialog_frames.h:221:  drawHelpItem(gfx, layout.left_x, left_y, "ALT+UP/DN @PLAY", "nudge playhead", IGfxColor::Yellow());
    third_party/miniacid/src/ui/pages/pattern_automation_page.cpp:35:    drawHelpItem(gfx, layout.right_x, right_y, "ALT+L/R", "jump", IGfxColor::Yellow());
    
    bool ProjectPage::handleEvent(UIEvent& ui_event) {
      if (ui_event.event_type != MINIACID_KEY_DOWN) return false;
    
      if (dialog_type_ == DialogType::Load) {
        switch (ui_event.scancode) {
          case MINIACID_LEFT:
            if (dialog_focus_ == DialogFocus::Cancel) {
              dialog_focus_ = DialogFocus::List;
              return true;
            }
            break;
          case MINIACID_RIGHT:
            if (dialog_focus_ == DialogFocus::List) {
              dialog_focus_ = DialogFocus::Cancel;
              return true;
            }
            break;
          case MINIACID_UP:
            if (dialog_focus_ == DialogFocus::List) {
              moveSelection(-1);
              return true;
            }
            break;
          case MINIACID_DOWN:
            if (dialog_focus_ == DialogFocus::List) {
                return SDLK_F3;
            case '4':
                return SDLK_F4;
            case '5':
                return SDLK_F5;
            case '6':
                return SDLK_F6;
            case '7':
                return SDLK_F7;
            case '8':
                return SDLK_F8;
            case '9':
                return SDLK_F9;
            case '0':
                return SDLK_F10;
            case 'q':
                return SDLK_AUDIOPLAY;
            case 'w':
                return SDLK_AUDIOPREV;
            case 'e':
                return SDLK_AUDIONEXT;
            case 'u':
                return SDLK_BRIGHTNESSDOWN;
            case 'i':
                return SDLK_BRIGHTNESSUP;
            case 'o':
                return SDLK_F11;
            case 'p':
                return SDLK_F12;
            case 'a':
                return SDLK_MUTE;
            case 's':
                return SDLK_VOLUMEDOWN;
            case 'd':
                return SDLK_VOLUMEUP;
            case 'f':
                return LV_KEY_UP;
            case 'h':
                return platform::kKeyHelp;
            case 'j':
                return platform::kKeyPrintScreen;
            case 'k':
                return LV_KEY_HOME;
            case 'l':
                return platform::kKeyPageUp;
            case 'z':
                return LV_KEY_LEFT;
            case 'x':
                return LV_KEY_DOWN;
            case 'c':
                return LV_KEY_RIGHT;
            case 'b':
                return SDLK_INSERT;
            case 'n':
                return LV_KEY_END;
            case 'm':
                return platform::kKeyPageDown;
            default:
                return 0;
        }
    }
    
    std::string key_kind_name(const KeySpec& key) {
        switch (key.kind) {
            case KeyKind::Character:
                return key.base == ' ' ? "space" : std::string(1, key.base);
            case KeyKind::Backspace:
    ✓ • 0ms

## Assistant

**The checkout contains a packaged editor. The clearest unfinished milestone is saving your work across launches.** The bass, drum, automation, and song editors are present. I verified the direct-download package checksum, inspected its `arm64` metadata (`0.2.1-rev2`), and ran the desktop binary’s WAV export. It produced 2.4 seconds of 44.1 kHz, 16-bit mono audio. The Project page still saves scenes in an in-memory map, and the editor has no live recorder attached. Most of the port is uncommitted, including the vendored engine and editor. I can’t establish whether Imp was interrupted, but there’s a substantial working baseline to preserve. I made no changes and haven’t tested the physical Zero. [Scene storage](/home/rev/dev/zeroacid/src/model/scene_session.h) · [Editor construction](/home/rev/dev/zeroacid/src/view/screens/editor_screen.cpp) · [Current package](/home/rev/dev/zeroacid/dist/direct-download/zeroacid_0.2.1_rev2_arm64.deb)

**The first remap I’d try is `D/Z`, `F/X`, `G/C`, `H/V` for four increase/decrease pairs.** On the Zero, each pair is a physical column. The existing `A/Z`, `S/X`, `D/C`, `F/V` bindings put the lower key two columns to the right of its upper partner. On the 303 knob page, the proposed layout lets you move left to right across cutoff, resonance, envelope, and decay, then move one key down to reverse an adjustment. That same gesture can edit semitones and octaves on a focused bass step. [Zero keyboard matrix](/home/rev/dev/zeroacid/src/app/desktop_virtual_keypad.cpp) · [Current knob labels](/home/rev/dev/zeroacid/third_party/miniacid/src/ui/pages/tb303_params_page.cpp:365)

For navigation, I’d **keep `Fn+L/M` for previous/next page and try `Alt+L/M` for previous/next subpage**. `L` sits directly above `M` at the right edge. Your right thumb learns one pair, and your left thumb chooses what moves. Today the documented subpage gesture is `Ctrl+Up/Down`, and producing the arrows on the built-in keyboard already requires `Fn`. I’d test the proposed pair in hand before extending the remap to every editor. [Current bindings](/home/rev/dev/zeroacid/README.md)

The screenshots also show where a few pixels could do more work. The header permanently advertises `^Q EXIT`, while the bass grid gives no hint for changing the selected note. On Song, the magenta playback row and yellow edit cursor can occupy different rows, but nothing labels their roles. I’d spend the available space on **what is selected, what is playing, and what the next keypress will do**. [Bass editor](/home/rev/dev/zeroacid/screenshot/zeroacid-bass-editor.png) · [Song editor](/home/rev/dev/zeroacid/screenshot/zeroacid-song-editor.png)

### Prompt for Imp

> Resume from the current `~/dev/zeroacid` working tree. Preserve the uncommitted port and use the existing rev2 package as the comparison build. This round should deliver a Zero-native keyboard layout I can try on the device, clearer editing feedback, and scene saves that survive quitting. Keep the 44.1 kHz engine and existing scene format. Live WAV recording can stay in its own milestone.
>
> **1. Make the physical grid work for the player.** Use `src/app/desktop_virtual_keypad.cpp` as the physical layout reference. On the 303 parameter page, implement four vertical pairs, upper key increases and lower key decreases: `D/Z` cutoff, `F/X` resonance, `G/C` envelope amount, `H/V` decay. On a focused bass step, try `D/Z` for semitone up/down and `F/X` for octave up/down. Keep `Q/W` for slide/accent there and preserve pattern selection on the pattern row. Keep Space for transport, the number row for mutes, and the printed Fn arrows for movement. Keep `Fn+L/M` for previous/next main page and add `Alt+L/M` for previous/next subpage. Preserve desktop arrow and Page Up/Down access.
>
> **2. Make subsequent remaps cheap.** Trace each changed binding through SDL, the clickable simulator keyboard, evdev, modal dialogs, and the focused page. Keep the Zero action-to-key assignments and their display names together so the help overlay, knob labels, and README agree. Resolve collisions by focus and modifier. For example, `Alt+L` must change subpage exactly once without changing tempo, and typing `d`, `f`, or `l` in a scene name must enter text. Holds should repeat adjustments and cursor movement. Toggles, transport, and page changes should fire once per press. Keep existing aliases wherever their meanings remain unambiguous. No keybinding settings screen is needed this round.
>
> **3. Show the player what the controls mean.** Replace the permanent `^Q EXIT` hint with a discoverable `Esc Help` hint and keep `Ctrl+Q` visible in help. On bass and drum grids, make the edit cursor visually distinct from the running playhead, including when both land on the same step. On Song, distinguish the playing row from the edited cell with a shape or marker that survives the color change. Add a brief focus-specific hint where it helps most, such as the pitch keys on a bass step or Enter on a drum hit. Check readability in actual 320×170 screenshots with the transport running.
>
> **4. Close the save/relaunch gap.** Replace session-only scene storage with durable per-user storage. Support named ADV-compatible JSON scenes, remember the current scene, write atomically, and give visible save success or failure feedback. Keep disk I/O outside the audio-critical engine lock and avoid rescanning the scene directory every draw while a dialog is open. Verify that editing a scene, saving it, quitting through `Ctrl+Q`, and relaunching restores the edit.
>
> **Deliver a package I can compare with rev2.** Build the desktop simulator and a new arm64 `.deb` with a distinct Debian revision. Exercise the changed bindings through the simulator’s **Zero keypad** as well as a desktop keyboard. Include the package path, a compact physical key diagram, and bass and song screenshots taken during playback. Clearly identify anything that still needs hardware verification. My on-device trial should take about a minute: start playback, change a bass note and its octave, adjust cutoff in both directions, switch to automation and back, toggle a drum hit, then save, quit, and reopen the scene.

## User

Imp has finished. Review its work. give me a prompt for imp for fixes or port completion.

## Assistant

I’ll check Imp’s changes against the keyboard, UI, scene-saving, and packaging goals, then use what I can verify to write the next handoff.

## Activity

    $ cat README.md; rg --files src tests | sort
    # ZeroAcid
    
    ZeroAcid runs miniacid's instrument editor on CardputerZero and in the template's desktop simulator. The editor fills the 320×170 display with the upstream 5×7 bitmap text, controls, sequencer grids, help overlays and mute row. On first launch it opens the built-in two-303 and 808 scene at 100 BPM. Subsequent launches restore the selected saved scene.
    
    ## Keyboard
    
    | Key | Action |
    | --- | --- |
    | Key | Action |
    | --- | --- |
    | Space | Play or stop |
    | Fn+L / Fn+M | Previous / next main page |
    | Alt+L / Alt+M | Previous / next subpage, including automation |
    | Fn+F / Z / X / C | Move up / left / down / right |
    | Tab / Shift+Tab | Move focus forward / backward |
    | Esc or Fn+H | Contextual help |
    | 1–0 | Mute 303A, 303B, kick, snare, closed hat, open hat, mid tom, high tom, rim, clap |
    | Ctrl+S | Save the current scene |
    | Ctrl+Q | Exit to the launcher |
    | Fn+J | Take a screenshot |
    
    ```text
                   D          F          G          H
                   ↑          ↑          ↑          ↑
    303 knobs    Cutoff    Resonance   Envelope    Decay
    Bass step      Note      Octave
                   ↓          ↓          ↓          ↓
                   Z          X          C          V
    ```
    
    Desktop aliases include arrow keys, Page Up/Down, brackets and Ctrl+Left/Right for main pages, Ctrl+Up/Down for subpages, F1 for help, and Print Screen for screenshots. Sym+U/I gives brackets on the Zero. A/S remain aliases for D/F on the 303 knobs and bass steps. Use T / Shift+T to advance or go back through oscillator choices.
    
    - On a bass step, Q toggles slide and W toggles accent. On the pattern row, Q/W select pattern slots.
    - On a drum step, Enter toggles a hit. W toggles accent. Backspace clears a bass note or song cell.
    - On automation, press Tab to reach the graph. Arrow keys move the cursor, Enter toggles a node, Backspace removes it, and Alt+Left/Right jumps between nodes.
    - On Song, Q–I assign a pattern to the focused cell. Alt+Up/Down changes the bank and slot, or moves the playhead with PLAYHD focused. Shift+arrows selects cells for copy, cut or paste. M toggles Song mode and Ctrl+L toggles the selected loop.
    
    ## Scene saves
    
    Use **Ctrl+S** to save the current scene or **Project → Save As** to give it a name. Use **Project → Load** to reopen a different scene. Names accept letters, digits, hyphens and underscores. The editor shows save success or failure in a notification. On Linux the scenes are ADV-compatible JSON files under `$XDG_DATA_HOME/zeroacid` or `~/.local/share/zeroacid`. The selected scene is remembered in the same directory.
    
    ## Audio and editor access
    
    The editor and sound producer share one MiniAcid instance. Keyboard edits, drawing and waveform reads run on the UI thread under the same engine lock. The producer tries the lock between 256-frame blocks and leaves queued audio available while the UI holds it. The device callback drains a preallocated single-producer queue with no engine access, allocation or file I/O. It fills any shortage with silence and reports missing engine frames after playback closes.
    
    The master format is 44,100 Hz signed 16-bit mono. SDL handles desktop output conversion. On the Zero, miniaudio streams to the default PulseAudio sink. The audio queue holds up to 2,048 rendered frames before output. The backend separately requests three 512-frame periods and logs the negotiated stream and buffer attributes.
    
    ## Build and package
    
    On Linux, install CMake 3.31 or newer, Ninja, GCC, and the SDL2, FreeType, libpng, libjpeg, zlib and fmt development packages. Build and run the simulator.
    
    ```sh
    cmake --preset linux-x86-64
    cmake --build --preset linux-x86-64-dbg
    ./build/linux-x86-64/Debug/zeroacid
    ```
    
    The existing macOS and Windows presets are listed by `cmake --list-presets`. For a CardputerZero package, put `aarch64-linux-gnu-gcc` and `aarch64-linux-gnu-g++` on `PATH`. The cross toolchain downloads the Zero BSP sysroot on first configure. Build the release and Debian package with the existing workflow.
    
    ```sh
    cmake --workflow --preset cp0-cross-package
    ```
    
    Use `--editor-240` with the simulator to compare the original 240×135 editor layout. The editor package is `dist/zeroacid_0.2.1_rev3_arm64.deb`. It installs `/usr/bin/zeroacid`, the ZeroAcid APPLaunch entry and icon, and the default theme configuration in `/etc/zeroacid.conf`. The systemd service is disabled by default.
    
    ## Physical Zero checkpoint
    
    1. Copy `dist/zeroacid_0.2.1_rev3_arm64.deb` to the Zero and run `sudo apt install ./zeroacid_0.2.1_rev3_arm64.deb`.
    2. Launch **ZeroAcid** from Home and press **Space**. On the 303A knob page, press **D**, then **Z** and watch cutoff move in each direction.
    3. Press **Fn+M** for the bass grid. On a filled step, press **D** and **F** to raise the note and octave. Press **Alt+M** for automation and **Alt+L** to return.
    4. Press **Fn+M** three times to reach drums. Use the Fn arrows to focus a drum cell and press **Enter** to toggle it.
    5. Press **Ctrl+S** and check for “Scene saved.” Press **Ctrl+Q**, relaunch from Home, and check the edited note and drum hit. Press **Space** to hear the saved pattern.
    
    A physical busy-song run with live recording and concurrent edits remains a later qualification milestone.
    
    ## WAV export and timing checks
    
    Use the executable to render one loop of the default scene to a PCM WAV. The export uses the engine's master format and lasts 2.4 seconds.
    
    ```sh
    ./build/linux-x86-64/Debug/zeroacid --export-wav pattern.wav
    ```
    
    The comparison probe builds the pinned upstream reference and ZeroAcid's engine, then loads the same serialized ADV scene at both rates. Pass a checkout of miniacid holding the pinned revision. The checkout is only needed for the comparison.
    
    ```sh
    bash tests/compare-rates.sh /path/to/miniacid
    ```
    
    ## Attribution
    
    ZeroAcid uses CardputerZero Template and the miniacid editor, engine and default scene by Hector Urtubia. The vendored sources, revision and applicable license notices are included in the repository, with notices in the package. [miniacid source and notices](third_party/miniacid/README.md)
    src/app/app.cpp
    src/app/app.h
    src/app/application_config.cpp
    src/app/application_config.h
    src/app/asset_manager.cpp
    src/app/asset_manager.h
    src/app/desktop_simulator_frame.cpp
    src/app/desktop_simulator_frame.h
    src/app/desktop_virtual_keypad.cpp
    src/app/desktop_virtual_keypad.h
    src/config/lv_conf.h
    src/config/lv_conf_cm0.h
    src/config/lv_conf_desktop.h
    src/logger/logger.cpp
    src/logger/logger.h
    src/main.cpp
    src/model/base_model.cpp
    src/model/base_model.h
    src/model/pattern.cpp
    src/model/pattern.h
    src/model/scene_session.cpp
    src/model/scene_session.h
    src/model/wav_export.cpp
    src/model/wav_export.h
    src/platform/device_status.cpp
    src/platform/device_status.h
    src/platform/linux_input.cpp
    src/platform/linux_input.h
    src/platform/pattern_playback.cpp
    src/platform/pattern_playback.h
    src/platform/screenshot_service.cpp
    src/platform/screenshot_service.h
    src/reactive/bindings.cpp
    src/reactive/bindings.h
    src/reactive/subjects.cpp
    src/reactive/subjects.h
    src/view/canvas_gfx.cpp
    src/view/canvas_gfx.h
    src/view/screens/base_screen.cpp
    src/view/screens/base_screen.h
    src/view/screens/editor_screen.cpp
    src/view/screens/editor_screen.h
    src/view/theme.cpp
    src/view/theme.h
    src/view/ui_const.h
    src/view/widgets/base_widget.h
    src/view/widgets/help_popup.cpp
    src/view/widgets/help_popup.h
    src/view/widgets/icon_button.cpp
    src/view/widgets/icon_button.h
    src/view/widgets/navbar.cpp
    src/view/widgets/navbar.h
    src/view/widgets/titlebar.cpp
    src/view/widgets/titlebar.h
    src/view/widgets/toast.cpp
    src/view/widgets/toast.h
    src/viewmodel/base_viewmodel.cpp
    src/viewmodel/base_viewmodel.h
    tests/compare-rates.sh
    tests/rate_probe.cpp
    ✓ • 0ms

## Activity

    $ git status --short --branch; git log -5 --oneline; ls -lt dist dist/direct-download; ls tests
    ## main...origin/main [ahead 1]
     M CMakeLists.txt
     M README.md
     M app-builder.json
     M cmake/cm0-package.cmake
     M cmake/templates/app.desktop.in
     M cmake/templates/conffiles.in
     D config/template-app.conf
     M deploy.sh
     M src/app/app.cpp
     M src/app/app.h
     M src/app/asset_manager.cpp
     M src/app/desktop_simulator_frame.cpp
     M src/app/desktop_simulator_frame.h
     M src/app/desktop_virtual_keypad.cpp
     M src/app/desktop_virtual_keypad.h
     D src/app/screen_manager.h
     D src/app/screen_namager.cpp
     M src/config/lv_conf_desktop.h
     M src/main.cpp
     M src/model/base_model.cpp
     M src/model/base_model.h
     M src/platform/linux_input.cpp
     M src/platform/linux_input.h
     M src/platform/screenshot_service.cpp
     D src/view/screens/apple_screen.cpp
     D src/view/screens/apple_screen.h
     M src/view/screens/base_screen.cpp
     M src/view/screens/base_screen.h
     D src/view/screens/butter_screen.cpp
     D src/view/screens/butter_screen.h
     M src/view/widgets/help_popup.cpp
     M src/view/widgets/help_popup.h
     M src/view/widgets/navbar.cpp
     M src/view/widgets/navbar.h
     M src/viewmodel/base_viewmodel.cpp
     M src/viewmodel/base_viewmodel.h
     M vcpkg.json
    ?? assets/images/zeroacid.png
    ?? codex-session-01a23408-a919-72e3-8c9a-6b3a84026eb5.md
    ?? config/zeroacid.conf
    ?? screenshot/zeroacid-bass-editor.png
    ?? screenshot/zeroacid-bass-rev3.png
    ?? screenshot/zeroacid-drums-rev3.png
    ?? screenshot/zeroacid-playing-light.png
    ?? screenshot/zeroacid-song-editor.png
    ?? screenshot/zeroacid-song-rev3.png
    ?? screenshot/zeroacid-stopped-dark.png
    ?? src/model/pattern.cpp
    ?? src/model/pattern.h
    ?? src/model/scene_session.cpp
    ?? src/model/scene_session.h
    ?? src/model/wav_export.cpp
    ?? src/model/wav_export.h
    ?? src/platform/pattern_playback.cpp
    ?? src/platform/pattern_playback.h
    ?? src/view/canvas_gfx.cpp
    ?? src/view/canvas_gfx.h
    ?? src/view/screens/editor_screen.cpp
    ?? src/view/screens/editor_screen.h
    ?? tests/
    ?? third_party/
    22c9d6f ignore .local/
    477fa6d Change revision placeholder from m5stack1 to rev1
    80ca83e fix: popup hint
    014130f fix the fmt compatibility issue
    b6e5435 feat: ship deliberately invalid placeholder metadata in the template
    dist:
    total 6896
    -rw-r--r-- 1 rev rev      96 Dec  2 09:58 zeroacid_0.2.1_rev3_arm64.deb.sha256
    -rw-r--r-- 1 rev rev 2338636 Dec  2 09:42 zeroacid_0.2.1_rev3_arm64.deb
    drwxr-xr-x 1 rev rev     130 Dec  1 23:13 direct-download
    -rw-r--r-- 1 rev rev 2331020 Dec  1 21:24 zeroacid_0.2.1_rev2_arm64.deb
    -rw-r--r-- 1 rev rev 2170074 Dec  1 20:28 zeroacid_0.2.1_rev1_arm64.deb
    -rw-r--r-- 1 rev rev  211724 Dec  1 20:26 zeroacid-default.wav
    drwxr-xr-x 1 rev rev      10 Dec  1 20:13 _CPack_Packages
    
    dist/direct-download:
    total 2284
    -rw-r--r-- 1 rev rev      96 Dec  1 23:13 zeroacid_0.2.1_rev2_arm64.deb.sha256
    -rw-r--r-- 1 rev rev 2330912 Dec  1 23:13 zeroacid_0.2.1_rev2_arm64.deb
    compare-rates.sh
    rate_probe.cpp
    ✓ • 0ms

## Activity

    $ cat src/model/scene_session.{h,cpp}; rg -n 'record|save|error|pending' src/{app,model,viewmodel,platform,view/screens} -g '*.cpp' | head -180
    // SPDX-License-Identifier: MIT
    #pragma once
    
    #include "scene_storage.h"
    
    #include <filesystem>
    #include <map>
    #include <set>
    
    namespace model {
    
    // Cache accessed by the editor under the engine lock. Flush on the GUI thread
    // after releasing that lock.
    class SceneSession final : public SceneStorage {
    public:
        void initializeStorage() override;
        enum class Flush { Idle, Selected, Saved, Failed };
        Flush flush();
        bool readScene(std::string& out) override;
        bool writeScene(const std::string& data) override;
        bool readScene(SceneManager& manager) override;
        bool writeScene(const SceneManager& manager) override;
        std::vector<std::string> getAvailableSceneNames() const override;
        std::string getCurrentSceneName() const override { return current_; }
        bool setCurrentSceneName(const std::string& name) override;
    
    private:
        std::filesystem::path directory_;
        std::set<std::string> dirty_;
        std::string persisted_ = "default";
        bool flush_requested_ = false;
        std::string current_ = "default";
        std::map<std::string, std::string> scenes_;
    };
    
    } // namespace model
    // SPDX-License-Identifier: MIT
    #include "scene_session.h"
    
    #include "scenes.h"
    
    #include <cstdlib>
    #include <fstream>
    #include <utility>
    
    namespace model {
    namespace fs = std::filesystem;
    
    namespace {
    bool valid_name(const std::string& name) {
        return !name.empty() && name.size() <= 64 &&
               name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-") == std::string::npos;
    }
    
    std::string read_file(const fs::path& path) {
        std::ifstream input(path, std::ios::binary);
        return {std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
    }
    
    bool replace_file(const fs::path& path, const std::string& data) {
        auto temporary = path;
        temporary += ".tmp";
        std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
        output.write(data.data(), static_cast<std::streamsize>(data.size()));
        output.close();
        std::error_code error;
        if (output) {
            fs::rename(temporary, path, error);
            if (!error) return true;
        }
        fs::remove(temporary, error);
        return false;
    }
    }
    
    void SceneSession::initializeStorage() {
        if (const char* data = std::getenv("XDG_DATA_HOME"); data && fs::path(data).is_absolute()) {
            directory_ = fs::path(data) / "zeroacid";
        } else if (const char* home = std::getenv("HOME"); home && *home) {
            directory_ = fs::path(home) / ".local" / "share" / "zeroacid";
        }
        if (directory_.empty()) return;
    
        std::error_code error;
        for (fs::directory_iterator it(directory_, error), end; !error && it != end; it.increment(error)) {
            const auto& path = it->path();
            const auto name = path.stem().string();
            std::error_code entry_error;
            if (path.extension() == ".adv" && valid_name(name) && it->is_regular_file(entry_error)) {
                auto data = read_file(path);
                if (!data.empty()) scenes_.emplace(name, std::move(data));
            }
        }
        const auto selected = read_file(directory_ / "current");
        if (scenes_.count(selected)) current_ = persisted_ = selected;
    }
    
    SceneSession::Flush SceneSession::flush() {
        if (!std::exchange(flush_requested_, false)) return Flush::Idle;
        if (dirty_.empty() && current_ == persisted_) return Flush::Idle;
        if (directory_.empty()) return Flush::Failed;
    
        std::error_code error;
        fs::create_directories(directory_, error);
        if (error) return Flush::Failed;
        const bool saving = !dirty_.empty();
        for (auto it = dirty_.begin(); it != dirty_.end();) {
            if (!replace_file(directory_ / (*it + ".adv"), scenes_.at(*it))) return Flush::Failed;
            it = dirty_.erase(it);
        }
        if (current_ != persisted_) {
            if (!replace_file(directory_ / "current", current_)) return Flush::Failed;
            persisted_ = current_;
        }
        return saving ? Flush::Saved : Flush::Selected;
    }
    
    
    bool SceneSession::readScene(std::string& out) {
        const auto scene = scenes_.find(current_);
        if (scene == scenes_.end()) return false;
        out = scene->second;
        return true;
    }
    
    bool SceneSession::writeScene(const std::string& data) {
        scenes_.insert_or_assign(current_, data);
        dirty_.insert(current_);
        flush_requested_ = true;
        return true;
    }
    
    bool SceneSession::readScene(SceneManager& manager) {
        const auto scene = scenes_.find(current_);
        return scene != scenes_.end() && manager.loadScene(scene->second);
    }
    
    bool SceneSession::writeScene(const SceneManager& manager) {
        return writeScene(manager.dumpCurrentScene());
    }
    
    std::vector<std::string> SceneSession::getAvailableSceneNames() const {
        std::vector<std::string> names;
        for (const auto& scene : scenes_) names.push_back(scene.first);
        return names;
    }
    
    bool SceneSession::setCurrentSceneName(const std::string& name) {
        if (!valid_name(name)) return false;
        if (current_ != name) flush_requested_ = true;
        current_ = name;
        return true;
    }
    
    } // namespace model
    src/platform/device_status.cpp:56:    std::error_code ec;
    src/platform/device_status.cpp:102:    std::error_code ec;
    src/model/scene_session.cpp:30:    std::error_code error;
    src/model/scene_session.cpp:32:        fs::rename(temporary, path, error);
    src/model/scene_session.cpp:33:        if (!error) return true;
    src/model/scene_session.cpp:35:    fs::remove(temporary, error);
    src/model/scene_session.cpp:48:    std::error_code error;
    src/model/scene_session.cpp:49:    for (fs::directory_iterator it(directory_, error), end; !error && it != end; it.increment(error)) {
    src/model/scene_session.cpp:52:        std::error_code entry_error;
    src/model/scene_session.cpp:53:        if (path.extension() == ".adv" && valid_name(name) && it->is_regular_file(entry_error)) {
    src/model/scene_session.cpp:67:    std::error_code error;
    src/model/scene_session.cpp:68:    fs::create_directories(directory_, error);
    src/model/scene_session.cpp:69:    if (error) return Flush::Failed;
    src/platform/screenshot_service.cpp:73:               std::string& error) {
    src/platform/screenshot_service.cpp:75:        error = "Invalid LVGL snapshot";
    src/platform/screenshot_service.cpp:81:        error = "Unable to open PNG file";
    src/platform/screenshot_service.cpp:92:        error = "Unable to initialize PNG encoder";
    src/platform/screenshot_service.cpp:99:        error = "PNG encoding failed";
    src/platform/screenshot_service.cpp:144:        result.error = "No active screen";
    src/platform/screenshot_service.cpp:149:    std::error_code filesystem_error;
    src/platform/screenshot_service.cpp:150:    std::filesystem::create_directories(directory, filesystem_error);
    src/platform/screenshot_service.cpp:151:    if (filesystem_error) {
    src/platform/screenshot_service.cpp:152:        result.error = "Unable to create screenshot directory: " + filesystem_error.message();
    src/platform/screenshot_service.cpp:159:        result.error = "LVGL snapshot failed";
    src/platform/screenshot_service.cpp:163:    result.success = write_png(path, snapshot, result.error);
    src/platform/linux_input.cpp:49:    bool router_event_pending{false};
    src/platform/linux_input.cpp:177:        if (!keypad->router_event_pending) {
    src/platform/linux_input.cpp:181:        keypad->router_event_pending = false;
    src/platform/linux_input.cpp:347:        keypad->router_event_pending = true;
    src/platform/linux_input.cpp:412:        LV_LOG_WARN("failed to open input device %s: %s", path, strerror(errno));
    src/platform/linux_input.cpp:437:        LV_LOG_WARN("failed to open /dev/input: %s", strerror(errno));
    src/app/app.cpp:95:    void show_audio_error() {
    src/app/app.cpp:109:                toast_.show(result.success ? "Saved to " + result.path : "Screenshot failed: " + result.error,
    src/app/app.cpp:147:                toast_.show("Scene saved", view::widgets::ToastTone::Success, 1400);
    src/app/app.cpp:215:        std::error_code filesystem_error;
    src/app/app.cpp:216:        if (std::filesystem::is_regular_file(user_config_path, filesystem_error)) {
    src/app/app.cpp:222:    std::string config_error;
    src/app/app.cpp:223:    if (load_application_config(loaded_config_path, config, config_error)) {
    src/app/app.cpp:229:        LOG_WARN("failed to load config {}: {}; using defaults", loaded_config_path, config_error);
    src/app/app.cpp:271:            shortcuts.show_audio_error();
    src/app/asset_manager.cpp:41:    std::error_code ec;
    src/app/asset_manager.cpp:46:    std::error_code ec;
    src/app/desktop_virtual_keypad.cpp:365:    if (!keypad || keypad->pending_key_ == 0) {
    src/app/desktop_virtual_keypad.cpp:370:    data->key = keypad->pending_key_;
    src/app/desktop_virtual_keypad.cpp:371:    data->state = keypad->pending_pressed_ ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
    src/app/desktop_virtual_keypad.cpp:536:    pending_key_ = key;
    src/app/desktop_virtual_keypad.cpp:537:    pending_pressed_ = pressed;
    src/app/desktop_virtual_keypad.cpp:540:        pending_key_ = 0;
    src/app/application_config.cpp:64:                             std::string& error) {
    src/app/application_config.cpp:65:    error.clear();
    src/app/application_config.cpp:68:        error = "could not open file";
    src/app/application_config.cpp:95:                error = "invalid dark_mode value at line " + std::to_string(line_number);
    src/app/application_config.cpp:104:bool save_application_config(const std::string& path,
    src/app/application_config.cpp:106:                             std::string& error) {
    src/app/application_config.cpp:107:    error.clear();
    src/app/application_config.cpp:112:        std::error_code filesystem_error;
    src/app/application_config.cpp:113:        std::filesystem::create_directories(parent, filesystem_error);
    src/app/application_config.cpp:114:        if (filesystem_error) {
    src/app/application_config.cpp:115:            error = "could not create parent directory: " + filesystem_error.message();
    src/app/application_config.cpp:168:        error = "could not open file for writing";
    src/app/application_config.cpp:175:        error = "failed while writing file";
    ✓ • 0ms

## Activity

    $ ls -lt screenshot; git diff --check; ls -la |head -45; cat CMakePresets.json |tail -83
    total 528
    -rw-r--r-- 1 rev rev   1649 Dec  2 09:59 zeroacid-bass-rev3.png
    -rw-r--r-- 1 rev rev   1740 Dec  2 09:59 zeroacid-drums-rev3.png
    -rw-r--r-- 1 rev rev   1290 Dec  2 09:59 zeroacid-song-rev3.png
    -rw-r--r-- 1 rev rev   1373 Dec  1 21:30 zeroacid-song-editor.png
    -rw-r--r-- 1 rev rev   1523 Dec  1 21:30 zeroacid-bass-editor.png
    -rw-r--r-- 1 rev rev   3192 Dec  1 20:28 zeroacid-stopped-dark.png
    -rw-r--r-- 1 rev rev   3250 Dec  1 20:28 zeroacid-playing-light.png
    -rw-r--r-- 1 rev rev 175528 Dec  1 17:36 app-simulator-dark-darwin.png
    -rw-r--r-- 1 rev rev 183267 Dec  1 17:36 app-simulator-light-darwin.png
    -rw-r--r-- 1 rev rev  43986 Dec  1 17:36 darwin_screenshot.png
    -rw-r--r-- 1 rev rev  47002 Dec  1 17:36 linux_screenshot.png
    -rw-r--r-- 1 rev rev  55468 Dec  1 17:36 win_screenshot.png
    total 324
    drwxr-xr-x 1 rev rev    514 Dec  2 10:00 .
    drwxr-xr-x 1 rev rev    518 Dec  1 17:54 ..
    drwxr-xr-x 1 rev rev     12 Dec  1 17:36 .agents
    dr-xr-xr-x 2 rev rev     40 Dec  2 10:00 .aws
    drwxr-xr-x 1 rev rev    580 Dec  1 21:19 .cache
    dr-xr-xr-x 2 rev rev     40 Dec  2 10:00 .codex
    drwxr-xr-x 1 rev rev    150 Dec  1 23:26 .git
    -rw-r--r-- 1 rev rev   1975 Dec  1 17:42 .gitignore
    drwxr-xr-x 1 rev rev     16 Dec  1 17:54 .local
    -rw-r--r-- 1 rev rev  21647 Dec  1 21:15 CMakeLists.txt
    -rw-r--r-- 1 rev rev   8563 Dec  1 17:36 CMakePresets.json
    -rw-r--r-- 1 rev rev   1088 Dec  1 17:36 LICENSE
    -rw-r--r-- 1 rev rev   6116 Dec  2 09:41 README.md
    -rw-r--r-- 1 rev rev    948 Dec  1 21:30 app-builder.json
    drwxr-xr-x 1 rev rev     32 Dec  1 17:36 assets
    drwxr-xr-x 1 rev rev     96 Dec  1 18:07 build
    drwxr-xr-x 1 rev rev     72 Dec  1 20:28 cmake
    -rw------- 1 rev rev 261146 Dec  1 23:25 codex-session-01a23408-a919-72e3-8c9a-6b3a84026eb5.md
    drwxr-xr-x 1 rev rev     26 Dec  1 18:04 config
    -rwxr-xr-x 1 rev rev   1119 Dec  1 18:04 deploy.sh
    drwxr-xr-x 1 rev rev    346 Dec  2 09:58 dist
    drwxr-xr-x 1 rev rev    568 Dec  2 09:59 screenshot
    drwxr-xr-x 1 rev rev    114 Dec  1 17:36 src
    drwxr-xr-x 1 rev rev     60 Dec  1 20:20 tests
    drwxr-xr-x 1 rev rev     16 Dec  1 18:04 third_party
    -rw-r--r-- 1 rev rev    166 Dec  1 17:36 vcpkg-configuration.json
    -rw-r--r-- 1 rev rev    556 Dec  1 18:04 vcpkg.json
                "name": "darwin-arm64-rel",
                "configurePreset": "darwin-arm64",
                "configuration": "Release"
            },
            {
                "name": "darwin-x86-64-dbg",
                "configurePreset": "darwin-x86-64",
                "configuration": "Debug"
            },
            {
                "name": "darwin-x86-64-rel",
                "configurePreset": "darwin-x86-64",
                "configuration": "Release"
            },
            {
                "name": "linux-x86-64-dbg",
                "configurePreset": "linux-x86-64",
                "configuration": "Debug"
            },
            {
                "name": "linux-x86-64-rel",
                "configurePreset": "linux-x86-64",
                "configuration": "Release"
            },
            {
                "name": "win32-msvc-dbg",
                "configurePreset": "win32-msvc",
                "configuration": "Debug"
            },
            {
                "name": "win32-msvc-rel",
                "configurePreset": "win32-msvc",
                "configuration": "Release"
            },
            {
                "name": "win32-mingw64-dbg",
                "configurePreset": "win32-mingw64",
                "configuration": "Debug"
            },
            {
                "name": "win32-mingw64-rel",
                "configurePreset": "win32-mingw64",
                "configuration": "Release"
            }
        ],
        "packagePresets": [
            {
                "name": "cp0-cross-deb",
                "displayName": "CardputerZero Debian Package",
                "description": "Package the CardputerZero release build as a Debian package in dist/",
                "configurePreset": "cp0-cross",
                "generators": [
                    "DEB"
                ],
                "configurations": [
                    "Release"
                ],
                "configFile": "${sourceDir}/build/cp0-cross/CPackConfig.cmake",
                "packageDirectory": "${sourceDir}/dist"
            }
        ],
        "workflowPresets": [
            {
                "name": "cp0-cross-package",
                "displayName": "Configure, Build, and Package CardputerZero",
                "description": "Configure cp0-cross, build Release, then produce the Debian package",
                "steps": [
                    {
                        "type": "configure",
                        "name": "cp0-cross"
                    },
                    {
                        "type": "build",
                        "name": "cp0-cross-rel"
                    },
                    {
                        "type": "package",
                        "name": "cp0-cross-deb"
                    }
                ]
            }
        ]
    }
    ✓ • 0ms

## Activity

    $ rg -n 'zeroacid_keys|binding|subpage|canRepeat|hasModal|setAudioRecorder' third_party/miniacid/src/ui src/app src/view | head -100; cat src/view/screens/editor_screen.cpp; cat tests/compare-rates.sh
    src/view/widgets/navbar.cpp:10:#include "bindings.h"
    third_party/miniacid/src/ui/zero_keys.h:26:inline constexpr char previous_subpage = 'l';
    third_party/miniacid/src/ui/zero_keys.h:27:inline constexpr char next_subpage = 'm';
    third_party/miniacid/src/ui/zero_keys.h:28:inline constexpr char subpage_label[] = "ALT+L/M";
    src/view/widgets/titlebar.cpp:15:#include "bindings.h"
    third_party/miniacid/src/ui/ui_core.h:355:  virtual bool hasModalInput() const { return false; }
    third_party/miniacid/src/ui/miniacid_display.cpp:43:bool canRepeat(const UIEvent& event) {
    third_party/miniacid/src/ui/miniacid_display.cpp:163:void MiniAcidDisplay::setAudioRecorder(IAudioRecorder* recorder) {
    third_party/miniacid/src/ui/miniacid_display.cpp:363:        (key == zero_keys::previous_subpage || key == zero_keys::next_subpage)) {
    third_party/miniacid/src/ui/miniacid_display.cpp:365:      event.app_event_type = key == zero_keys::previous_subpage
    third_party/miniacid/src/ui/miniacid_display.cpp:565:      event.scancode != MINIACID_ESCAPE && pages_[page_index_]->hasModalInput()) {
    third_party/miniacid/src/ui/miniacid_display.cpp:568:  if (event.repeat && !canRepeat(event)) return true;
    third_party/miniacid/src/ui/help_dialog_frames.h:93:    drawHelpItem(gfx, layout.right_x, right_y, zero_keys::subpage_label, "Subpage", COLOR_LABEL);
    src/view/screens/base_screen.cpp:10:#include "bindings.h"
    third_party/miniacid/src/ui/pages/project_page.h:12:  bool hasModalInput() const override { return dialog_type_ != DialogType::None; }
    third_party/miniacid/src/ui/miniacid_display.h:18:  void setAudioRecorder(IAudioRecorder* recorder);
    // SPDX-License-Identifier: MIT
    #include "editor_screen.h"
    
    #include "theme.h"
    
    namespace screen {
    
    EditorScreen::EditorScreen(viewmodel::BaseViewModel& model, app::AssetManager& assets, bool reference_size)
        : BaseScreen(model, assets, false), reference_size_(reference_size) {
        init();
    }
    
    EditorScreen::~EditorScreen() {
        if (timer_) lv_timer_delete(timer_);
    }
    
    void EditorScreen::build_content(lv_obj_t* content) {
        const int width = reference_size_ ? 240 : view::kScreenWidth;
        const int height = reference_size_ ? 135 : view::kScreenHeight;
        gfx_ = std::make_unique<view::CanvasGfx>(content, width, height);
        editor_ = view_model().with_engine([&](MiniAcid& engine) {
            return std::make_unique<MiniAcidDisplay>(*gfx_, engine);
        });
        draw();
        timer_ = lv_timer_create([](lv_timer_t* timer) {
            static_cast<EditorScreen*>(lv_timer_get_user_data(timer))->draw();
        }, 33, this);
    }
    
    void EditorScreen::draw() {
        // Upstream pages read the engine directly, including their waveform and
        // automation pointers. Keep the entire frame on one side of a render block.
        view_model().with_engine([this](MiniAcid&) { editor_->update(); });
    }
    
    bool EditorScreen::handle_event(UIEvent event) {
        bool handled;
        const bool playing = view_model().with_engine([&](MiniAcid& engine) {
            editor_->dismissSplash();
            handled = editor_->handleEvent(event);
            return engine.isPlaying();
        });
        view_model().set_playing(playing);
        return handled;
    }
    
    } // namespace screen
    #!/usr/bin/env bash
    # SPDX-License-Identifier: MIT
    set -euo pipefail
    
    if [[ $# != 1 ]]; then
        echo 'Usage: bash tests/compare-rates.sh /path/to/miniacid-checkout' >&2
        exit 2
    fi
    
    repo="$(cd -- "$(dirname -- "$0")/.." && pwd)"
    revision=d6b8ab50c5b78802f62da29bd166fbd70e83a5a3
    scratch="$(mktemp -d)"
    trap 'rm -rf -- "$scratch"' EXIT
    mkdir "$scratch/upstream"
    git -C "$1" archive "$revision" src/dsp src/miniacid_config.h scenes.cpp scenes.h \
        json_evented.cpp json_evented.h scene_storage.h | tar -x -C "$scratch/upstream"
    
    compile() {
        local source="$1" target="$2"
        "${CXX:-c++}" -std=c++17 -O2 -I"$source" -I"$source/src/dsp" "$repo/tests/rate_probe.cpp" \
            "$source"/src/dsp/*.cpp "$source"/{scenes,json_evented}.cpp -o "$target"
    }
    
    compile "$scratch/upstream" "$scratch/reference"
    compile "$repo/third_party/miniacid" "$scratch/candidate"
    "$scratch/reference" --fixture "$scratch/fixed.adv"
    "$scratch/reference" "$scratch/fixed.adv" > "$scratch/reference.txt"
    "$scratch/candidate" "$scratch/fixed.adv" > "$scratch/candidate.txt"
    python3 - "$scratch/reference.txt" "$scratch/candidate.txt" <<'PY'
    import sys
    
    def read_metrics(path):
        with open(path) as data:
            return {key: float(value) for key, value in map(str.split, data)}
    
    reference, candidate = map(read_metrics, sys.argv[1:])
    tolerances = {
        "loop_s": 0.0003,
        "automation_first_s": 0.012,
        "automation_peak_s": 0.012,
        "automation_peak_hz": 1.0,
        "scene_rms": 0.12 * reference["scene_rms"],
        "kick_s": 0.002,
        "pitch_hz": 0.5,
        "slide_s": 0.004,
        "echo_s": 0.0001,
        "reflection_s": 0.0001,
    }
    
    print(f"{'metric':<22} {'upstream 22050':>16} {'ZeroAcid 44100':>16}")
    for metric, tolerance in tolerances.items():
        before, after = reference[metric], candidate[metric]
        print(f"{metric:<22} {before:>16.6f} {after:>16.6f}")
        assert before >= 0 and after >= 0 and abs(before - after) <= tolerance, metric
    assert candidate["loop_s"] == 2.0
    assert abs(candidate["pitch_hz"] - 220) < 0.5
    PY
    ✓ • 0ms

## Activity

    $ cat src/model/{pattern,base_model,wav_export}.cpp; rg -n 'loadScene|saveScene|init\(|::stop\(' third_party/miniacid/src/dsp/miniacid_engine.cpp third_party/miniacid/scenes.cpp
    // SPDX-License-Identifier: MIT
    #include "pattern.h"
    
    #include <cmath>
    
    namespace model {
    
    Pattern::Pattern(SceneStorage* storage) : engine_(SAMPLE_RATE, storage) {
        engine_.init();
    }
    
    void Pattern::start() {
        engine_.start();
    }
    
    void Pattern::stop() {
        engine_.stop();
    }
    
    void Pattern::render(int16_t* samples, size_t frames) {
        engine_.generateAudioBuffer(samples, frames);
    }
    
    bool Pattern::try_render(int16_t* samples, size_t frames) {
        std::unique_lock lock(mutex_, std::try_to_lock);
        if (!lock.owns_lock() || !engine_.isPlaying()) return false;
        engine_.generateAudioBuffer(samples, frames);
        return true;
    }
    
    unsigned Pattern::frames_per_loop() const {
        return static_cast<unsigned>(std::ceil(SEQ_STEPS * SAMPLE_RATE * 60.0 / (engine_.bpm() * 4.0)));
    }
    
    } // namespace model
    /*
     * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
     *
     * SPDX-License-Identifier: MIT
     */
    #include "base_model.h"
    
    namespace model {
    
    const char* BaseModel::app_title() const {
        return "ZeroAcid";
    }
    
    bool BaseModel::dark_mode() const {
        return dark_mode_;
    }
    
    void BaseModel::set_dark_mode(bool enabled) {
        dark_mode_ = enabled;
    }
    
    } // namespace model
    // SPDX-License-Identifier: MIT
    #include "wav_export.h"
    
    #include "pattern.h"
    
    #include <algorithm>
    #include <array>
    #include <fstream>
    
    namespace model {
    namespace {
    
    void write_le(std::ostream& stream, uint32_t value, unsigned bytes) {
        for (unsigned byte = 0; byte < bytes; ++byte) {
            stream.put(static_cast<char>((value >> (8 * byte)) & 0xff));
        }
    }
    
    } // namespace
    
    bool export_pattern_wav(const char* path) {
        Pattern pattern;
        constexpr unsigned channels = 1;
        constexpr unsigned bytes_per_sample = sizeof(int16_t);
        const uint32_t frames = pattern.frames_per_loop();
        const uint32_t data_bytes = frames * channels * bytes_per_sample;
        std::ofstream output(path, std::ios::binary);
        if (!output) return false;
    
        output.write("RIFF", 4);
        write_le(output, 36 + data_bytes, 4);
        output.write("WAVEfmt ", 8);
        write_le(output, 16, 4);
        write_le(output, 1, 2); // PCM
        write_le(output, channels, 2);
        write_le(output, SAMPLE_RATE, 4);
        write_le(output, SAMPLE_RATE * channels * bytes_per_sample, 4);
        write_le(output, channels * bytes_per_sample, 2);
        write_le(output, bytes_per_sample * 8, 2);
        output.write("data", 4);
        write_le(output, data_bytes, 4);
    
        std::array<int16_t, AUDIO_BUFFER_SAMPLES> block{};
        pattern.start();
        for (size_t remaining = frames; remaining && output;) {
            const auto count = std::min(remaining, block.size());
            pattern.render(block.data(), count);
            for (size_t index = 0; index < count; ++index) {
                write_le(output, static_cast<uint16_t>(block[index]), bytes_per_sample);
            }
            remaining -= count;
        }
        pattern.stop();
        output.close();
        return bool(output);
    }
    
    } // namespace model
    third_party/miniacid/scenes.cpp:1738:bool SceneManager::loadScene(const std::string& json) {
    third_party/miniacid/scenes.cpp:1744:  return loadSceneEventedWithReader(nextChar);
    third_party/miniacid/scenes.cpp:1747:bool SceneManager::loadSceneEventedWithReader(JsonVisitor::NextChar nextChar) {
    third_party/miniacid/scenes.cpp:1760:    SCENE_DEBUG_PRINTF("loadSceneEventedWithReader: parse=%s error=%s path=%s key='%s' stack=%d\n",
    third_party/miniacid/src/dsp/miniacid_engine.cpp:283:void MiniAcid::init() {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:311:  loadSceneFromStorage();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:387:void MiniAcid::stop() {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:398:  saveSceneToStorage();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1576:bool MiniAcid::loadSceneByName(const std::string& name) {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1586:    loaded = sceneStorage_->readScene(serialized) && sceneManager_.loadScene(serialized);
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1597:bool MiniAcid::saveSceneAs(const std::string& name) {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1600:  saveSceneToStorage();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1609:  saveSceneToStorage();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1613:void MiniAcid::loadSceneFromStorage() {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1624:void MiniAcid::saveSceneToStorage() {
    ✓ • 0ms

## Activity

    $ cd dist && sha256sum -c zeroacid_0.2.1_rev3_arm64.deb.sha256 && ar p zeroacid_0.2.1_rev3_arm64.deb control.tar.gz | tar -xzO ./control; ar p zeroacid_0.2.1_rev3_arm64.deb data.tar.gz | tar -tz | rg 'APPLaunch|usr/bin|\.service'; cat ../.local/miniacid/scene_storage_cardputer.h | tail -18
    zeroacid_0.2.1_rev3_arm64.deb: OK
    Architecture: arm64
    Depends: libc6, libstdc++6, libgcc-s1, libfreetype6, libpng16-16, libjpeg62-turbo, zlib1g, libpulse0
    Description: Miniacid pattern and song editor for CardputerZero
    Maintainer: Aaron Reichow <areichow@gmail.com>
    Package: zeroacid
    Priority: optional
    Section: utils
    Version: 0.2.1-rev3
    Installed-Size: 4244
    ./usr/bin/
    ./usr/bin/zeroacid
    ./usr/share/APPLaunch/
    ./usr/share/APPLaunch/applications/
    ./usr/share/APPLaunch/applications/zeroacid.desktop
    ./usr/share/APPLaunch/share/
    ./usr/share/APPLaunch/share/images/
    ./usr/share/APPLaunch/share/images/zeroacid.png
      std::string getCurrentSceneName() const override;
      bool setCurrentSceneName(const std::string& name) override;
    
    private:
      static constexpr const char* kDefaultSceneName = "miniacid_scene";
      static constexpr const char* kSceneNamePath = "/miniacid_scene_name.txt";
      static constexpr const char* kSceneExtension = ".json";
    
      std::string scenePathFor(const std::string& name) const;
      std::string currentScenePath() const;
      std::string normalizeSceneName(const std::string& name) const;
      void loadStoredSceneName();
      bool persistCurrentSceneName() const;
    
      bool isInitialized_;
      std::string currentSceneName_;
    
    };
    ✓ • 0ms

## Activity

    $ cmake --build --preset linux-x86-64-dbg; git ls-files third_party |wc -l; sed -n '130,165p' src/app/app.cpp; rg -n 'setCurrentSceneName|loadScene' third_party/miniacid/src/ui/pages/project_page.cpp
    [0/2] Re-checking globbed directories...
    ninja: no work to do.
    0
                case platform::kKeyPageUp: event.key = '['; break;
                case platform::kKeyPageDown: event.key = ']'; break;
                case LV_KEY_ENTER: event.key = '\n'; break;
                case LV_KEY_PREV: event.shift = true; [[fallthrough]];
                case LV_KEY_NEXT: event.key = '\t'; break;
                case LV_KEY_DEL:
                case LV_KEY_BACKSPACE: event.key = '\b'; break;
                default:
                    if (key.key >= 32 && key.key < 127) event.key = static_cast<char>(key.key);
                    break;
            }
    
            if (!event.key && event.scancode == MINIACID_NO_SCANCODE) return;
            editor_.handle_event(event);
            using Flush = model::SceneSession::Flush;
            switch (model_.flush_scenes()) {
                case Flush::Saved:
                    toast_.show("Scene saved", view::widgets::ToastTone::Success, 1400);
                    break;
                case Flush::Failed:
                    toast_.show("Save failed. Check data folder", view::widgets::ToastTone::Error, 4500);
                    break;
                default:
                    break;
            }
        }
    
        static void keyboard_listener(const platform::KeyboardEvent& key, void* user_data) {
            static_cast<ShortcutController*>(user_data)->handle_key(key);
        }
    
        viewmodel::BaseViewModel& model_;
        screen::EditorScreen& editor_;
        view::widgets::Toast toast_;
    };
    
    127:bool ProjectPage::loadSceneAtSelection() {
    133:    loaded = mini_acid_.loadSceneByName(name);
    225:      return loadSceneAtSelection();
    ✓ • 0ms

## Activity

    $ sed -n '1568,1645p' third_party/miniacid/src/dsp/miniacid_engine.cpp; sed -n '1740,1798p' third_party/miniacid/scenes.cpp; sed -n '118,170p' third_party/miniacid/src/ui/pages/project_page.cpp; sed -n '40,60p;556,628p' third_party/miniacid/src/ui/miniacid_display.cpp; cat src/viewmodel/base_viewmodel.cpp |head -115
        std::string current = sceneStorage_->getCurrentSceneName();
        if (!current.empty()) names.push_back(current);
      }
      std::sort(names.begin(), names.end());
      names.erase(std::unique(names.begin(), names.end()), names.end());
      return names;
    }
    
    bool MiniAcid::loadSceneByName(const std::string& name) {
      if (!sceneStorage_) return false;
      std::string previousName = sceneStorage_->getCurrentSceneName();
      if (!sceneStorage_->setCurrentSceneName(name)) return false;
    
      // try to load scene using file streaming
      bool loaded = sceneStorage_->readScene(sceneManager_);
      if (!loaded) {
        // fallback to string serialization method
        std::string serialized;
        loaded = sceneStorage_->readScene(serialized) && sceneManager_.loadScene(serialized);
      }
      if (!loaded) {
        sceneStorage_->setCurrentSceneName(previousName);
        return false;
      }
      upgradeAutomationOptionLanes();
      applySceneStateFromManager();
      return true;
    }
    
    bool MiniAcid::saveSceneAs(const std::string& name) {
      if (!sceneStorage_) return false;
      if (!sceneStorage_->setCurrentSceneName(name)) return false;
      saveSceneToStorage();
      return true;
    }
    
    bool MiniAcid::createNewSceneWithName(const std::string& name) {
      if (!sceneStorage_) return false;
      if (!sceneStorage_->setCurrentSceneName(name)) return false;
      sceneManager_.loadDefaultScene();
      applySceneStateFromManager();
      saveSceneToStorage();
      return true;
    }
    
    void MiniAcid::loadSceneFromStorage() {
      if (sceneStorage_) {
        if (sceneStorage_->readScene(sceneManager_)) {
          upgradeAutomationOptionLanes();
          return;
        }
      }
      sceneManager_.loadDefaultScene();
      upgradeAutomationOptionLanes();
    }
    
    void MiniAcid::saveSceneToStorage() {
      if (!sceneStorage_) return;
      syncSceneStateToManager();
      sceneStorage_->writeScene(sceneManager_);
    }
    
    void MiniAcid::upgradeAutomationOptionLanes() {
      Scene& scene = sceneManager_.currentScene();
      for (int bank = 0; bank < kBankCount; ++bank) {
        for (int patternIdx = 0; patternIdx < Bank<SynthPattern>::kPatterns; ++patternIdx) {
          upgradeAutomationOptionLanesForPattern(*this, scene.synthABanks[bank].patterns[patternIdx], 0);
          upgradeAutomationOptionLanesForPattern(*this, scene.synthBBanks[bank].patterns[patternIdx], 1);
        }
      }
    }
    
    void MiniAcid::applySceneStateFromManager() {
      setBpm(sceneManager_.getBpm());
      const std::string& drumEngineName = sceneManager_.getDrumEngineName();
      if (!drumEngineName.empty()) {
        setDrumEngine(drumEngineName);
      }
      JsonVisitor::NextChar nextChar = [&json, &idx]() -> int {
        if (idx >= json.size()) return -1;
        return static_cast<unsigned char>(json[idx++]);
      };
      return loadSceneEventedWithReader(nextChar);
    }
    
    bool SceneManager::loadSceneEventedWithReader(JsonVisitor::NextChar nextChar) {
      clearSceneData(scene_);
    
      struct NextCharStream {
        JsonVisitor::NextChar next;
        int read() { return next(); }
      };
    
      NextCharStream stream{std::move(nextChar)};
      JsonVisitor visitor;
      SceneJsonObserver observer(scene_, bpm_);
      bool parsed = visitor.parse(stream, observer);
      if (!parsed || observer.hadError()) {
        SCENE_DEBUG_PRINTF("loadSceneEventedWithReader: parse=%s error=%s path=%s key='%s' stack=%d\n",
                           parsed ? "true" : "false",
                           observer.hadError() ? "true" : "false",
                           observer.currentPathName(),
                           observer.lastKey().c_str(),
                           observer.stackSize());
        return false;
      }
    
      scene_.song = observer.song();
      drumPatternIndex_ = clampPatternIndex(observer.drumPatternIndex());
      synthPatternIndex_[0] = clampPatternIndex(observer.synthPatternIndex(0));
      synthPatternIndex_[1] = clampPatternIndex(observer.synthPatternIndex(1));
      drumBankIndex_ = clampIndex(observer.drumBankIndex(), kBankCount);
      synthBankIndex_[0] = clampIndex(observer.synthBankIndex(0), kBankCount);
      synthBankIndex_[1] = clampIndex(observer.synthBankIndex(1), kBankCount);
      if (!observer.hasSong()) {
        scene_.song.length = 1;
        scene_.song.positions[0].patterns[0] = songPatternFromBank(synthBankIndex_[0],
                                                                   synthPatternIndex_[0]);
        scene_.song.positions[0].patterns[1] = songPatternFromBank(synthBankIndex_[1],
                                                                   synthPatternIndex_[1]);
        scene_.song.positions[0].patterns[2] = songPatternFromBank(drumBankIndex_,
                                                                   drumPatternIndex_);
      }
      for (int i = 0; i < DrumPatternSet::kVoices; ++i) {
        drumMute_[i] = observer.drumMute(i);
      }
      synthMute_[0] = observer.synthMute(0);
      synthMute_[1] = observer.synthMute(1);
      synthDistortion_[0] = observer.synthDistortionEnabled(0);
      synthDistortion_[1] = observer.synthDistortionEnabled(1);
      synthDelay_[0] = observer.synthDelayEnabled(0);
      synthDelay_[1] = observer.synthDelayEnabled(1);
      setDrumDistortion(observer.drumDistortion());
      setDrumCompression(observer.drumCompression());
      setDrumVolume(observer.drumVolume());
      setDrumTransientAttack(observer.drumTransientAttack());
      setDrumTransientSustain(observer.drumTransientSustain());
      if (scroll_offset_ > selection_index_) scroll_offset_ = selection_index_;
      int maxScroll = maxIdx - visibleRows + 1;
      if (maxScroll < 0) maxScroll = 0;
      if (selection_index_ >= scroll_offset_ + visibleRows) {
        scroll_offset_ = selection_index_ - visibleRows + 1;
      }
      if (scroll_offset_ > maxScroll) scroll_offset_ = maxScroll;
    }
    
    bool ProjectPage::loadSceneAtSelection() {
      if (scenes_.empty()) return true;
      if (selection_index_ < 0 || selection_index_ >= static_cast<int>(scenes_.size())) return true;
      bool loaded = false;
      std::string name = scenes_[selection_index_];
      withAudioGuard([&]() {
        loaded = mini_acid_.loadSceneByName(name);
      });
      if (loaded) closeDialog();
      return true;
    }
    
    void ProjectPage::randomizeSaveName() {
      save_name_ = generateMemorableName();
    }
    
    bool ProjectPage::saveCurrentScene() {
      if (save_name_.empty()) randomizeSaveName();
      bool saved = false;
      std::string name = save_name_;
      withAudioGuard([&]() {
        saved = mini_acid_.saveSceneAs(name);
      });
      if (saved) {
        closeDialog();
        refreshScenes();
      }
      return true;
    }
    
    bool ProjectPage::createNewScene() {
      randomizeSaveName();
      bool created = false;
      std::string name = save_name_;
      withAudioGuard([&]() {
        created = mini_acid_.createNewSceneWithName(name);
      });
      if (created) {
        refreshScenes();
      }
      return true;
    }
    
    bool ProjectPage::handleSaveDialogInput(char key) {
      return static_cast<unsigned long>(elapsed.count());
    #endif
    }
    bool canRepeat(const UIEvent& event) {
      if (event.ctrl || event.meta) return false;
      if (event.scancode != MINIACID_NO_SCANCODE)
        return event.scancode != MINIACID_ESCAPE;
      if (event.alt)
        return event.key != 0 && std::strchr("dcfvDCFV", event.key) != nullptr;
    
      // Continuous adjustments and cell clearing may repeat. Transport, mutes,
      // pattern slots and other toggles remain one action per press.
      const auto key = std::tolower(static_cast<unsigned char>(event.key));
      return zero_keys::cutoff.direction(event.key) ||
             zero_keys::resonance.direction(event.key) ||
             zero_keys::envelope.direction(event.key) ||
             zero_keys::decay.direction(event.key) ||
             (key != 0 && std::strchr("bkl-=\b", key) != nullptr);
    }
    } // namespace
    
          break;
        }
      }
    
      return false;
    }
    
    bool MiniAcidDisplay::handleEvent(UIEvent event) {
      if (!help_dialog_visible_ && event.event_type == MINIACID_KEY_DOWN &&
          event.scancode != MINIACID_ESCAPE && pages_[page_index_]->hasModalInput()) {
        return pages_[page_index_]->handleEvent(event);
      }
      if (event.repeat && !canRepeat(event)) return true;
      translateToApplicationEvent(event);
    
      // handle any global application events first
      if (event.event_type == MINIACID_APPLICATION_EVENT) {
        switch (event.app_event_type) {
          case MINIACID_APP_EVENT_TOGGLE_SONG_MODE:
            mini_acid_.toggleSongMode();
            return true;
          case MINIACID_APP_EVENT_SAVE_SCENE:
            mini_acid_.saveSceneAs(mini_acid_.currentSceneName());
            return true;
          case MINIACID_APP_EVENT_START_RECORDING:
    #if defined(ARDUINO)
            Serial.println("Handling START_RECORDING event");
    #endif
            if (audio_recorder_ && !audio_recorder_->isRecording()) {
              if (audio_guard_) {
                audio_guard_([this]() {
                  if (audio_recorder_->start(static_cast<int>(mini_acid_.sampleRate()), 1)) {
    #if defined(ARDUINO)
                    Serial.println("Recording started successfully");
    #endif
                    // Recording started successfully
                  } else {
    #if defined(ARDUINO)
                    Serial.println("Failed to start recording");
    #endif
                  }
                });
              }
            }
            return true;
          case MINIACID_APP_EVENT_STOP_RECORDING:
    #if defined(ARDUINO)
            Serial.println("Handling STOP_RECORDING event");
    #endif
            if (audio_recorder_ && audio_recorder_->isRecording()) {
              if (audio_guard_) {
                audio_guard_([this]() {
                  audio_recorder_->stop();
    #if defined(ARDUINO)
                  Serial.println("Recording stopped");
    #endif
                });
              }
            }
            return true;
          default:
            break;
        }
      }
    
      // Handle mute button clicks (only mouse events, not keyboard)
      if (mute_buttons_initialized_ && event.event_type != MINIACID_KEY_DOWN) {
        if (mute_buttons_container_.handleEvent(event)) {
          return true;
        }
      }
    
      // Handle multipage indicator clicks (only mouse events, not keyboard)
    /*
     * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
     *
     * SPDX-License-Identifier: MIT
     */
    #include "base_viewmodel.h"
    
    namespace viewmodel {
    
    lv_subject_t* BaseViewModel::title_subject() {
        return title_subject_.native();
    }
    
    lv_subject_t* BaseViewModel::status_subject() {
        return status_subject_.native();
    }
    
    lv_subject_t* BaseViewModel::dark_mode_subject() {
        return dark_mode_subject_.native();
    }
    
    lv_subject_t* BaseViewModel::quit_requested_subject() {
        return quit_requested_subject_.native();
    }
    
    bool BaseViewModel::is_dark_mode() const {
        return model_.dark_mode();
    }
    
    void BaseViewModel::set_dark_mode(bool enabled) {
        model_.set_dark_mode(enabled);
        dark_mode_subject_.set(enabled);
    }
    
    void BaseViewModel::toggle_dark_mode() {
        set_dark_mode(!is_dark_mode());
    }
    
    void BaseViewModel::toggle_playback() {
        const bool playing = with_engine([](MiniAcid& engine) {
            if (engine.isPlaying()) engine.stop();
            else engine.start();
            return engine.isPlaying();
        });
        set_playing(playing);
    }
    
    void BaseViewModel::set_playing(bool playing) {
        playback_->set_playing(playing);
    }
    
    platform::PlaybackState BaseViewModel::refresh_playback_status() {
        const auto state = playback_->state();
        if (state == last_status_) return state;
    
        last_status_ = state;
        using platform::PlaybackState;
        switch (state) {
            case PlaybackState::Stopped: status_subject_.set("Stopped"); break;
            case PlaybackState::Opening: status_subject_.set("Opening audio..."); break;
            case PlaybackState::Playing: status_subject_.set("Playing"); break;
            case PlaybackState::Stopping: status_subject_.set("Stopping..."); break;
            case PlaybackState::Error:
                with_engine([](MiniAcid& engine) { if (engine.isPlaying()) engine.stop(); });
    #if USE_DESKTOP
                status_subject_.set("Audio unavailable. Check the default output, then press Space to retry.");
    #else
                status_subject_.set("Audio unavailable. Check the sound session (pactl info), then press Space to retry.");
    #endif
                break;
        }
        return state;
    }
    
    void BaseViewModel::request_quit() {
        quit_requested_subject_.set(true);
    }
    
    void BaseViewModel::shutdown_audio() {
        playback_.reset();
    }
    
    } // namespace viewmodel
    ✓ • 0ms

## Activity

    $ rg -n 'restore|reset|initDefault|SceneEventedLoader|scene_|automation' third_party/miniacid/scenes.cpp |tail -60; rg -n 'pending|::close|::stop|underrun|missing|record' src/platform/pattern_playback.cpp; command -v xvfb-run; command -v xdotool
    1199:    AutomationLane& lane = patternSet.automation[drumAutomationParam_];
    1329:  clearSongData(scene_.song);
    1330:  scene_.song.length = 1;
    1331:  scene_.song.positions[0].patterns[0] = 0;
    1332:  scene_.song.positions[0].patterns[1] = 0;
    1333:  scene_.song.positions[0].patterns[2] = 0;
    1337:      clearDrumPatternSet(scene_.drumBanks[b].patterns[i]);
    1340:      clearSynthPattern(scene_.synthABanks[b].patterns[i]);
    1341:      clearSynthPattern(scene_.synthBBanks[b].patterns[i]);
    1390:    scene_.synthABanks[0].patterns[0].steps[i].note = notes[i];
    1391:    scene_.synthABanks[0].patterns[0].steps[i].accent = accent[i];
    1392:    scene_.synthABanks[0].patterns[0].steps[i].slide = slide[i];
    1394:    scene_.synthBBanks[0].patterns[0].steps[i].note = notes2[i];
    1395:    scene_.synthBBanks[0].patterns[0].steps[i].accent = accent2[i];
    1396:    scene_.synthBBanks[0].patterns[0].steps[i].slide = slide2[i];
    1404:    scene_.drumBanks[0].patterns[0].voices[0].steps[i].hit = kick[i];
    1406:    scene_.drumBanks[0].patterns[0].voices[1].steps[i].hit = snare[i];
    1408:    scene_.drumBanks[0].patterns[0].voices[2].steps[i].hit = hatVal;
    1410:    scene_.drumBanks[0].patterns[0].voices[3].steps[i].hit = openHat[i];
    1412:    scene_.drumBanks[0].patterns[0].voices[4].steps[i].hit = midTom[i];
    1414:    scene_.drumBanks[0].patterns[0].voices[5].steps[i].hit = highTom[i];
    1416:    scene_.drumBanks[0].patterns[0].voices[6].steps[i].hit = rim[i];
    1418:    scene_.drumBanks[0].patterns[0].voices[7].steps[i].hit = clap[i];
    1419:    scene_.drumBanks[0].patterns[0].accents[i] =
    1424:Scene& SceneManager::currentScene() { return scene_; }
    1426:const Scene& SceneManager::currentScene() const { return scene_; }
    1430:  return scene_.drumBanks[bank].patterns[clampPatternIndex(drumPatternIndex_)];
    1435:  return scene_.drumBanks[bank].patterns[clampPatternIndex(drumPatternIndex_)];
    1443:    return scene_.synthABanks[bank].patterns[patternIndex];
    1445:  return scene_.synthBBanks[bank].patterns[patternIndex];
    1453:    return scene_.synthABanks[bank].patterns[patternIndex];
    1455:  return scene_.synthBBanks[bank].patterns[patternIndex];
    1463:    return scene_.synthABanks[bank].patterns[pat];
    1465:  return scene_.synthBBanks[bank].patterns[pat];
    1473:    return scene_.synthABanks[bank].patterns[pat];
    1475:  return scene_.synthBBanks[bank].patterns[pat];
    1481:  return scene_.drumBanks[bank].patterns[pat];
    1487:  return scene_.drumBanks[bank].patterns[pat];
    1624:const Song& SceneManager::song() const { return scene_.song; }
    1626:Song& SceneManager::editSong() { return scene_.song; }
    1635:  if (pos >= scene_.song.length) setSongLength(pos + 1);
    1636:  scene_.song.positions[pos].patterns[trackIdx] = static_cast<int8_t>(pat);
    1643:  scene_.song.positions[pos].patterns[trackIdx] = -1;
    1651:  if (position >= scene_.song.length) return -1;
    1652:  return clampSongPatternIndex(scene_.song.positions[position].patterns[trackIdx]);
    1657:  scene_.song.length = clamped;
    1658:  if (songPosition_ >= scene_.song.length) songPosition_ = scene_.song.length - 1;
    1664:  int len = scene_.song.length;
    1748:  clearSceneData(scene_);
    1757:  SceneJsonObserver observer(scene_, bpm_);
    1769:  scene_.song = observer.song();
    1777:    scene_.song.length = 1;
    1778:    scene_.song.positions[0].patterns[0] = songPatternFromBank(synthBankIndex_[0],
    1780:    scene_.song.positions[0].patterns[1] = songPatternFromBank(synthBankIndex_[1],
    1782:    scene_.song.positions[0].patterns[2] = songPatternFromBank(drumBankIndex_,
    1804:  setSongLength(scene_.song.length);
    1855:  for (int pos = scene_.song.length - 1; pos >= 0; --pos) {
    1858:      if (scene_.song.positions[pos].patterns[t] >= 0) {
    1869:  scene_.song.length = clampSongLength(newLength);
    1870:  if (songPosition_ >= scene_.song.length) songPosition_ = scene_.song.length - 1;
    51:        missing_frames_ += frames - count;
    56:    uint32_t missing_frames() const { return missing_frames_; }
    63:    uint32_t missing_frames_ = 0;
    240:        if (opened) std::fprintf(stderr, "Audio queue missed %u engine frames\n", queue.missing_frames());
    /sbin/xdotool
    ✓ • 0ms

## Activity

    $ cat third_party/miniacid/src/ui/zero_keys.h; sed -n '42,62p' third_party/miniacid/src/ui/miniacid_display.cpp; sed -n '1747,1770p' third_party/miniacid/scenes.cpp; sed -n '120,148p' third_party/miniacid/src/ui/pages/project_page.cpp; cat tests/rate_probe.cpp |head -70; rg -n 'automationPool|pool_|static.*pool' third_party/miniacid/{scenes.h,scenes.cpp} |head -40
    // SPDX-License-Identifier: MIT
    #pragma once
    
    #include <cctype>
    
    namespace zero_keys {
    
    struct Pair {
      char label[4];
      char increase_alias = 0;
    
      int direction(char key) const {
        const int upper = std::toupper(static_cast<unsigned char>(key));
        if (upper == label[0] || (increase_alias && upper == increase_alias)) return 1;
        return upper == label[2] ? -1 : 0;
      }
    };
    
    // The first key is physically above the second on the Zero.
    inline constexpr Pair cutoff{"D/Z", 'A'};
    inline constexpr Pair resonance{"F/X", 'S'};
    inline constexpr Pair envelope{"G/C"};
    inline constexpr Pair decay{"H/V"};
    inline constexpr Pair semitone = cutoff;
    inline constexpr Pair octave = resonance;
    inline constexpr char previous_subpage = 'l';
    inline constexpr char next_subpage = 'm';
    inline constexpr char subpage_label[] = "ALT+L/M";
    
    } // namespace zero_keys
    }
    bool canRepeat(const UIEvent& event) {
      if (event.ctrl || event.meta) return false;
      if (event.scancode != MINIACID_NO_SCANCODE)
        return event.scancode != MINIACID_ESCAPE;
      if (event.alt)
        return event.key != 0 && std::strchr("dcfvDCFV", event.key) != nullptr;
    
      // Continuous adjustments and cell clearing may repeat. Transport, mutes,
      // pattern slots and other toggles remain one action per press.
      const auto key = std::tolower(static_cast<unsigned char>(event.key));
      return zero_keys::cutoff.direction(event.key) ||
             zero_keys::resonance.direction(event.key) ||
             zero_keys::envelope.direction(event.key) ||
             zero_keys::decay.direction(event.key) ||
             (key != 0 && std::strchr("bkl-=\b", key) != nullptr);
    }
    } // namespace
    
    class PageHintNavigator : public Container {
     public:
    bool SceneManager::loadSceneEventedWithReader(JsonVisitor::NextChar nextChar) {
      clearSceneData(scene_);
    
      struct NextCharStream {
        JsonVisitor::NextChar next;
        int read() { return next(); }
      };
    
      NextCharStream stream{std::move(nextChar)};
      JsonVisitor visitor;
      SceneJsonObserver observer(scene_, bpm_);
      bool parsed = visitor.parse(stream, observer);
      if (!parsed || observer.hadError()) {
        SCENE_DEBUG_PRINTF("loadSceneEventedWithReader: parse=%s error=%s path=%s key='%s' stack=%d\n",
                           parsed ? "true" : "false",
                           observer.hadError() ? "true" : "false",
                           observer.currentPathName(),
                           observer.lastKey().c_str(),
                           observer.stackSize());
        return false;
      }
    
      scene_.song = observer.song();
      drumPatternIndex_ = clampPatternIndex(observer.drumPatternIndex());
      if (maxScroll < 0) maxScroll = 0;
      if (selection_index_ >= scroll_offset_ + visibleRows) {
        scroll_offset_ = selection_index_ - visibleRows + 1;
      }
      if (scroll_offset_ > maxScroll) scroll_offset_ = maxScroll;
    }
    
    bool ProjectPage::loadSceneAtSelection() {
      if (scenes_.empty()) return true;
      if (selection_index_ < 0 || selection_index_ >= static_cast<int>(scenes_.size())) return true;
      bool loaded = false;
      std::string name = scenes_[selection_index_];
      withAudioGuard([&]() {
        loaded = mini_acid_.loadSceneByName(name);
      });
      if (loaded) closeDialog();
      return true;
    }
    
    void ProjectPage::randomizeSaveName() {
      save_name_ = generateMemorableName();
    }
    
    bool ProjectPage::saveCurrentScene() {
      if (save_name_.empty()) randomizeSaveName();
      bool saved = false;
      std::string name = save_name_;
      withAudioGuard([&]() {
        saved = mini_acid_.saveSceneAs(name);
    // SPDX-License-Identifier: MIT
    #include "miniacid_engine.h"
    
    #include <cmath>
    #include <cstdio>
    #include <cstdlib>
    #include <fstream>
    #include <iterator>
    
    namespace {
    
    class FixtureStorage final : public SceneStorage {
    public:
        explicit FixtureStorage(const char* path) : path_(path) {}
    
        void initializeStorage() override {}
        bool readScene(std::string& out) override {
            std::ifstream file(path_);
            if (!file) return false;
            out.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
            return true;
        }
        bool readScene(SceneManager& manager) override {
            std::string json;
            if (!readScene(json) || !manager.loadScene(json)) {
                std::fprintf(stderr, "Could not load ADV fixture %s\n", path_);
                std::exit(1);
            }
            return true;
        }
        bool writeScene(const std::string&) override { return false; }
        bool writeScene(const SceneManager&) override { return false; }
        std::vector<std::string> getAvailableSceneNames() const override { return {}; }
        std::string getCurrentSceneName() const override { return {}; }
        bool setCurrentSceneName(const std::string&) override { return false; }
    
    private:
        const char* path_;
    };
    
    bool write_fixture(const char* path) {
        SceneManager scene;
        scene.loadDefaultScene();
        scene.setBpm(120);
        scene.setSynthDelayEnabled(0, true);
        scene.setSynthStep(0, 1, 60, true, false);
        scene.setDrumReverbMix(0.5f);
        scene.setDrumReverbDecay(0.6f);
        auto& lane = scene.editCurrentSynthPattern(0).automation[static_cast<int>(TB303ParamId::Cutoff)];
        if (!lane.ensureCapacity(3)) return false;
        lane.enabled = true;
        lane.nodeCount = 3;
        lane.nodes()[0] = {0, 24};
        lane.nodes()[1] = {8, 96};
        lane.nodes()[2] = {16, 24};
        std::ofstream file(path);
        file << scene.dumpCurrentScene();
        return bool(file);
    }
    
    void measure_scene(const char* path) {
        FixtureStorage storage(path);
        MiniAcid engine(SAMPLE_RATE, &storage);
        engine.init();
        engine.start();
        const auto cutoff = [&] { return engine.parameter303(TB303ParamId::Cutoff).value(); };
        float last_cutoff = cutoff();
        int step = -1;
        int peak_frame = -1;
        float peak_cutoff = 0;
    third_party/miniacid/scenes.cpp:140:AutomationNodePool& automationPool() {
    third_party/miniacid/scenes.cpp:141:  static AutomationNodePool pool;
    third_party/miniacid/scenes.cpp:260:  automationPool().release(*this);
    third_party/miniacid/scenes.cpp:312:  return automationPool().data() + start;
    third_party/miniacid/scenes.cpp:317:  return automationPool().data() + start;
    third_party/miniacid/scenes.cpp:321:  return automationPool().ensureCapacity(*this, needed);
    ✓ • 0ms

## Activity

    $ ar p dist/zeroacid_0.2.1_rev3_arm64.deb data.tar.gz |tar -xzO ./usr/bin/zeroacid |file -; rg -n 'SAMPLE_RATE|flush_scenes|pattern_|scene' src/viewmodel/base_viewmodel.h; cat src/app/desktop_virtual_keypad.cpp | sed -n '485,555p'
    /dev/stdin: ELF 64-bit LSB executable, ARM aarch64, version 1 (GNU/Linux), dynamically linked, interpreter /lib/ld-linux-aarch64.so.1, for GNU/Linux 3.7.0, not stripped
    10:#include "scene_session.h"
    11:#include "pattern_playback.h"
    30:        return pattern_.with_engine(action);
    37:    model::SceneSession::Flush flush_scenes() { return scenes_.flush(); }
    46:    model::SceneSession scenes_;
    47:    model::Pattern pattern_{&scenes_};
    48:    std::optional<platform::PatternPlayback> playback_{std::in_place, pattern_};
            case KeyKind::Character:
                break;
        }
    
        uint32_t output = static_cast<uint8_t>(key.base);
        if (fn_active_) {
            output = fn_key_for(key.base);
        }
        else if (mode_ == Mode::Sym) {
            output = static_cast<uint8_t>(key.sym);
        }
        else if (mode_ == Mode::Shift && key.base >= 'a' && key.base <= 'z') {
            output = static_cast<uint8_t>(key.base - 'a' + 'A');
        }
    
        if (output != 0) {
            emit_recognized(output);
        }
        else {
            LOG_WARN("desktop keypad: input={} mode={} fn={} ctrl={} alt={} -> unmapped",
                     key_kind_name(key),
                     mode_name(),
                     fn_active_,
                     ctrl_active_,
                     alt_active_);
        }
        clear_one_shot_modifiers();
    }
    
    void DesktopVirtualKeypad::emit_key(uint32_t key) {
        if (!indev_ || key == 0) {
            return;
        }
    
        if (activated_on_hold_) {
            held_key_ = key;
            held_shift_ = mode_ == Mode::Shift;
            held_ctrl_ = ctrl_active_;
            held_alt_ = alt_active_;
        }
        if (!platform::dispatch_keyboard({key, mode_ == Mode::Shift, ctrl_active_, alt_active_})) {
            emit_key_state(key, true);
            emit_key_state(key, false);
        }
    }
    
    void DesktopVirtualKeypad::emit_key_state(uint32_t key, bool pressed) {
        if (!indev_ || key == 0) {
            return;
        }
    
        pending_key_ = key;
        pending_pressed_ = pressed;
        lv_indev_read(indev_);
        if (!pressed) {
            pending_key_ = 0;
        }
    }
    
    void DesktopVirtualKeypad::set_mode(Mode mode) {
        mode_ = mode;
    }
    
    void DesktopVirtualKeypad::clear_one_shot_modifiers() {
        if (mode_ != Mode::Base) {
            mode_ = Mode::Base;
        }
        fn_active_ = false;
        ctrl_active_ = false;
        alt_active_ = false;
    }
    ✓ • 0ms

## Activity

    $ bash tests/compare-rates.sh .local/miniacid
    metric                   upstream 22050   ZeroAcid 44100
    loop_s                         1.999819         2.000000
    automation_first_s             0.000000         0.000000
    automation_peak_s              0.994558         0.994558
    automation_peak_hz           978.588320       978.588320
    scene_rms                   4120.821990      4130.820860
    kick_s                         0.663129         0.663129
    pitch_hz                     220.004989       220.004989
    slide_s                        0.105669         0.108073
    echo_s                         0.124989         0.124989
    reflection_s                   0.022766         0.022766
    ✓ • 13.31s

## Activity

    $ python3 - <<'PY'
        from pathlib import Path
        from tempfile import TemporaryDirectory
        import subprocess,os
        with TemporaryDirectory() as tmp:
         p=Path(tmp); src=p/'probe.cpp'
         src.write_text('''#include "scene_session.h"
        #include "miniacid_engine.h"
        #include <cstdio>
        int main(){
         model::SceneSession storage; MiniAcid engine(SAMPLE_RATE,&storage); engine.init();
         engine.setBpm(123); engine.saveSceneAs("good"); storage.flush();
         storage.setCurrentSceneName("bad"); storage.writeScene("{"); storage.flush();
         engine.loadSceneByName("good");
         auto note=engine.pattern303Notes(0)[0];
         bool ok=engine.loadSceneByName("bad");
         std::printf("accepted=%d name=%s before=%d after=%d\\n",ok,engine.currentSceneName().c_str(),int(note),int(engine.pattern303Notes(0)[0]));
        }'''.replace('pattern303Notes','pattern303Steps'))
         s=subprocess.run(['c++','-std=c++17','-Isrc/model','-Ithird_party/miniacid','-Ithird_party/miniacid/src/dsp',str(src),'src/model/scene_session.cpp','build/linux-x86-64/Debug/libminiacid_engine.a','-o',str(p/'probe')],capture_output=True,text=True)
         if s.returncode: print(s.stderr)
         else: subprocess.run([p/'probe'],env={**os.environ,'XDG_DATA_HOME':tmp})
        PY
        rg -n 'pattern303.*\(' third_party/miniacid/src/dsp/miniacid_engine.h |head -12
    accepted=0 name=good before=48 after=-1
    117:  const int8_t* pattern303Steps(int voiceIndex = 0) const;
    118:  const bool* pattern303AccentSteps(int voiceIndex = 0) const;
    119:  const bool* pattern303SlideSteps(int voiceIndex = 0) const;
    ✓ • 1.51s

## Activity

    Viewed image /home/rev/dev/zeroacid/screenshot/zeroacid-song-rev3.png

## Activity

    Viewed image /home/rev/dev/zeroacid/screenshot/zeroacid-drums-rev3.png

## Activity

    Viewed image /home/rev/dev/zeroacid/screenshot/zeroacid-bass-rev3.png

## Activity

    $ rg -n '\.adv|\.json|kSceneExtension' .local/miniacid/scene_storage_cardputer.cpp; cat cmake/cm0-package.cmake |rg 'REVISION|GLOB'; cat deploy.sh |tail -30; rg -n 'audio_guard_|Ctrl\+|ctrl|key == .j' third_party/miniacid/src/ui/miniacid_display.cpp |tail -27; rg -n 'record|CTRL' third_party/miniacid/src/ui/help_dialog_frames.h|head -25
    43:  if (endsWith(cleaned, kSceneExtension)) {
    44:    cleaned.resize(cleaned.size() - std::strlen(kSceneExtension));
    53:  path += kSceneExtension;
    230:      if (endsWith(fileName, kSceneExtension)) {
    231:        fileName.resize(fileName.size() - std::strlen(kSceneExtension));
    set(APP_DEBIAN_REVISION "rev3" CACHE STRING "Debian package revision/vendor suffix")
    set(CPACK_PACKAGE_FILE_NAME "${PROJECT_NAME}_${PROJECT_VERSION}_${APP_DEBIAN_REVISION}_${APP_DEBIAN_ARCHITECTURE}")
    set(CPACK_DEBIAN_PACKAGE_RELEASE "${APP_DEBIAN_REVISION}")
      printf '\n==> %s\n' "$*"
    }
    
    log "Workflow: cmake --workflow --preset ${WORKFLOW_PRESET}"
    cmake --workflow --preset "${WORKFLOW_PRESET}"
    
    shopt -s nullglob
    packages=( ${PACKAGE_GLOB} )
    shopt -u nullglob
    
    if (( ${#packages[@]} == 0 )); then
      printf 'No package matched: %s\n' "${PACKAGE_GLOB}" >&2
      exit 1
    fi
    
    latest_package="$(ls -t "${packages[@]}" | head -n 1)"
    
    if [[ -z "${REMOTE_USER}" || -z "${REMOTE_HOST}" ]]; then
      printf 'Package ready: %s\n' "${latest_package}" >&2
      printf 'Set REMOTE_USER and REMOTE_HOST to deploy, for example:\n' >&2
      printf '  REMOTE_USER=pi REMOTE_HOST=192.168.1.10 ./deploy.sh\n' >&2
      exit 1
    fi
    
    remote_target="${REMOTE_USER}@${REMOTE_HOST}:${REMOTE_DIR}"
    
    log "Deploy: scp ${latest_package} ${remote_target}"
    scp "${latest_package}" "${remote_target}"
    
    log "Done: ${latest_package} -> ${remote_target}"
    132:  pages_.push_back(std::make_unique<PatternEditPage>(gfx_, mini_acid_, audio_guard_, 0));
    133:  pages_.push_back(std::make_unique<Synth303ParamsPage>(gfx_, mini_acid_, audio_guard_, 1));
    134:  pages_.push_back(std::make_unique<PatternEditPage>(gfx_, mini_acid_, audio_guard_, 1));
    135:  pages_.push_back(std::make_unique<DrumSequencerPage>(gfx_, mini_acid_, audio_guard_));
    136:  pages_.push_back(std::make_unique<SongPage>(gfx_, mini_acid_, audio_guard_));
    137:  pages_.push_back(std::make_unique<ProjectPage>(gfx_, mini_acid_, audio_guard_));
    138:  pages_.push_back(std::make_unique<WaveformPage>(gfx_, mini_acid_, audio_guard_));
    160:  audio_guard_ = std::move(guard);
    362:    if (event.alt && !event.ctrl && !event.meta &&
    369:    if ((event.ctrl || event.meta) && event.scancode == MINIACID_DOWN) {
    373:    } else if ((event.ctrl || event.meta) && event.scancode == MINIACID_UP) {
    378:    if (key == 'c' && (event.ctrl || event.meta)) {
    382:    } else if (key == 'v' && (event.ctrl || event.meta)) {
    386:    } else if (key == 'x' && (event.ctrl || event.meta)) {
    390:    } else if (key == 'z' && (event.ctrl || event.meta)) {
    394:    } else if (key == 'p' && (event.ctrl || event.meta)) {
    398:    } else if (key == 's' && (event.ctrl || event.meta)) {
    402:    } else if (key == 'j' && (event.ctrl || event.meta)) {
    418:    if (audio_guard_) {
    419:      audio_guard_(fn);
    426:    if (event.ctrl || event.meta) {
    492:    if (lowerKey == 'k' && !(event.alt || event.ctrl || event.meta))
    498:    if (lowerKey == 'l' && !(event.alt || event.ctrl || event.meta))
    585:          if (audio_guard_) {
    586:            audio_guard_([this]() {
    606:          if (audio_guard_) {
    607:            audio_guard_([this]() {
    89:    drawHelpItem(gfx, layout.right_x, right_y, "CTRL+Q", "Exit", COLOR_LABEL);
    250:  drawHelpItem(gfx, layout.left_x, left_y, "CTRL+L", "toggle on selection", IGfxColor::Yellow());
    ✓ • 0ms

## Assistant

**Rev3 delivers the Zero keyboard and UI round. I’d give Imp one release-completion round, starting with a scene-loading bug that can erase edits.** The vertical knob bindings and `Alt+L/M` subpage controls are in the code. The rev3 screenshots show the new edit hints and playhead markers. The desktop build is current, the 44.1 kHz comparison tests pass, and I verified the rev3 package checksum, AArch64 executable, launcher entry, and icon. Physical keyboard feel, speaker playback, and return to Home still need a Zero test. [Key bindings](/home/rev/dev/zeroacid/third_party/miniacid/src/ui/zero_keys.h) · [Bass editor](/home/rev/dev/zeroacid/screenshot/zeroacid-bass-rev3.png) · [Drum editor](/home/rev/dev/zeroacid/screenshot/zeroacid-drums-rev3.png)

| Priority | Review finding |
|---|---|
| **1. A failed load damages the open scene** | I reproduced this with the built desktop engine and a temporary data directory. I loaded a good scene whose first bass note was MIDI `48`, then tried to load a file containing only `{`. Load returned `false` and the selected name stayed `good`, but the note became `-1` (a rest). The parser clears the active scene before it knows the input is valid. A later save or transport stop can write the damage back to the good file. [Scene parser](/home/rev/dev/zeroacid/third_party/miniacid/scenes.cpp:1747) · [Load failure path](/home/rev/dev/zeroacid/third_party/miniacid/src/dsp/miniacid_engine.cpp:1576) |
| **2. Copied ADV scenes are invisible** | The ADV writes `<name>.json`. Rev3 scans only for `<name>.adv`. Both contain JSON, but copying an original file into the documented scene directory leaves it out of Project → Load. [Zero storage](/home/rev/dev/zeroacid/src/model/scene_session.cpp:49) · [ADV storage](/home/rev/dev/zeroacid/.local/miniacid/scene_storage_cardputer.h) |
| **3. Live recording is still unfinished** | The CLI renders a default loop. The editor recognizes a recording command, but no recorder is attached, and its start/stop handlers also depend on an audio guard the Zero editor doesn’t install. Capturing a performance with live edits is still outstanding. [Editor setup](/home/rev/dev/zeroacid/src/view/screens/editor_screen.cpp:18) · [Recording handler](/home/rev/dev/zeroacid/third_party/miniacid/src/ui/miniacid_display.cpp:585) |
| **4. Release handoff is one revision behind** | Rev3 is in `dist/`, while `dist/direct-download/` still contains rev2. The new engine, editor, and other required sources are also untracked. The current checkout can produce a package, but a checkout of the current commit cannot reproduce it. |

### Prompt for Imp

> Finish ZeroAcid from the current rev3 working tree. Preserve the Zero keymap, editor layout, and 44.1 kHz sound. Work in the following order.
>
> **1. Fix scene-loading data loss first.** Reproduce this through the actual scene-loading path: open a known-good scene with a populated bass step, try to load a truncated scene containing `{`, then inspect the original step. Rev3 returns failure but clears the note. Make a failed load preserve the complete active scene, current name, tempo, automation, and on-disk files. Show a visible load error. Also handle a corrupt *remembered* scene at startup so playing and stopping the fallback pattern cannot overwrite the corrupt original. Account for the shared automation-node pool when choosing how to stage or roll back a load. Add a regression that compares the good scene before the failure, after the failure, and after save/relaunch.
>
> **2. Support real ADV imports and existing rev3 saves.** Make original `.json` scenes discoverable alongside rev3 `.adv` files. Use a documented, deterministic rule when both extensions have the same basename. Preserve both files during discovery. Test an original ADV-format `.json`, a rev3 `.adv`, a name collision, malformed input, and a failed write followed by retry. Confirm that Project → Load, Save As, Ctrl+S, and relaunch all agree about the selected scene.
>
> **3. Finish live master recording.** Implement a discoverable `Ctrl+R` toggle and use the existing recording indicator. Capture the same 44,100 Hz, signed 16-bit mono mix the player is performing, including live edits, mutes, and effects. Use a bounded queue and writer thread. Keep file access and writer waits outside the audio callback and engine lock. Finalize on recording stop, transport stop, and normal quit. Use collision-safe filenames in a documented per-user recordings directory and surface disk or queue failures. Verify the WAV header, duration, and audible effect of a mid-recording mute. Preserve the existing CLI export.
>
> **4. Deliver a reproducible rev4 candidate.** Fix the duplicated keyboard-table header in the README and document scene import, recording, file locations, and upgrade from rev3. Include all required port sources and notices in a clean, buildable source snapshot. Leave the unrelated local session transcript out. Build from that snapshot without `.local/miniacid` as a dependency, rerun the rate comparison against the pinned reference separately, and put the new arm64 `.deb` and matching SHA-256 together in `dist/direct-download/`.
>
> Report host tests, package inspection, and physical-device results separately. The device acceptance run is: upgrade with a rev3 scene present, launch from Home, open that scene, edit a bass step, record while muting drums, stop, save, exit, and relaunch. Check the restored edit, playable WAV, audible continuity, and underrun count. If hardware is unavailable, deliver the candidate and that short test procedure for me to run.

## User

I've added another repo to .local - ~/dev/zeroacid/.local/ajrAcid/ - this is a fork I made of miniAcid that has improved and additional oscilators and drum sounds, added before miniAcid created the pluggable drum modules and filters. Give me a prompt for Imp that integrates the changes from ajrAcid, porting over the improved osc and filters, creating drum options in the pluggable drum system for the changed drum engines in ajrAcid. Give me a prompt for Imp to do this work.

## Assistant

I’ll compare ajrAcid with the engine ZeroAcid actually ships, so Imp’s prompt can name the sounds to port, where they fit, and how to check them.

## Activity

    $ rg -n 'enum class|setDrumEngine|setFilter|oscillator|filterType|EngineName|drumEngineNames' third_party/miniacid/src/dsp/{mini_tb303.h,filter.h,miniacid_engine.h,miniacid_engine.cpp,mini_drumvoices.h} |head -130
    third_party/miniacid/src/dsp/mini_drumvoices.h:8:enum class DrumParamId : uint8_t {
    third_party/miniacid/src/dsp/miniacid_engine.h:58:enum class MiniAcidParamId : uint8_t {
    third_party/miniacid/src/dsp/miniacid_engine.h:156:  void setDrumEngine(const std::string& engineName);
    third_party/miniacid/src/dsp/miniacid_engine.h:157:  std::string currentDrumEngineName() const;
    third_party/miniacid/src/dsp/miniacid_engine.h:202:  enum class DrumEngineType : uint8_t {
    third_party/miniacid/src/dsp/miniacid_engine.h:265:  std::string drumEngineName_;
    third_party/miniacid/src/dsp/miniacid_engine.cpp:236:    drumEngineName_("808"),
    third_party/miniacid/src/dsp/miniacid_engine.cpp:726:void MiniAcid::setDrumEngine(const std::string& engineName) {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:729:    if (drumEngineName_ == "909") return;
    third_party/miniacid/src/dsp/miniacid_engine.cpp:731:    drumEngineName_ = "909";
    third_party/miniacid/src/dsp/miniacid_engine.cpp:733:    if (drumEngineName_ == "606") return;
    third_party/miniacid/src/dsp/miniacid_engine.cpp:735:    drumEngineName_ = "606";
    third_party/miniacid/src/dsp/miniacid_engine.cpp:737:    if (drumEngineName_ == "808") return;
    third_party/miniacid/src/dsp/miniacid_engine.cpp:739:    drumEngineName_ = "808";
    third_party/miniacid/src/dsp/miniacid_engine.cpp:746:    drumEngineName_.c_str());
    third_party/miniacid/src/dsp/miniacid_engine.cpp:785:std::string MiniAcid::currentDrumEngineName() const {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:786:  return drumEngineName_;
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1221:        if (drumEngineName_ != label) {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1222:          setDrumEngine(label);
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1456:      setDrumEngine(label);
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1487:      setDrumEngine(label);
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1636:  const std::string& drumEngineName = sceneManager_.getDrumEngineName();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1637:  if (!drumEngineName.empty()) {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1638:    setDrumEngine(drumEngineName);
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1694:  sceneManager_.setDrumEngineName(drumEngineName_);
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1726:  paramsA.oscType = voice303.oscillatorIndex();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1734:  paramsB.oscType = voice3032.oscillatorIndex();
    third_party/miniacid/src/dsp/mini_tb303.h:11:enum class TB303ParamId : uint8_t {
    third_party/miniacid/src/dsp/mini_tb303.h:35:  int oscillatorIndex() const;
    third_party/miniacid/src/dsp/mini_tb303.h:41:  float oscillatorSample();
    third_party/miniacid/src/dsp/mini_tb303.h:44:  void createFilter(int filterTypeIndex);
    ✓ • 0ms

## Activity

    $ ls -la .local/ajrAcid; rg --files .local/ajrAcid | rg -i 'dsp|drum|303|filter|osc|engine|readme|manual' |head -120; git -C .local/ajrAcid log -15 --oneline
    total 444
    drwxr-xr-x 1 rev rev    676 Dec  2 11:04 .
    drwxr-xr-x 1 rev rev     30 Dec  2 11:04 ..
    drwxr-xr-x 1 rev rev    122 Dec  2 11:04 .git
    -rw-r--r-- 1 rev rev 262978 Dec  2 11:04 ArduinoJson-v7.4.2.h
    -rw-r--r-- 1 rev rev   1058 Dec  2 11:04 LICENSE
    -rw-r--r-- 1 rev rev  18395 Dec  2 11:04 MANUAL.md
    -rw-r--r-- 1 rev rev   2792 Dec  2 11:04 README.md
    -rw-r--r-- 1 rev rev   4540 Dec  2 11:04 UNIT_8ENCODER.cpp
    -rw-r--r-- 1 rev rev   1320 Dec  2 11:04 UNIT_8ENCODER.h
    -rw-r--r-- 1 rev rev  12720 Dec  2 11:04 cardputer_display.cpp
    -rw-r--r-- 1 rev rev   2084 Dec  2 11:04 cardputer_display.h
    -rw-r--r-- 1 rev rev   3489 Dec  2 11:04 display.h
    drwxr-xr-x 1 rev rev     16 Dec  2 11:04 experiments
    drwxr-xr-x 1 rev rev     92 Dec  2 11:04 fonts
    -rw-r--r-- 1 rev rev   1082 Dec  2 11:04 gfx_font.h
    -rw-r--r-- 1 rev rev   6033 Dec  2 11:04 json_evented.cpp
    -rw-r--r-- 1 rev rev   1020 Dec  2 11:04 json_evented.h
    -rw-r--r-- 1 rev rev   7952 Dec  2 11:04 miniacid.ino
    -rw-r--r-- 1 rev rev   2933 Dec  2 11:04 miniacid_encoder8.cpp
    -rw-r--r-- 1 rev rev    654 Dec  2 11:04 miniacid_encoder8.h
    drwxr-xr-x 1 rev rev    236 Dec  2 11:04 platform_sdl
    -rw-r--r-- 1 rev rev   1114 Dec  2 11:04 scene_storage.h
    -rw-r--r-- 1 rev rev   7288 Dec  2 11:04 scene_storage_cardputer.cpp
    -rw-r--r-- 1 rev rev   1162 Dec  2 11:04 scene_storage_cardputer.h
    -rw-r--r-- 1 rev rev  53042 Dec  2 11:04 scenes.cpp
    -rw-r--r-- 1 rev rev  19887 Dec  2 11:04 scenes.h
    drwxr-xr-x 1 rev rev     20 Dec  2 11:04 src
    .local/ajrAcid/src/ui/pages/tb303_params_page.h
    .local/ajrAcid/src/ui/pages/tb303_params_page.cpp
    .local/ajrAcid/src/ui/pages/drum_sequencer_page.h
    .local/ajrAcid/src/ui/pages/drum_sequencer_page.cpp
    .local/ajrAcid/README.md
    .local/ajrAcid/MANUAL.md
    .local/ajrAcid/src/dsp/mini_drumvoices.h
    .local/ajrAcid/src/dsp/mini_drumvoices.cpp
    .local/ajrAcid/src/dsp/mini_tb303.cpp
    .local/ajrAcid/src/dsp/mini_dsp_params.h
    .local/ajrAcid/src/dsp/mini_tb303.h
    .local/ajrAcid/src/dsp/miniacid_engine.cpp
    .local/ajrAcid/src/dsp/miniacid_engine.h
    .local/ajrAcid/src/dsp/tube_distortion.cpp
    .local/ajrAcid/src/dsp/tube_distortion.h
    33c6bea Update README.md
    86269df fixed key bindings to fit with new 0.0.7 bindings. single quote - copy steps 0-7 to 8-15; G/B transpose up and down; H/N forward and backward pattern rotation
    f16475b d/c - transpose +1/-1; single quote - copy to second row; f/v - rotate pattern
    b4cff23 dev version
    df828ef update with actual avlue
    6dfb9d2 multipage and handling
    66b0194 pluggable drums
    485c729 implement drum accent
    2091b2e recording is now ctrl+j
    84eb013 integrate pagehint component
    6ef0405 pagehint as component
    d14b06e version
    371b356 v_0_0_6
    2209899 recorder
    3f49017 key repeat, focus rework, more oscs, help page refactor
    ✓ • 0ms

## Activity

    $ git status --short --branch |tail -50; rg --files third_party/miniacid/src/dsp; git -C .local/ajrAcid rev-parse HEAD; git -C .local/miniacid rev-parse HEAD; ls .local/ajrAcid/src; ls dist
     D src/app/screen_manager.h
     D src/app/screen_namager.cpp
     M src/config/lv_conf_desktop.h
     M src/main.cpp
     M src/model/base_model.cpp
     M src/model/base_model.h
     M src/platform/linux_input.cpp
     M src/platform/linux_input.h
     M src/platform/screenshot_service.cpp
     D src/view/screens/apple_screen.cpp
     D src/view/screens/apple_screen.h
     M src/view/screens/base_screen.cpp
     M src/view/screens/base_screen.h
     D src/view/screens/butter_screen.cpp
     D src/view/screens/butter_screen.h
     M src/view/widgets/help_popup.cpp
     M src/view/widgets/help_popup.h
     M src/view/widgets/navbar.cpp
     M src/view/widgets/navbar.h
     M src/viewmodel/base_viewmodel.cpp
     M src/viewmodel/base_viewmodel.h
     M vcpkg.json
    ?? assets/images/zeroacid.png
    ?? codex-session-01a23408-a919-72e3-8c9a-6b3a84026eb5.md
    ?? config/zeroacid.conf
    ?? screenshot/zeroacid-bass-editor.png
    ?? screenshot/zeroacid-bass-rev3.png
    ?? screenshot/zeroacid-drums-rev3.png
    ?? screenshot/zeroacid-playing-light.png
    ?? screenshot/zeroacid-song-editor.png
    ?? screenshot/zeroacid-song-rev3.png
    ?? screenshot/zeroacid-stopped-dark.png
    ?? src/model/data_home.h
    ?? src/model/pattern.cpp
    ?? src/model/pattern.h
    ?? src/model/scene_session.cpp
    ?? src/model/scene_session.h
    ?? src/model/wav_export.cpp
    ?? src/model/wav_export.h
    ?? src/model/wav_pcm.h
    ?? src/platform/master_recording.cpp
    ?? src/platform/master_recording.h
    ?? src/platform/pattern_playback.cpp
    ?? src/platform/pattern_playback.h
    ?? src/view/canvas_gfx.cpp
    ?? src/view/canvas_gfx.h
    ?? src/view/screens/editor_screen.cpp
    ?? src/view/screens/editor_screen.h
    ?? tests/
    ?? third_party/
    third_party/miniacid/src/dsp/rate_scaling.h
    third_party/miniacid/src/dsp/miniacid_engine.h
    third_party/miniacid/src/dsp/miniacid_engine.cpp
    third_party/miniacid/src/dsp/tube_distortion.h
    third_party/miniacid/src/dsp/tube_distortion.cpp
    third_party/miniacid/src/dsp/transient_shaper.h
    third_party/miniacid/src/dsp/transient_shaper.cpp
    third_party/miniacid/src/dsp/one_knob_compressor.h
    third_party/miniacid/src/dsp/one_knob_compressor.cpp
    third_party/miniacid/src/dsp/mini_tb303.h
    third_party/miniacid/src/dsp/mini_tb303.cpp
    third_party/miniacid/src/dsp/mini_dsp_params.h
    third_party/miniacid/src/dsp/mini_drumvoices.h
    third_party/miniacid/src/dsp/mini_drumvoices.cpp
    third_party/miniacid/src/dsp/filter.h
    third_party/miniacid/src/dsp/filter.cpp
    third_party/miniacid/src/dsp/drum_reverb.h
    third_party/miniacid/src/dsp/drum_reverb.cpp
    33c6beae9bd08056dec35d6fa6926f59e280d4b8
    d6b8ab50c5b78802f62da29bd166fbd70e83a5a3
    audio
    dsp
    ui
    _CPack_Packages
    direct-download
    zeroacid-default.wav
    zeroacid_0.2.1_rev1_arm64.deb
    zeroacid_0.2.1_rev2_arm64.deb
    zeroacid_0.2.1_rev3_arm64.deb
    zeroacid_0.2.1_rev3_arm64.deb.sha256
    ✓ • 0ms

## Activity

    $ rg -n 'Osc|Filter|case [0-9]:' third_party/miniacid/src/dsp/mini_tb303.cpp |head -100; ls .local/ajrAcid/.git/refs -R |head -100; git -C .local/ajrAcid log --all --format='%h %an %s' -65 |head -65
    8:const char* const kOscillatorOptions[] = {"saw", "sqr", "supr"};
    9:const char* const kFilterTypeOptions[] = {"lp", "bp", "hp"};
    16:    currentFilterTypeIndex(-1),
    19:  createFilter(0); // Default to lowpass
    26:  for (int i = 0; i < kSuperSawOscCount; ++i) {
    79:  static const float kSuperSawDetune[kSuperSawOscCount] = {
    91:  for (int i = 0; i < kSuperSawOscCount; ++i) {
    103:  // constexpr float kGain = 1.0f / (1.0f + TB303Voice::kSuperSawOscCount);
    104:  constexpr float kGain = 1.0f / (1.0f + TB303Voice::kSuperSawOscCount - 5);
    167:  if (id == TB303ParamId::FilterType) {
    168:    createFilter(params[static_cast<int>(id)].optionIndex());
    174:  if (id == TB303ParamId::FilterType) {
    175:    createFilter(params[static_cast<int>(id)].optionIndex());
    184:  return params[static_cast<int>(TB303ParamId::Oscillator)].optionIndex();
    192:  params[static_cast<int>(TB303ParamId::Oscillator)] = Parameter("osc", "", kOscillatorOptions, 3, 0);
    193:  params[static_cast<int>(TB303ParamId::FilterType)] = Parameter("flt", "", kFilterTypeOptions, 3, 0);
    197:void TB303Voice::createFilter(int filterTypeIndex) {
    202:  if (filter && desiredIndex == currentFilterTypeIndex) {
    206:  currentFilterTypeIndex = desiredIndex;
    208:    case 0: // lp
    209:      filter = std::make_unique<ChamberlinFilterLp>(sampleRate);
    211:    case 1: // bp
    212:      filter = std::make_unique<ChamberlinFilterBp>(sampleRate);
    214:    case 2: // hp
    215:      filter = std::make_unique<ChamberlinFilterHp>(sampleRate);
    218:      filter = std::make_unique<ChamberlinFilterLp>(sampleRate);
    .local/ajrAcid/.git/refs:
    heads
    remotes
    tags
    
    .local/ajrAcid/.git/refs/heads:
    ajracid-dev
    
    .local/ajrAcid/.git/refs/remotes:
    origin
    
    .local/ajrAcid/.git/refs/remotes/origin:
    HEAD
    
    .local/ajrAcid/.git/refs/tags:
    862a2cb Aaron Reichow added undo/redo on j/m for 303 seq
    f437a5a Aaron Reichow got rid of tab for swing, sending reset swing to 0 to p
    33c6bea Aaron Reichow Update README.md
    8253209 Aaron Reichow added new waveforms - analog saw (dirty) and pwm square, ala juno-60
    b957936 Aaron Reichow Merge branch 'experiment/alt-engine' into experiment/swing-tempo - bringing latest changes from exp/alt-engine into this branch
    45362ae Aaron Reichow added +1.2 dB gain to juno osc - coming through quieter because of the two phased waves
    72bad9b Aaron Reichow swing - changed swing scale from 0-0.6 to a more understandable percentage base. 20-80 - copies range from the novation circuit. 50 = 50/50, 25 = 25/75, 60=60/40
    8bcfbb3 Aaron Reichow experiment - adding swing and swing control. modified miniacid.ino to use i/o and tab as controls - put them on whatever keys you want, just for example. all other changes to implement swing are in miniacid_engine.cpp and miniacid_engine.h
    1ba57cb Aaron Reichow experimental - added polyBLEP to juno saw to prevent aliases at higher freqs
    622a1ef Aaron Reichow added juno osc - still using new filter
    35a34b5 Aaron Reichow experiment - tweaking 303 sound
    86269df Aaron Reichow fixed key bindings to fit with new 0.0.7 bindings. single quote - copy steps 0-7 to 8-15; G/B transpose up and down; H/N forward and backward pattern rotation
    f16475b Aaron Reichow d/c - transpose +1/-1; single quote - copy to second row; f/v - rotate pattern
    b4cff23 Hector Urtubia dev version
    df828ef Hector Urtubia update with actual avlue
    6dfb9d2 Hector Urtubia multipage and handling
    66b0194 Hector Urtubia pluggable drums
    485c729 Hector Urtubia implement drum accent
    2091b2e Hector Urtubia recording is now ctrl+j
    84eb013 Hector Urtubia integrate pagehint component
    6ef0405 Hector Urtubia pagehint as component
    d14b06e Hector Urtubia version
    371b356 Hector Urtubia v_0_0_6
    2209899 Hector Urtubia recorder
    3f49017 Hector Urtubia key repeat, focus rework, more oscs, help page refactor
    317ed8f Hector Urtubia more oscs
    397bd2b Hector Urtubia refactor
    e5a67a9 Hector Urtubia songmode + encoder8
    396973e Hector Urtubia more saving
    013c65e Hector Urtubia update readme
    99306b4 Hector Urtubia add seq edit and saving
    52e0908 Hector Urtubia add license
    78c1c3b Hector Urtubia fix key labels
    139cf4d Hector Urtubia small layout tweak
    713d7cf Hector Urtubia swap page change keys
    6ec791c Hector Urtubia slower default bpm
    ef0dcf6 Hector Urtubia initial release
    ✓ • 0ms

## Activity

    $ cat .local/ajrAcid/README.md; git -C .local/ajrAcid branch -avv; git -C .local/ajrAcid tag |tail -35; git -C .local/ajrAcid log --all --oneline --regexp-ignore-case --grep='osc\|drum\|filter\|acid\|kick\|hat' |head -110
    # ajrAcid
    
    This is my fork of the venerable [MiniAcid](https://github.com/urtubia/miniacid) by urtubia. I'm not sure what will be incoroprated into MiniAcid. As long as I've got features that aren't yet available in the OG [MiniAcid](https://github.com/urtubia/miniacid), I'll provide a binary file for downloading and installing onto the CardPuter.
    
    One quality of life change between ajrAcid and [MiniAcid](https://github.com/urtubia/miniacid) is that when you enter a new note on a blank step on a synth pattern, it starts with the last note you entered. If you enter a new note on a blank step using S/X (octave +/-), it enters that note an octave up or down. My goal is making it as easy as possible to sequence your music quickly.
    
    Additional sequencing features:
    
    - G - transpose up half-step (shifts between drum voices on the drum seq)
    - B - transpose down half-step  (shifts between drum voices on the drum seq)
    - H - rotate pattern forward/right
    - N - rotate pattern backward/left
    - ' - duplicate steps 0–7 into 8–15
    
    Swing: Currently swing is mapped onto I/O and Tab - this is temporary. I hate accidentally hitting the randomize buttons, and the new undo doesn't work with undoing randomization yet.
    - Tab: Remove swing, reset to 50/50
    - I - decrease swing
    - O - Increase swing
    
    ## Download
    Looking for something to play with now?
    
    ajracid.20260116.bin - includes: improved filter with less resonance; new waveforms - Juno saw, Juno PWM square, dirty analog saw; new sequencing features (transpose, rotation, row dupe); swing (controlled with I/O/Tab)
    
    ## TODO
    - One of the features coming in [MiniAcid](https://github.com/urtubia/miniacid) is multiple options for drum character. 606, 808, and 909 characters are in the works. I'm planning to add my own drumkits using this new framework.
    - Drum parameters (decay)
    
    ----
    
    # MiniAcid
    
    MiniAcid is a tiny acid groovebox for the M5Stack Cardputer. It runs two squelchy TB-303 style voices plus a punchy TR-808 inspired drum section on the Cardputer's built-in keyboard and screen, so you can noodle basslines and beats anywhere.
    
    > Go play with it: https://miniacid.mrbook.org
    
    ## What it does
    - Two independent 303 voices with filter/env controls and optional tempo-synced delay
    - 16-step sequencers for both acid lines and drums, with quick randomize actions
    - Live mutes for every part (two synths + eight drum lanes)
    - Pattern and song arrangement system
    
    ## Using it
    
    On the M5Stack Cardputer:
    
    1) Flash `miniacid.ino` to your M5Stack Cardputer ADV (Arduino IDE)
    2) Use the keyboard shortcuts below to play, navigate pages, and tweak sounds.
    3) Jam, tweak synths, sequence, randomize, and mute on the fly
    
    On the web:
    1) Go to https://miniacid.mrbook.org
    
    For more detailed instructions, see the [Manual](MANUAL.md).
    
    * ajracid-dev                           33c6bea [origin/ajracid-dev] Update README.md
      remotes/origin/HEAD                   -> origin/ajracid-dev
      remotes/origin/ajracid-dev            33c6bea Update README.md
      remotes/origin/experiment/ajr-undo    862a2cb added undo/redo on j/m for 303 seq
      remotes/origin/experiment/alt-engine  45362ae added +1.2 dB gain to juno osc - coming through quieter because of the two phased waves
      remotes/origin/experiment/swing-tempo 862a2cb added undo/redo on j/m for 303 seq
      remotes/origin/main                   b4cff23 dev version
    ajracid-20260116
    45362ae added +1.2 dB gain to juno osc - coming through quieter because of the two phased waves
    8bcfbb3 experiment - adding swing and swing control. modified miniacid.ino to use i/o and tab as controls - put them on whatever keys you want, just for example. all other changes to implement swing are in miniacid_engine.cpp and miniacid_engine.h
    622a1ef added juno osc - still using new filter
    66b0194 pluggable drums
    485c729 implement drum accent
    3f49017 key repeat, focus rework, more oscs, help page refactor
    317ed8f more oscs
    ✓ • 0ms

## Activity

    $ rg --files .local/ajrAcid/experiments; diff -u .local/ajrAcid/src/dsp/mini_tb303.cpp third_party/miniacid/src/dsp/mini_tb303.cpp |head -200; rg -n 'class .*Drum|Osc|Filter' .local/ajrAcid/src/dsp/mini_drumvoices.h; git -C .local/ajrAcid remote -v
    .local/ajrAcid/experiments/Makefile
    --- .local/ajrAcid/src/dsp/mini_tb303.cpp    2026-12-02 11:04:46.467967869 -0600
    +++ third_party/miniacid/src/dsp/mini_tb303.cpp    2026-12-01 20:12:00.851422720 -0600
    @@ -1,56 +1,22 @@
     #include "mini_tb303.h"
    +#include "rate_scaling.h"
    
     #include <math.h>
     #include <stdlib.h>
    
     namespace {
    -const char* const kOscillatorOptions[] = {"saw", "sqr", "super"};
    +const char* const kOscillatorOptions[] = {"saw", "sqr", "supr"};
    +const char* const kFilterTypeOptions[] = {"lp", "bp", "hp"};
     } // namespace
    
    -ChamberlinFilter::ChamberlinFilter(float sampleRate) : _lp(0.0f), _bp(0.0f), _sampleRate(sampleRate) {
    -  if (_sampleRate <= 0.0f) _sampleRate = 44100.0f;
    -}
    -
    -void ChamberlinFilter::reset() {
    -  _lp = 0.0f;
    -  _bp = 0.0f;
    -}
    -
    -void ChamberlinFilter::setSampleRate(float sr) {
    -  if (sr <= 0.0f) sr = 44100.0f;
    -  _sampleRate = sr;
    -}
    -
    -float ChamberlinFilter::process(float input, float cutoffHz, float resonance) {
    -  float f = 2.0f * sinf(3.14159265f * cutoffHz / _sampleRate);
    -  if (!isfinite(f))
    -    f = 0.0f;
    -  float q = 1.0f / (1.0f + resonance * 4.0f);
    -  if (q < 0.06f)
    -    q = 0.06f;
    -
    -  float hp = input - _lp - q * _bp;
    -  _bp += f * hp;
    -  _lp += f * _bp;
    -
    -  _bp = tanhf(_bp * 1.3f);
    -
    -  // Keep states bounded to avoid numeric blowups
    -  const float kStateLimit = 50.0f;
    -  if (_lp > kStateLimit) _lp = kStateLimit;
    -  if (_lp < -kStateLimit) _lp = -kStateLimit;
    -  if (_bp > kStateLimit) _bp = kStateLimit;
    -  if (_bp < -kStateLimit) _bp = -kStateLimit;
    -
    -  return _lp;
    -}
    -
     TB303Voice::TB303Voice(float sampleRate)
       : sampleRate(sampleRate),
         invSampleRate(0.0f),
         nyquist(0.0f),
    -    filter(sampleRate) {
    +    currentFilterTypeIndex(-1),
    +    filter(nullptr) {
       setSampleRate(sampleRate);
    +  createFilter(0); // Default to lowpass
       reset();
     }
    
    @@ -63,12 +29,13 @@
       }
       freq = 110.0f;
       targetFreq = 110.0f;
    -  slideSpeed = 0.001f;
       env = 0.0f;
       gate = false;
       slide = false;
       amp = 0.3f;
    -  filter.reset();
    +  if (filter) {
    +    filter->reset();
    +  }
     }
    
     void TB303Voice::setSampleRate(float sampleRateHz) {
    @@ -76,7 +43,10 @@
       sampleRate = sampleRateHz;
       invSampleRate = 1.0f / sampleRate;
       nyquist = sampleRate * 0.5f;
    -  filter.setSampleRate(sampleRate);
    +  slideSpeed = scaleSmoothing(0.001f, sampleRate);
    +  if (filter) {
    +    filter->setSampleRate(sampleRate);
    +  }
     }
    
     void TB303Voice::startNote(float freqHz, bool accent, bool slideFlag) {
    @@ -131,7 +101,7 @@
       }
    
       // constexpr float kGain = 1.0f / (1.0f + TB303Voice::kSuperSawOscCount);
    -  constexpr float kGain = 1.0f / (TB303Voice::kSuperSawOscCount - 5);
    +  constexpr float kGain = 1.0f / (1.0f + TB303Voice::kSuperSawOscCount - 5);
       return sum * kGain;
     }
    
    @@ -173,7 +143,7 @@
         cutoffHz = maxCutoff;
    
    
    -  return filter.process(input, cutoffHz, parameterValue(TB303ParamId::Resonance));
    +  return filter->process(input, cutoffHz, parameterValue(TB303ParamId::Resonance));
     }
    
     float TB303Voice::process() {
    @@ -184,7 +154,8 @@
       float osc = oscillatorSample();
       float out = svfProcess(osc);
    
    -  return out * amp;
    +  float volume = parameterValue(TB303ParamId::MainVolume);
    +  return out * amp * volume;
     }
    
     const Parameter& TB303Voice::parameter(TB303ParamId id) const {
    @@ -193,10 +164,16 @@
    
     void TB303Voice::setParameter(TB303ParamId id, float value) {
       params[static_cast<int>(id)].setValue(value);
    +  if (id == TB303ParamId::FilterType) {
    +    createFilter(params[static_cast<int>(id)].optionIndex());
    +  }
     }
    
     void TB303Voice::adjustParameter(TB303ParamId id, int steps) {
       params[static_cast<int>(id)].addSteps(steps);
    +  if (id == TB303ParamId::FilterType) {
    +    createFilter(params[static_cast<int>(id)].optionIndex());
    +  }
     }
    
     float TB303Voice::parameterValue(TB303ParamId id) const {
    @@ -213,5 +190,32 @@
       params[static_cast<int>(TB303ParamId::EnvAmount)] = Parameter("env", "Hz", 0.0f, 2000.0f, 400.0f, (2000.0f - 0.0f) / 128);
       params[static_cast<int>(TB303ParamId::EnvDecay)] = Parameter("dec", "ms", 20.0f, 2200.0f, 420.0f, (2200.0f - 20.0f) / 128);
       params[static_cast<int>(TB303ParamId::Oscillator)] = Parameter("osc", "", kOscillatorOptions, 3, 0);
    +  params[static_cast<int>(TB303ParamId::FilterType)] = Parameter("flt", "", kFilterTypeOptions, 3, 0);
       params[static_cast<int>(TB303ParamId::MainVolume)] = Parameter("vol", "", 0.0f, 1.0f, 0.8f, 1.0f / 128);
     }
    +
    +void TB303Voice::createFilter(int filterTypeIndex) {
    +  int desiredIndex = filterTypeIndex;
    +  if (desiredIndex < 0 || desiredIndex > 2) {
    +    desiredIndex = 0;
    +  }
    +  if (filter && desiredIndex == currentFilterTypeIndex) {
    +    return;
    +  }
    +
    +  currentFilterTypeIndex = desiredIndex;
    +  switch (desiredIndex) {
    +    case 0: // lp
    +      filter = std::make_unique<ChamberlinFilterLp>(sampleRate);
    +      break;
    +    case 1: // bp
    +      filter = std::make_unique<ChamberlinFilterBp>(sampleRate);
    +      break;
    +    case 2: // hp
    +      filter = std::make_unique<ChamberlinFilterHp>(sampleRate);
    +      break;
    +    default:
    +      filter = std::make_unique<ChamberlinFilterLp>(sampleRate);
    +      break;
    +  }
    +}
    8:enum class DrumParamId : uint8_t {
    13:class DrumSynthVoice {
    43:class TR808DrumSynthVoice : public DrumSynthVoice {
    97:  void updateClapFilters(float accentAmount);
    191:class TR909DrumSynthVoice : public DrumSynthVoice {
    245:  void updateClapFilter();
    339:class TR606DrumSynthVoice : public DrumSynthVoice {
    404:  void updateHatFilters(float accent);
    405:  void updateCymbalFilter(float accent, Biquad& filter);
    origin    https://github.com/areichow/ajrAcid/ (fetch)
    origin    https://github.com/areichow/ajrAcid/ (push)
    ✓ • 0ms

## Activity

    $ git -C .local/ajrAcid show ajracid-20260116:src/dsp/mini_tb303.cpp |head -245; git -C .local/ajrAcid diff b4cff23 ajracid-20260116 -- src/dsp/miniacid_engine.cpp | rg -i '^[-+].*(drum|kick|hat|snare|clap|mix|gain)'
    #include "mini_tb303.h"
    
    #include <math.h>
    #include <stdlib.h>
    
    namespace {
    const char* const kOscillatorOptions[] = {"saw", "sqr", "super", "juno", "analog", "pwm"};
    }
    
    ChamberlinFilter::ChamberlinFilter(float sampleRate) : _lp(0.0f), _bp(0.0f), _sampleRate(sampleRate) {
      if (_sampleRate <= 0.0f) _sampleRate = 44100.0f;
    }
    
    void ChamberlinFilter::reset() {
      _lp = 0.0f;
      _bp = 0.0f;
    }
    
    void ChamberlinFilter::setSampleRate(float sr) {
      if (sr <= 0.0f) sr = 44100.0f;
      _sampleRate = sr;
    }
    
    float ChamberlinFilter::process(float input, float cutoffHz, float resonance) {
      // tuning coefficient (chamberlin filter): f = 2*sin(pi*fc/fs); clamp to safe range
      float f = 2.0f * sinf(3.14159265f * cutoffHz / _sampleRate);
      if (!isfinite(f))
          f = 0.0f;
      if (f > 1.9f) f = 1.9f; // avoid extreme integrator gain
      if (f < 0.0f) f = 0.0f;
    
      // new resonance mapping: 0 -> essentially no resonance; 1 -> very resonant but bounded.
      // we map resonance onto a damping factor q in (0..1]. Larger q = more damping (less resonance)
      // using a curved response so the lower half of the knob covers gentle musical range
      float r = resonance;
      if (r < 0.0f) r = 0.0f;
      if (r > 0.995f) r = 0.995f; // keep some margin from self-oscillation
      float q = 1.0f - (r * 0.96f); // r=0 -> q≈1.0 (flat), r≈1 -> q≈0.04 (high resonance)
      if (q < 0.01f) q = 0.01f;
    
      float hp = input - _lp - q * _bp;
      _bp += f * hp;
      _lp += f * _bp;
    
      // more gentle saturation for less squelch - orig was 1.3; ajr v1 0.9
      _bp = tanhf(_bp * 1.1f);
      const float kStateLimit = 20.0f;
      if (_lp > kStateLimit) _lp = kStateLimit;
      if (_lp < -kStateLimit) _lp = -kStateLimit;
      if (_bp > kStateLimit) _bp = kStateLimit;
      if (_bp < -kStateLimit) _bp = -kStateLimit;
    
      // Output gain compensation: reduce level as resonance increases to avoid harshness
      // float gainComp = 1.0f - (resonance * 0.45f);
      // if (gainComp < 0.2f) gainComp = 0.2f;
      // return _lp * gainComp;
      return _lp;
    }
    
    TB303Voice::TB303Voice(float sampleRate)
      : sampleRate(sampleRate),
        invSampleRate(0.0f),
        nyquist(0.0f),
        filter(sampleRate) {
      setSampleRate(sampleRate);
      reset();
    }
    
    void TB303Voice::reset() {
      initParameters();
      phase = 0.0f;
      for (int i = 0; i < kSuperSawOscCount; ++i) {
        float seed = (static_cast<float>(i) + 1.0f) * 0.137f;
        superPhases[i] = seed - floorf(seed);
      }
      freq = 110.0f;
      targetFreq = 110.0f;
      slideSpeed = 0.001f;
      env = 0.0f;
      gate = false;
      slide = false;
      amp = 0.3f;
    
      junoPhaseA = 0.0f; // initialize Juno phases and slow modulation phase
      junoPhaseB = 0.5f; // offset for stereo-like feel
      junoModPhase = 0.0f;
      filter.reset();
    }
    
    void TB303Voice::setSampleRate(float sampleRateHz) {
      if (sampleRateHz <= 0.0f) sampleRateHz = 44100.0f;
      sampleRate = sampleRateHz;
      invSampleRate = 1.0f / sampleRate;
      nyquist = sampleRate * 0.5f;
      filter.setSampleRate(sampleRate);
    }
    
    void TB303Voice::startNote(float freqHz, bool accent, bool slideFlag) {
      slide = slideFlag;
    
      if (!slide) {
        freq = freqHz;
      }
      targetFreq = freqHz;
    
      gate = true;
      // smaller boost than before (was 2.0f vs 1.0f) to decrease squelch
      // orig:
      // env = accent ? 2.0f : 1.0f;
      // ajr orig -
      // env = accent ? 1.45f : 1.0f;
      // let's try a little more
      env = accent ? 1.7f : 1.0f;
    }
    
    void TB303Voice::release() { gate = false; }
    
    
    // polyblep helper: band-limit discontinuities for saw edges
    static inline float poly_blep(float t, float dt) {
        if (dt <= 0.0f) return 0.0f;
        if (t < dt) {
            float x = t / dt;
            return x + x - x * x - 1.0f;
        }
        if (t > 1.0f - dt) {
            float x = (t - 1.0f) / dt;
            return x * x + x + x + 1.0f;
        }
        return 0.0f;
    }
    float TB303Voice::oscSaw() {
      phase += freq * invSampleRate;
      if (phase >= 1.0f) {
        phase -= 1.0f;
      }
      return 2.0f * phase - 1.0f;
    }
    
    float TB303Voice::oscSquare(float saw) {
      return saw >= 0.0f ? 1.0f : -1.0f;
    }
    
    float TB303Voice::oscSuperSaw() {
      static const float kSuperSawDetune[kSuperSawOscCount] = {
        -0.019f, 0.019f, -0.012f, 0.012f, -0.0065f, 0.0065f
      };
    
      float basePhaseInc = freq * invSampleRate;
      phase += basePhaseInc;
      if (phase >= 1.0f) {
        phase -= 1.0f;
      }
    
      float sum = 2.0f * phase - 1.0f;
    
      for (int i = 0; i < kSuperSawOscCount; ++i) {
        float detunedFreq = freq * (1.0f + kSuperSawDetune[i]);
        float inc = detunedFreq * invSampleRate;
        superPhases[i] += inc;
        if (superPhases[i] >= 1.0f) {
          superPhases[i] -= floorf(superPhases[i]);
        } else if (superPhases[i] < 0.0f) {
          superPhases[i] += 1.0f;
        }
        sum += 2.0f * superPhases[i] - 1.0f;
      }
    
      // constexpr float kGain = 1.0f / (1.0f + TB303Voice::kSuperSawOscCount);
      constexpr float kGain = 1.0f / (TB303Voice::kSuperSawOscCount - 5);
      return sum * kGain;
    }
    
    // juno-style saw (two detuned saws with subtle low-rate modulation)
    float TB303Voice::oscJunoSaw() {
      float lfoHz = 0.6f;
      junoModPhase += lfoHz * invSampleRate;
      if (junoModPhase >= 1.0f) junoModPhase -= 1.0f;
      float lfo = sinf(2.0f * 3.14159265f * junoModPhase);
    
      float baseInc = freq * invSampleRate;
      phase += baseInc;
      if (phase >= 1.0f) phase -= 1.0f;
      float baseSaw = 2.0f * phase - 1.0f;
    
      // Subtle chorus-like detune around +/- ~0.4% with a tiny LFO sway
      float detA = 0.004f + 0.003f * lfo;     // +0.4% +/- 0.3%
      float detB = -0.004f + 0.003f * (-lfo); // -0.4% -/+ 0.3%
      float incA = freq * (1.0f + detA) * invSampleRate;
      float incB = freq * (1.0f + detB) * invSampleRate;
      junoPhaseA += incA;
      junoPhaseB += incB;
      if (junoPhaseA >= 1.0f) junoPhaseA -= floorf(junoPhaseA);
      if (junoPhaseB >= 1.0f) junoPhaseB -= floorf(junoPhaseB);
      float sawA = 2.0f * junoPhaseA - 1.0f;
      float sawB = 2.0f * junoPhaseB - 1.0f;
      float dtA = incA; if (dtA > 1.0f) dtA = 1.0f;
      float dtB = incB; if (dtB > 1.0f) dtB = 1.0f;
      sawA -= poly_blep(junoPhaseA, dtA);
      sawB -= poly_blep(junoPhaseB, dtB);
    
      float sum = baseSaw + sawA + sawB;
      return sum * (1.0f / 3.0f) * 1.3f;
    }
    
    
    float TB303Voice::oscAnalogSaw() {
        // very light drift & tilt for "analog" character (mono-friendly)
        // reuse junoModPhase as slow LFO; keep the engine diff minimal
        float lfoHz = 0.45f;
        junoModPhase += lfoHz * invSampleRate; if (junoModPhase >= 1.0f) junoModPhase -= 1.0f;
        float lfo = sinf(2.0f * 3.14159265f * junoModPhase);
    
        // small per-sample frequency flutter (subtle)
        float flutter = 1.0f + 0.00025f * lfo;
        float inc = freq * invSampleRate * flutter;
        phase += inc; if (phase >= 1.0f) phase -= 1.0f;
    
        // naive saw
        float x = 2.0f * phase - 1.0f;
        // gentle "tilt" for analog core curvature
        x += 0.10f * x * x;
    
        // polyblep to band-limit the edge at phase wrap
        float dt = inc; if (dt > 1.0f) dt = 1.0f;
        x -= poly_blep(phase, dt);
    
        // tiny extra warmth; keep conservative
        return x * 1.05f;
    }
    
    float TB303Voice::oscPWM() {
        // juno-like PWM: slow LFO modulates duty; band-limit both edges
        float lfoHz = 0.6f;
        junoModPhase += lfoHz * invSampleRate; if (junoModPhase >= 1.0f) junoModPhase -= 1.0f;
        float lfo = sinf(2.0f * 3.14159265f * junoModPhase);
    
        // 40–60% duty, softly animated
        float pwm = 0.5f + 0.10f * lfo;
    
        // advance base phase
        float inc = freq * invSampleRate;
        phase += inc; if (phase >= 1.0f) phase -= 1.0f;
        float dt = inc; if (dt > 1.0f) dt = 1.0f;
    
    ✗ (1) • 0ms

## Activity

    $ rg -n 'oscType|filterType|optionCount|upgradeAutomationOption|"808",|"909",' third_party/miniacid/{scenes.cpp,scenes.h,src/dsp/miniacid_engine.cpp,src/ui/pages/tb303_params_page.cpp} |tail -100; git -C .local/ajrAcid ls-tree -r --name-only ajracid-20260116 |rg -i 'experiment|drum|synth'
    third_party/miniacid/src/dsp/miniacid_engine.cpp:23:const char* const kDrumEngineOptions[] = {"808", "909", "606"};
    third_party/miniacid/src/dsp/miniacid_engine.cpp:68:  int count = param.optionCount();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:78:void upgradeAutomationOptionLanesForPattern(MiniAcid& engine, SynthPattern& pattern, int voiceIndex) {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:86:    int optionCount = param.optionCount();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:87:    if (optionCount <= 0) continue;
    third_party/miniacid/src/dsp/miniacid_engine.cpp:88:    if (optionCount > kAutomationMaxOptions) optionCount = kAutomationMaxOptions;
    third_party/miniacid/src/dsp/miniacid_engine.cpp:90:    for (int i = 0; i < optionCount; ++i) {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:93:    lane.setOptions(labels, optionCount);
    third_party/miniacid/src/dsp/miniacid_engine.cpp:96:    int maxIndex = optionCount > 1 ? optionCount - 1 : 0;
    third_party/miniacid/src/dsp/miniacid_engine.cpp:115:  if (src->optionCount > 0) {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:117:    int limit = src->optionCount;
    third_party/miniacid/src/dsp/miniacid_engine.cpp:723:  return {"808", "909", "606"};
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1145:      int options = param.optionCount();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1165:        int maxIndex = lane.optionCount > 1 ? lane.optionCount - 1 : 0;
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1190:      int options = param.optionCount();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1585:  upgradeAutomationOptionLanes();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1609:      upgradeAutomationOptionLanes();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1615:  upgradeAutomationOptionLanes();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1624:void MiniAcid::upgradeAutomationOptionLanes() {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1628:      upgradeAutomationOptionLanesForPattern(*this, scene.synthABanks[bank].patterns[patternIdx], 0);
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1629:      upgradeAutomationOptionLanesForPattern(*this, scene.synthBBanks[bank].patterns[patternIdx], 1);
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1670:  voice303.setParameter(TB303ParamId::Oscillator, static_cast<float>(paramsA.oscType));
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1676:  voice3032.setParameter(TB303ParamId::Oscillator, static_cast<float>(paramsB.oscType));
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1726:  paramsA.oscType = voice303.oscillatorIndex();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1734:  paramsB.oscType = voice3032.oscillatorIndex();
    third_party/miniacid/scenes.h:94:  uint8_t optionCount = 0;
    third_party/miniacid/scenes.h:158:  int oscType = 0;
    third_party/miniacid/scenes.h:604:        if (lane.optionCount > 0) {
    third_party/miniacid/scenes.h:606:          for (int i = 0; i < lane.optionCount; ++i) {
    third_party/miniacid/scenes.h:662:      if (lane.optionCount > 0) {
    third_party/miniacid/scenes.h:664:        for (int i = 0; i < lane.optionCount; ++i) {
    third_party/miniacid/scenes.h:797:    if (!writeLiteral(",\"oscType\":")) return false;
    third_party/miniacid/scenes.h:798:    if (!writeInt(synthParameters_[i].oscType)) return false;
    third_party/miniacid/scenes.cpp:224:bool AutomationLane::hasOptions() const { return optionCount > 0; }
    third_party/miniacid/scenes.cpp:231:      optionCount(other.optionCount),
    third_party/miniacid/scenes.cpp:247:  optionCount = other.optionCount;
    third_party/miniacid/scenes.cpp:271:  swap(optionCount, other.optionCount);
    third_party/miniacid/scenes.cpp:290:    if (optionCount <= 1) return 0;
    third_party/miniacid/scenes.cpp:291:    int maxValue = static_cast<int>(optionCount) - 1;
    third_party/miniacid/scenes.cpp:344:  optionCount = 0;
    third_party/miniacid/scenes.cpp:360:  optionCount = static_cast<uint8_t>(limit);
    third_party/miniacid/scenes.cpp:379:  if (optionCount < static_cast<uint8_t>(index + 1)) {
    third_party/miniacid/scenes.cpp:380:    optionCount = static_cast<uint8_t>(index + 1);
    third_party/miniacid/scenes.cpp:385:  if (index < 0 || index >= optionCount) return nullptr;
    third_party/miniacid/scenes.cpp:393:  if (optionCount <= 1) return 0;
    third_party/miniacid/scenes.cpp:394:  int maxValue = static_cast<int>(optionCount) - 1;
    third_party/miniacid/scenes.cpp:670:          int maxY = lane.optionCount > 0 ? lane.optionCount - 1 : 255;
    third_party/miniacid/scenes.cpp:688:          int maxY = lane.optionCount > 0 ? lane.optionCount - 1 : 255;
    third_party/miniacid/scenes.cpp:776:          int maxY = lane.optionCount > 0 ? lane.optionCount - 1 : 0;
    third_party/miniacid/scenes.cpp:795:          int maxY = lane.optionCount > 0 ? lane.optionCount - 1 : 0;
    third_party/miniacid/scenes.cpp:964:    } else if (lastKey_ == "oscType") {
    third_party/miniacid/scenes.cpp:965:      synthParameters_[synthIdx].oscType = static_cast<int>(value);
    experiments/Makefile
    src/dsp/mini_drumvoices.cpp
    src/dsp/mini_drumvoices.h
    src/ui/pages/drum_sequencer_page.cpp
    src/ui/pages/drum_sequencer_page.h
    ✓ • 0ms

## Activity

    $ git -C .local/ajrAcid rev-parse 'ajracid-20260116^{}'; git -C .local/ajrAcid diff --stat b4cff23 origin/experiment/ajr-undo -- src/dsp; git -C .local/ajrAcid log --all --oneline -- src/dsp/mini_drumvoices.cpp; git -C .local/ajrAcid log --all --oneline -- '*drum*' |head -50; git -C .local/ajrAcid diff --stat b4cff23 ajracid-20260116; git -C .local/ajrAcid status --short
    8253209182c2db620ce703db85b43b6c21fe6a33
     src/dsp/mini_tb303.cpp      | 166 +++++++++++++++++++++++++++++++++++++++-----
     src/dsp/mini_tb303.h        |   6 ++
     src/dsp/miniacid_engine.cpp |  40 ++++++++++-
     src/dsp/miniacid_engine.h   |   8 +++
     4 files changed, 201 insertions(+), 19 deletions(-)
    66b0194 pluggable drums
    485c729 implement drum accent
    397bd2b refactor
    86269df fixed key bindings to fit with new 0.0.7 bindings. single quote - copy steps 0-7 to 8-15; G/B transpose up and down; H/N forward and backward pattern rotation
    df828ef update with actual avlue
    6dfb9d2 multipage and handling
    66b0194 pluggable drums
    485c729 implement drum accent
    371b356 v_0_0_6
    3f49017 key repeat, focus rework, more oscs, help page refactor
    397bd2b refactor
     miniacid.ino                         |    7 +-
     src/dsp/mini_tb303.cpp               |  166 +++-
     src/dsp/mini_tb303.h                 |    6 +
     src/dsp/miniacid_engine.cpp          |   40 +-
     src/dsp/miniacid_engine.h            |    8 +
     src/ui/pages/drum_sequencer_page.cpp | 1470 +++++++++++++++++++---------------
     src/ui/pages/pattern_edit_page.cpp   |  469 +++++++----
     src/ui/pages/pattern_edit_page.h     |    9 +-
     8 files changed, 1336 insertions(+), 839 deletions(-)
    ✓ • 0ms

## Activity

    $ git -C .local/ajrAcid show ajracid-20260116:src/dsp/mini_drumvoices.cpp | sha256sum; sha256sum .local/{miniacid,ajrAcid}/src/dsp/mini_drumvoices.{cpp,h}; git -C .local/ajrAcid show 485c729:src/dsp/mini_drumvoices.h |head -55; git -C .local/ajrAcid diff -w b4cff23 ajracid-20260116 -- src/ui/pages/drum_sequencer_page.cpp |rg '^\+' |rg -i 'decay|pitch|tone|kick|clap|hat|parameter|shift|rotate' |head -30
    7e1e7eb63c767d43b522212eb9137fdeb2f619b9dcd2218e849b5417ed017baf  -
    7e1e7eb63c767d43b522212eb9137fdeb2f619b9dcd2218e849b5417ed017baf  .local/miniacid/src/dsp/mini_drumvoices.cpp
    057d7fea596f3d3b35791eedeb33ab119fcd90f7e043193f57b1536b671655cd  .local/miniacid/src/dsp/mini_drumvoices.h
    7e1e7eb63c767d43b522212eb9137fdeb2f619b9dcd2218e849b5417ed017baf  .local/ajrAcid/src/dsp/mini_drumvoices.cpp
    057d7fea596f3d3b35791eedeb33ab119fcd90f7e043193f57b1536b671655cd  .local/ajrAcid/src/dsp/mini_drumvoices.h
    #pragma once
    
    #include <stdint.h>
    
    #include "mini_dsp_params.h"
    #include "tube_distortion.h"
    
    enum class DrumParamId : uint8_t {
      MainVolume = 0,
      Count
    };
    
    class DrumSynthVoice {
    public:
      explicit DrumSynthVoice(float sampleRate);
    
      void reset();
      void setSampleRate(float sampleRate);
      void triggerKick(bool accent = false);
      void triggerSnare(bool accent = false);
      void triggerHat(bool accent = false);
      void triggerOpenHat(bool accent = false);
      void triggerMidTom(bool accent = false);
      void triggerHighTom(bool accent = false);
      void triggerRim(bool accent = false);
      void triggerClap(bool accent = false);
    
      float processKick();
      float processSnare();
      float processHat();
      float processOpenHat();
      float processMidTom();
      float processHighTom();
      float processRim();
      float processClap();
    
      const Parameter& parameter(DrumParamId id) const;
      void setParameter(DrumParamId id, float value);
    
    private:
      float frand();
      float applyAccentDistortion(float input, bool accent);
    
      float kickPhase;
      float kickFreq;
      float kickEnvAmp;
      float kickEnvPitch;
      bool kickActive;
      float kickAccentGain;
      bool kickAccentDistortion;
      float kickAmpDecay;
      float kickBaseFreq;
    
      float snareEnvAmp;
      float snareToneEnv;
    + void rotatePattern(int delta);            // +1 = forward/right, -1 = backward/left
    +void DrumSequencerMainPage::rotatePattern(int delta) {
    +  mini_acid_.patternKickSteps(),
    +  mini_acid_.patternHatSteps(),
    +  mini_acid_.patternOpenHatSteps(),
    +  mini_acid_.patternClapSteps()
    +  mini_acid_.patternKickAccentSteps(),
    +  mini_acid_.patternHatAccentSteps(),
    +  mini_acid_.patternOpenHatAccentSteps(),
    +  mini_acid_.patternClapAccentSteps()
    + const int shift = (delta > 0) ? 1 : -1;
    +    int src = (i - shift + SEQ_STEPS) % SEQ_STEPS;
    +  int src = (i - shift + SEQ_STEPS) % SEQ_STEPS;
    +  mini_acid_.patternKickSteps(),
    +  mini_acid_.patternHatSteps(),
    +  mini_acid_.patternOpenHatSteps(),
    +  mini_acid_.patternClapSteps()
    +  mini_acid_.patternKickAccentSteps(),
    +  mini_acid_.patternHatAccentSteps(),
    +  mini_acid_.patternOpenHatAccentSteps(),
    +  mini_acid_.patternClapAccentSteps()
    +  mini_acid_.patternKickSteps(),
    +  mini_acid_.patternHatSteps(),
    +  mini_acid_.patternOpenHatSteps(),
    +  mini_acid_.patternClapSteps()
    +  mini_acid_.patternKickAccentSteps(),
    +  mini_acid_.patternHatAccentSteps(),
    +  mini_acid_.patternOpenHatAccentSteps(),
    +  mini_acid_.patternClapAccentSteps()
    +  rotatePattern(+1);
    ✓ • 0ms

## Activity

    $ rg -n 'kAutomationMaxOptions|kAutomationOptionLabel' third_party/miniacid/scenes.h; git -C .local/ajrAcid diff -U0 b4cff23 ajracid-20260116 -- src/dsp/mini_tb303.cpp |tail -60; rg -n 'FilterType|filterType' third_party/miniacid/src/ui/pages/tb303_params_page.cpp third_party/miniacid/src/dsp/miniacid_engine.cpp |tail -30; git -C .local/ajrAcid rev-list --all --count
    78:static constexpr int kAutomationMaxOptions = 8;
    79:static constexpr int kAutomationOptionLabelMaxLen = 12;
    +    // tiny extra warmth; keep conservative
    +    return x * 1.05f;
    +}
    +
    +float TB303Voice::oscPWM() {
    +    // juno-like PWM: slow LFO modulates duty; band-limit both edges
    +    float lfoHz = 0.6f;
    +    junoModPhase += lfoHz * invSampleRate; if (junoModPhase >= 1.0f) junoModPhase -= 1.0f;
    +    float lfo = sinf(2.0f * 3.14159265f * junoModPhase);
    +
    +    // 40–60% duty, softly animated
    +    float pwm = 0.5f + 0.10f * lfo;
    +
    +    // advance base phase
    +    float inc = freq * invSampleRate;
    +    phase += inc; if (phase >= 1.0f) phase -= 1.0f;
    +    float dt = inc; if (dt > 1.0f) dt = 1.0f;
    +
    +    // naive square: -1 .. +1
    +    float y = (phase < pwm ? 1.0f : -1.0f);
    +
    +    // polyBLEP corrections: one at 0 (rising), one at pwm (falling)
    +    y += poly_blep(phase, dt);
    +    float t2 = phase - pwm; if (t2 < 0.0f) t2 += 1.0f;
    +    y -= poly_blep(t2, dt);
    +
    +    // slightly fuller level to feel "Juno square"-ish; keep headroom
    +    return y * 0.95f;
    +}
    +
    @@ -146,0 +267,9 @@ float TB303Voice::oscillatorSample() {
    +  if (oscIdx == 3) {
    +      return oscJunoSaw();
    +  }
    +  if (oscIdx == 4) {
    +      return oscAnalogSaw();
    +  }
    +  if (oscIdx == 5) {
    +      return oscPWM();
    +  }
    @@ -167,0 +297,5 @@ float TB303Voice::svfProcess(float input) {
    +  // Accent-derived gentle drive: slightly warm the input when envelope is higher
    +  float drive = 1.0f + 0.08f * (env - 1.0f);
    +  if (drive < 1.0f) drive = 1.0f;
    +  float driven = tanhf(input * drive);
    +
    @@ -211,3 +345,3 @@ void TB303Voice::initParameters() {
    -  params[static_cast<int>(TB303ParamId::Cutoff)] = Parameter("cut", "Hz", 60.0f, 2500.0f, 800.0f, (2500.f - 60.0f) / 128);
    -  params[static_cast<int>(TB303ParamId::Resonance)] = Parameter("res", "", 0.05f, 0.85f, 0.6f, (0.85f - 0.05f) / 128);
    -  params[static_cast<int>(TB303ParamId::EnvAmount)] = Parameter("env", "Hz", 0.0f, 2000.0f, 400.0f, (2000.0f - 0.0f) / 128);
    +  params[static_cast<int>(TB303ParamId::Cutoff)] = Parameter("cut", "Hz", 40.0f, 3000.0f, 700.0f, (3000.f - 40.0f) / 128);
    +  params[static_cast<int>(TB303ParamId::Resonance)] = Parameter("res", "", 0.0f, 0.95f, 0.25f, (0.95f - 0.0f) / 128);
    +  params[static_cast<int>(TB303ParamId::EnvAmount)] = Parameter("env", "Hz", 0.0f, 1800.0f, 250.0f, (1800.0f - 0.0f) / 128);
    @@ -215 +349 @@ void TB303Voice::initParameters() {
    -  params[static_cast<int>(TB303ParamId::Oscillator)] = Parameter("osc", "", kOscillatorOptions, 3, 0);
    +  params[static_cast<int>(TB303ParamId::Oscillator)] = Parameter("osc", "", kOscillatorOptions, 6, 0);
    @@ -217 +351 @@ void TB303Voice::initParameters() {
    -}
    +}
    \ No newline at end of file
    third_party/miniacid/src/ui/pages/tb303_params_page.cpp:158:  filter_control_->setAutomationLane(mini_acid_, TB303ParamId::FilterType, voice_index_);
    third_party/miniacid/src/ui/pages/tb303_params_page.cpp:224:      mini_acid_.adjust303Parameter(TB303ParamId::FilterType, direction, voice_index_);
    third_party/miniacid/src/ui/pages/tb303_params_page.cpp:283:  const Parameter& pFilter = mini_acid_.parameter303(TB303ParamId::FilterType, voice_index_);
    third_party/miniacid/src/ui/pages/tb303_params_page.cpp:321:        mini_acid_.automationLane303(TB303ParamId::FilterType, voice_index_);
    37
    ✓ • 0ms

## Assistant

Use the ajrAcid tag **`ajracid-20260116`** as the sound reference. Its checked-out `ajracid-dev` branch has only three oscillator choices, while the tag contains the **Juno saw, dirty analog saw, Juno PWM square, and revised low-pass filter** described in your README. [ajrAcid README](/home/rev/dev/zeroacid/.local/ajrAcid/README.md)

The drum source needs a separate check. The tag’s `mini_drumvoices.cpp` is **byte-for-byte identical** to the pinned upstream miniacid copy. The fork’s drum sequencer changes include rotation and step editing. Its history also contains the older single-engine drum implementation at `485c729`, which is worth comparing voice by voice with the current 808. The prompt below gives Imp a way to recover a distinct kit if it exists and identify the missing source precisely if it doesn’t.

### Prompt for Imp

> Integrate the ajrAcid sounds into the current ZeroAcid working tree. The source repo is `.local/ajrAcid`. Use tag `ajracid-20260116`, commit `8253209182c2db620ce703db85b43b6c21fe6a33`, as the reference for the released synth sounds. Use `git show` or `git archive` to read it without switching the user’s checkout. The implementation target is ZeroAcid’s current `third_party/miniacid` engine at 44.1 kHz. Keep this round focused on sound engines, their selectors, automation, and scene compatibility.
>
> **1. Port all three oscillators to both 303 voices.** In `mini_tb303`, append Juno saw, dirty analog saw, and Juno PWM square at the fork’s indices **3, 4, and 5**. Keep ZeroAcid’s existing indices 0–2 and their sound. Port the tagged algorithms, including the Juno detune and modulation, PolyBLEP edge treatment, analog saw curvature and flutter, PWM duty modulation, and relative output gains. Keep phase and modulation state independent per voice. Verify that both voices can run different new oscillators simultaneously and that selecting them works from the Zero keyboard.
>
> **2. Add the fork’s filter as a selectable `AJR LP` option.** Integrate it through ZeroAcid’s existing filter interface alongside LP, BP, and HP. Trace the tagged signal path from note accent through envelope, cutoff, damping, saturation, and filter output. Use the code that actually feeds the output as the reference. Preserve the fork’s gentler resonance and accent character when AJR LP is selected, and preserve existing scene playback with the original filters. Make the choice persistent per voice. Check the scene reader, writer, and engine synchronization explicitly: oscillator type is serialized today, and the filter selector needs the same round-trip check.
>
> **3. Recover the distinct drum sounds and expose each verified kit through the existing drum selector.** The tagged `src/dsp/mini_drumvoices.cpp` matches pinned upstream miniacid exactly. Inspect the fork’s local refs and the pre-module implementation at `485c729`, then compare it with the 808 introduced at `66b0194` and with ZeroAcid’s 44.1 kHz adaptation. Check trigger tuning, envelopes, noise and tone mix, accent, distortion, and engine-level mixing. Render isolated accented and unaccented hits under matched conditions where the source comparison is ambiguous. Account for the sample-rate difference before calling a sound distinct.
> >
> > For each genuinely different kit you recover, add a stable, clearly named choice through `DrumSynthVoice` and the existing engine selector. Preserve the eight lane assignments, accents, mutes, effects, automation, and saved engine name. Reuse shared synthesis code where only tuning differs. If the available history contains only the stock kits, finish the oscillator and filter work, report the exact refs and drum files compared, and identify the additional source needed to finish the drum port. A renamed copy of the 808 would give me a misleading audition result.
>
> **4. Verify the sounds through the instrument.** Check option lists, hard-coded counts, automation labels, saved IDs, keyboard cycling, and display labels. Load an existing ZeroAcid scene with oscillator or filter automation and confirm it still selects the same sounds. Then save and reopen a scene with different AJR oscillators on the two voices, AJR LP on only one voice, and each recovered drum kit. Confirm the selections and automation survive relaunch. Keep the normal build independent of `.local/ajrAcid` and record the source tag and attribution with the vendored code.
>
> **Deliver an auditionable build.** Run the existing rate-comparison tests, build the desktop app and a new arm64 `.deb` with a distinct revision, and provide its checksum. Include a short labeled WAV comparison using the same notes and levels for each oscillator, a stock LP versus AJR LP resonance sweep, and matched drum hits for any recovered kit. Give me the exact Zero key sequence to audition the new options. Report what you verified on desktop and what still needs a physical Zero.

## User

Integrate the ajrAcid sounds into the current ZeroAcid working tree. The source repo is `.local/ajrAcid`. Use tag `ajracid-20260116`, commit `8253209182c2db620ce703db85b43b6c21fe6a33`, as the reference for the released synth sounds. Use `git show` or `git archive` to read it without switching the user’s checkout. The implementation target is ZeroAcid’s current `third_party/miniacid` engine at 44.1 kHz. Keep this round focused on sound engines, their selectors, automation, and scene compatibility.

**1. Port all three oscillators to both 303 voices.** In `mini_tb303`, append Juno saw, dirty analog saw, and Juno PWM square at the fork’s indices **3, 4, and 5**. Keep ZeroAcid’s existing indices 0–2 and their sound. Port the tagged algorithms, including the Juno detune and modulation, PolyBLEP edge treatment, analog saw curvature and flutter, PWM duty modulation, and relative output gains. Keep phase and modulation state independent per voice. Verify that both voices can run different new oscillators simultaneously and that selecting them works from the Zero keyboard.

**2. Add the fork’s filter as a selectable `AJR LP` option.** Integrate it through ZeroAcid’s existing filter interface alongside LP, BP, and HP. Trace the tagged signal path from note accent through envelope, cutoff, damping, saturation, and filter output. Use the code that actually feeds the output as the reference. Preserve the fork’s gentler resonance and accent character when AJR LP is selected, and preserve existing scene playback with the original filters. Make the choice persistent per voice. Check the scene reader, writer, and engine synchronization explicitly: oscillator type is serialized today, and the filter selector needs the same round-trip check.

**3. Recover the distinct drum sounds and expose each verified kit through the existing drum selector.** The tagged `src/dsp/mini_drumvoices.cpp` matches pinned upstream miniacid exactly. Inspect the fork’s local refs and the pre-module implementation at `485c729`, then compare it with the 808 introduced at `66b0194` and with ZeroAcid’s 44.1 kHz adaptation. Check trigger tuning, envelopes, noise and tone mix, accent, distortion, and engine-level mixing. Render isolated accented and unaccented hits under matched conditions where the source comparison is ambiguous. Account for the sample-rate difference before calling a sound distinct.

For each genuinely different kit you recover, add a stable, clearly named choice through `DrumSynthVoice` and the existing engine selector. Preserve the eight lane assignments, accents, mutes, effects, automation, and saved engine name. Reuse shared synthesis code where only tuning differs. If the available history contains only the stock kits, finish the oscillator and filter work, report the exact refs and drum files compared, and identify the additional source needed to finish the drum port. A renamed copy of the 808 would give me a misleading audition result.

**4. Verify the sounds through the instrument.** Check option lists, hard-coded counts, automation labels, saved IDs, keyboard cycling, and display labels. Load an existing ZeroAcid scene with oscillator or filter automation and confirm it still selects the same sounds. Then save and reopen a scene with different AJR oscillators on the two voices, AJR LP on only one voice, and each recovered drum kit. Confirm the selections and automation survive relaunch. Keep the normal build independent of `.local/ajrAcid` and record the source tag and attribution with the vendored code.

**Deliver an auditionable build.** Run the existing rate-comparison tests, build the desktop app and a new arm64 `.deb` with a distinct revision, and provide its checksum. Include a short labeled WAV comparison using the same notes and levels for each oscillator, a stock LP versus AJR LP resonance sweep, and matched drum hits for any recovered kit. Give me the exact Zero key sequence to audition the new options. Report what you verified on desktop and what still needs a physical Zero.

## Assistant

I’ll check the current build and selectors, port the tagged DSP, and use the CardputerZero release skill to package the result.

## User

Imp just finished - review and give me a detailed prompt for Imp for any fixes needed.

## Assistant

I’ll compare Imp’s implementation with the tagged sound source and check the tests, audition files, and package before drafting the fix prompt.

## Activity

    $ ls -lt dist dist/direct-download tests; tail -45 third_party/miniacid/README.md; rg -in 'ajr|juno|pwm|filterType' third_party/miniacid/{src/dsp/mini_tb303.cpp,scenes.cpp,src/dsp/miniacid_engine.cpp} |tail -80; tail -35 README.md
    dist/direct-download:
    total 10264
    -rw-r--r-- 1 rev rev      96 Dec  2 11:23 zeroacid_0.2.1_rev5_arm64.deb.sha256
    -rw-r--r-- 1 rev rev 2358364 Dec  2 11:23 zeroacid_0.2.1_rev5_arm64.deb
    -rw-r--r-- 1 rev rev     346 Dec  2 11:22 zeroacid-ajr-comparison-labels.txt
    -rw-r--r-- 1 rev rev 1570004 Dec  2 11:22 zeroacid-ajr-comparison.wav
    -rw-r--r-- 1 rev rev     100 Dec  2 10:51 zeroacid_0.2.1_rev4_source.tar.gz.sha256
    -rw-r--r-- 1 rev rev 1865210 Dec  2 10:51 zeroacid_0.2.1_rev4_source.tar.gz
    -rw-r--r-- 1 rev rev      96 Dec  2 10:48 zeroacid_0.2.1_rev4_arm64.deb.sha256
    -rw-r--r-- 1 rev rev 2354948 Dec  2 10:48 zeroacid_0.2.1_rev4_arm64.deb
    -rw-r--r-- 1 rev rev      96 Dec  1 23:13 zeroacid_0.2.1_rev2_arm64.deb.sha256
    -rw-r--r-- 1 rev rev 2330912 Dec  1 23:13 zeroacid_0.2.1_rev2_arm64.deb
    
    dist:
    total 9200
    drwxr-xr-x 1 rev rev     658 Dec  2 11:23 direct-download
    -rw-r--r-- 1 rev rev 2358364 Dec  2 11:22 zeroacid_0.2.1_rev5_arm64.deb
    -rw-r--r-- 1 rev rev      96 Dec  2 09:58 zeroacid_0.2.1_rev3_arm64.deb.sha256
    -rw-r--r-- 1 rev rev 2338636 Dec  2 09:42 zeroacid_0.2.1_rev3_arm64.deb
    -rw-r--r-- 1 rev rev 2331020 Dec  1 21:24 zeroacid_0.2.1_rev2_arm64.deb
    -rw-r--r-- 1 rev rev 2170074 Dec  1 20:28 zeroacid_0.2.1_rev1_arm64.deb
    -rw-r--r-- 1 rev rev  211724 Dec  1 20:26 zeroacid-default.wav
    drwxr-xr-x 1 rev rev      10 Dec  1 20:13 _CPack_Packages
    
    tests:
    total 44
    -rw-r--r-- 1 rev rev 5881 Dec  2 11:22 ajr-scene-probe.cpp
    -rw-r--r-- 1 rev rev 2823 Dec  2 11:22 ajr-audition.cpp
    -rw-r--r-- 1 rev rev 1848 Dec  2 11:22 render-ajr-audition.py
    -rw-r--r-- 1 rev rev 1278 Dec  2 10:49 check-live-wav.py
    -rw-r--r-- 1 rev rev  708 Dec  2 10:15 check-scenes.sh
    -rw-r--r-- 1 rev rev 4234 Dec  2 10:12 scene_storage_probe.cpp
    -rw-r--r-- 1 rev rev 6040 Dec  1 20:22 rate_probe.cpp
    -rw-r--r-- 1 rev rev 2013 Dec  1 20:18 compare-rates.sh
    # miniacid source
    
    The engine, DSP, scene data, JSON code, IGfx interface and editor pages come from [miniacid by Hector Urtubia](https://github.com/urtubia/miniacid) at revision `d6b8ab50c5b78802f62da29bd166fbd70e83a5a3`. See LICENSE for the original MIT notice.
    
    ZeroAcid loads the upstream default scene and uses the ADV format for the editor's named session scenes. The LVGL canvas uses the editor's Adafruit 5×7 bitmap face. The Adafruit GFX license is in `fonts/Adafruit-GFX-LICENSE.txt`.
    
    The editor is hosted in the template application's viewport. A timer draws complete frames, layout uses the available height, and keyboard repeat is carried with the routed event. The template handles exit and screenshots. The splash uses the 5×7 face, and the 320×170 header includes the exit shortcut.
    
    ZeroAcid runs the engine at 44,100 Hz. The rate changes preserve time constants encoded at 22,050 Hz in the original 808 and 909 envelopes and filters, the 303 slide and nonlinear filter feedback, compressor smoothing, synth automation cadence, and reverb delay lines. The sequencer carries sub-sample step timing across steps to avoid accumulating rounding error. Oscillator increments, the 303 envelope and filter cutoff, the 606 envelopes and filters, tempo delay, and transient shaping already use the supplied rate. Random noise and discrete-time filters can produce differences in the rendered waveforms across rates.
    
    ## ajrAcid sound sources
    
    Juno saw, dirty analog saw, Juno PWM and AJR LP come from Aaron Reichow's
    ajrAcid tag `ajracid-20260116` at `8253209182c2db620ce703db85b43b6c21fe6a33`
    under the fork's [MIT notice](LICENSE), copyright Hector Urtubia.
    The oscillator IDs are 3–5 and AJR LP is filter ID 3. The filter takes the raw
    oscillator input, uses the tagged 1.7× accent envelope and damping/saturation
    path, and returns its low-pass state. The unused experimental input drive and
    output compensation in that revision are omitted. The integrated filter uses
    the engine's sample rate and shared knob ranges.
    
    The tagged drum module matches MiniAcid's pinned upstream. `808 Early` restores
    Hector Urtubia's pre-module clap from `485c729f55b020da6ef4a2ab4aebd3149c77fdef`.
    It shares the seven unchanged lanes with the stock 808. The earlier clap combines
    noise with an 1100 Hz tone and three 24 ms segments, with the envelope scaled
    from 22,050 Hz. The later 808 from `66b01946f2ce0550be8d32d4c1a180c03ead5dbd`
    uses staggered exponential bursts, filtered noise and an accent-dependent tail.
    third_party/miniacid/src/dsp/miniacid_engine.cpp:78:// IDs 0–2 were the options in scenes written before the AJR port.
    third_party/miniacid/src/dsp/miniacid_engine.cpp:133:  for (TB303ParamId id : {TB303ParamId::Oscillator, TB303ParamId::FilterType}) {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1714:  voice303.setParameter(TB303ParamId::FilterType, static_cast<float>(paramsA.filterType));
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1721:  voice3032.setParameter(TB303ParamId::FilterType, static_cast<float>(paramsB.filterType));
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1772:  paramsA.filterType = voice303.parameter(TB303ParamId::FilterType).optionIndex();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1781:  paramsB.filterType = voice3032.parameter(TB303ParamId::FilterType).optionIndex();
    third_party/miniacid/scenes.cpp:966:    } else if (lastKey_ == "filterType") {
    third_party/miniacid/scenes.cpp:967:      synthParameters_[synthIdx].filterType = static_cast<int>(value);
    third_party/miniacid/src/dsp/mini_tb303.cpp:8:const char* const kOscillatorOptions[] = {"saw", "sqr", "supr", "juno", "analog", "pwm"};
    third_party/miniacid/src/dsp/mini_tb303.cpp:9:const char* const kFilterTypeOptions[] = {"lp", "bp", "hp", "AJR LP"};
    third_party/miniacid/src/dsp/mini_tb303.cpp:29:    currentFilterTypeIndex(0),
    third_party/miniacid/src/dsp/mini_tb303.cpp:38:  junoPhaseA = 0.0f;
    third_party/miniacid/src/dsp/mini_tb303.cpp:39:  junoPhaseB = 0.5f;
    third_party/miniacid/src/dsp/mini_tb303.cpp:40:  junoModPhase = 0.0f;
    third_party/miniacid/src/dsp/mini_tb303.cpp:75:  env = accent ? (currentFilterTypeIndex == kAjrFilterIndex ? 1.7f : 2.0f) : 1.0f;
    third_party/miniacid/src/dsp/mini_tb303.cpp:122:// Oscillator algorithms from ajrAcid ajracid-20260116 (Aaron Reichow).
    third_party/miniacid/src/dsp/mini_tb303.cpp:123:// juno-style saw (two detuned saws with subtle low-rate modulation)
    third_party/miniacid/src/dsp/mini_tb303.cpp:124:float TB303Voice::oscJunoSaw() {
    third_party/miniacid/src/dsp/mini_tb303.cpp:126:  junoModPhase += lfoHz * invSampleRate;
    third_party/miniacid/src/dsp/mini_tb303.cpp:127:  if (junoModPhase >= 1.0f) junoModPhase -= 1.0f;
    third_party/miniacid/src/dsp/mini_tb303.cpp:128:  float lfo = sinf(2.0f * 3.14159265f * junoModPhase);
    third_party/miniacid/src/dsp/mini_tb303.cpp:140:  junoPhaseA += incA;
    third_party/miniacid/src/dsp/mini_tb303.cpp:141:  junoPhaseB += incB;
    third_party/miniacid/src/dsp/mini_tb303.cpp:142:  if (junoPhaseA >= 1.0f) junoPhaseA -= floorf(junoPhaseA);
    third_party/miniacid/src/dsp/mini_tb303.cpp:143:  if (junoPhaseB >= 1.0f) junoPhaseB -= floorf(junoPhaseB);
    third_party/miniacid/src/dsp/mini_tb303.cpp:144:  float sawA = 2.0f * junoPhaseA - 1.0f;
    third_party/miniacid/src/dsp/mini_tb303.cpp:145:  float sawB = 2.0f * junoPhaseB - 1.0f;
    third_party/miniacid/src/dsp/mini_tb303.cpp:148:  sawA -= poly_blep(junoPhaseA, dtA);
    third_party/miniacid/src/dsp/mini_tb303.cpp:149:  sawB -= poly_blep(junoPhaseB, dtB);
    third_party/miniacid/src/dsp/mini_tb303.cpp:158:    // reuse junoModPhase as slow LFO; keep the engine diff minimal
    third_party/miniacid/src/dsp/mini_tb303.cpp:160:    junoModPhase += lfoHz * invSampleRate; if (junoModPhase >= 1.0f) junoModPhase -= 1.0f;
    third_party/miniacid/src/dsp/mini_tb303.cpp:161:    float lfo = sinf(2.0f * 3.14159265f * junoModPhase);
    third_party/miniacid/src/dsp/mini_tb303.cpp:181:float TB303Voice::oscPWM() {
    third_party/miniacid/src/dsp/mini_tb303.cpp:182:    // juno-like PWM: slow LFO modulates duty; band-limit both edges
    third_party/miniacid/src/dsp/mini_tb303.cpp:184:    junoModPhase += lfoHz * invSampleRate; if (junoModPhase >= 1.0f) junoModPhase -= 1.0f;
    third_party/miniacid/src/dsp/mini_tb303.cpp:185:    float lfo = sinf(2.0f * 3.14159265f * junoModPhase);
    third_party/miniacid/src/dsp/mini_tb303.cpp:188:    float pwm = 0.5f + 0.10f * lfo;
    third_party/miniacid/src/dsp/mini_tb303.cpp:196:    float y = (phase < pwm ? 1.0f : -1.0f);
    third_party/miniacid/src/dsp/mini_tb303.cpp:198:    // polyBLEP corrections: one at 0 (rising), one at pwm (falling)
    third_party/miniacid/src/dsp/mini_tb303.cpp:200:    float t2 = phase - pwm; if (t2 < 0.0f) t2 += 1.0f;
    third_party/miniacid/src/dsp/mini_tb303.cpp:203:    // slightly fuller level to feel "Juno square"-ish; keep headroom
    third_party/miniacid/src/dsp/mini_tb303.cpp:216:  if (oscIdx == 3) return oscJunoSaw();
    third_party/miniacid/src/dsp/mini_tb303.cpp:218:  if (oscIdx == 5) return oscPWM();
    third_party/miniacid/src/dsp/mini_tb303.cpp:271:  if (id == TB303ParamId::FilterType) {
    third_party/miniacid/src/dsp/mini_tb303.cpp:278:  if (id == TB303ParamId::FilterType) {
    third_party/miniacid/src/dsp/mini_tb303.cpp:297:  params[static_cast<int>(TB303ParamId::FilterType)] = Parameter("flt", "", kFilterTypeOptions, sizeof(kFilterTypeOptions) / sizeof(*kFilterTypeOptions), 0);
    third_party/miniacid/src/dsp/mini_tb303.cpp:301:void TB303Voice::createFilter(int filterTypeIndex) {
    third_party/miniacid/src/dsp/mini_tb303.cpp:302:  int desiredIndex = filterTypeIndex;
    third_party/miniacid/src/dsp/mini_tb303.cpp:303:  if (desiredIndex < 0 || desiredIndex > kAjrFilterIndex) {
    third_party/miniacid/src/dsp/mini_tb303.cpp:306:  if (desiredIndex == currentFilterTypeIndex) {
    third_party/miniacid/src/dsp/mini_tb303.cpp:311:  if (accented && (currentFilterTypeIndex == kAjrFilterIndex) != (desiredIndex == kAjrFilterIndex)) {
    third_party/miniacid/src/dsp/mini_tb303.cpp:312:    env *= desiredIndex == kAjrFilterIndex ? 1.7f / 2.0f : 2.0f / 1.7f;
    third_party/miniacid/src/dsp/mini_tb303.cpp:314:  currentFilterTypeIndex = desiredIndex;
    third_party/miniacid/src/dsp/mini_tb303.cpp:325:    case kAjrFilterIndex:
    third_party/miniacid/src/dsp/mini_tb303.cpp:326:      filter.emplace<AjrLowpass>(sampleRate);
    The existing macOS and Windows presets are listed by `cmake --list-presets`. For a CardputerZero package, put `aarch64-linux-gnu-gcc` and `aarch64-linux-gnu-g++` on `PATH`. The cross toolchain downloads the Zero BSP sysroot on first configure. Build the release and Debian package with the existing workflow.
    
    ```sh
    cmake --workflow --preset cp0-cross-package
    ```
    
    Use `--editor-240` with the simulator to compare the original 240×135 editor layout. The workflow writes `dist/zeroacid_0.2.1_rev5_arm64.deb`. The release candidate and checksum are in `dist/direct-download/`. It installs `/usr/bin/zeroacid`, the ZeroAcid APPLaunch entry and icon, and the default theme configuration in `/etc/zeroacid.conf`. The systemd service is disabled by default.
    
    ## Upgrade and physical Zero checkpoint
    
    1. Keep the existing rev3 scene in the app data directory. Copy the rev5 package from `dist/direct-download/` to the Zero and run `sudo apt install ./zeroacid_0.2.1_rev5_arm64.deb`.
    2. Launch **ZeroAcid** from Home. Open the rev3 scene with **Project → Load**, edit a filled bass step with **D** or **F**, and press **Space**.
    3. Press **Ctrl+R**, then mute the drum parts with **3–0** while recording. Check input response and listen for continuity and for the drums to drop out.
    4. Press **Space** to stop and finalize, **Ctrl+S** to save, then **Ctrl+Q** to return to Home. Relaunch and check the edited step. Play the new WAV from the data directory's `recordings/` folder and check that it contains the mute transition.
    5. Record the OS image version and the “Audio queue missed … engine frames” line from stderr after playback stops.
    
    ## WAV export and timing checks
    
    Use the executable to render one loop of the default scene to a PCM WAV. The export uses the engine's master format and lasts 2.4 seconds.
    
    ```sh
    ./build/linux-x86-64/Debug/zeroacid --export-wav pattern.wav
    ```
    
    The comparison probe builds the pinned upstream reference and ZeroAcid's engine, then loads the same serialized ADV scene at both rates. Pass a checkout of miniacid holding the pinned revision. The checkout is only needed for the comparison.
    
    ```sh
    bash tests/compare-rates.sh /path/to/miniacid
    ```
    
    With an original scene and a rev3 save, run `bash tests/check-scenes.sh original.json rev3.adv` to exercise scene compatibility, failed loads and recovery.
    
    ## Attribution
    
    ZeroAcid uses CardputerZero Template and the miniacid editor, engine and default scene by Hector Urtubia. The vendored sources, revision and applicable license notices are included in the repository, with notices in the package. [miniacid source and notices](third_party/miniacid/README.md)
    ✓ • 0ms

## Activity

    $ sed -n '76,159p' third_party/miniacid/src/dsp/miniacid_engine.cpp; cat tests/ajr-scene-probe.cpp |tail -100; cat tests/render-ajr-audition.py; rg -in 'ajr|early' README.md; cat third_party/miniacid/src/dsp/filter.cpp |tail -34; cd dist/direct-download && sha256sum -c *rev5*.sha256
    }
    
    // IDs 0–2 were the options in scenes written before the AJR port.
    constexpr int kLegacySoundOptionCount = 3;
    
    void upgradeSoundLane(AutomationLane& lane, const Parameter& param, bool sampleLegacySteps) {
      if (!lane.hasOptions()) {
        if (!lane.nodeCount) return;
        const auto legacyIndex = [](uint8_t y) {
          return static_cast<uint8_t>(y * kAutomationValueScale * (kLegacySoundOptionCount - 1) + 0.5f);
        };
        AutomationNode stepNodes[SEQ_STEPS];
        int stepCount = 0;
        if (sampleLegacySteps) {
          // Legacy kit automation interpolated normalized values at drum steps.
          // Record just its changes, retaining the kit chosen at every step.
          for (int step = 0; step < SEQ_STEPS; ++step) {
            const auto index = legacyIndex(lane.evaluate(static_cast<float>(step)));
            if (!stepCount || stepNodes[stepCount - 1].y != index) {
              stepNodes[stepCount++] = {static_cast<uint8_t>(step), index};
            }
          }
          if (!lane.ensureCapacity(stepCount)) return;
        }
    
        const char* labels[kAutomationMaxOptions]{};
        const int count = std::min(param.optionCount(), kAutomationMaxOptions);
        for (int i = 0; i < count; ++i) labels[i] = param.optionLabelAt(i);
        lane.setOptions(labels, count);
        if (!lane.hasOptions()) return;
        auto* nodes = lane.nodes();
        if (sampleLegacySteps) {
          std::copy_n(stepNodes, stepCount, nodes);
          lane.nodeCount = static_cast<uint8_t>(stepCount);
        } else {
          for (int i = 0; i < lane.nodeCount; ++i) nodes[i].y = legacyIndex(nodes[i].y);
        }
        return;
      }
    
      // Keep old lane indices and aliases. Append new options without rewriting
      // existing nodes, including lanes whose labels were saved in another order.
      for (int i = kLegacySoundOptionCount; i < param.optionCount() && lane.optionCount < kAutomationMaxOptions; ++i) {
        const char* label = param.optionLabelAt(i);
        bool present = false;
        for (int j = 0; j < lane.optionCount; ++j) {
          const char* saved = lane.optionLabelAt(j);
          if (saved && std::strcmp(saved, label) == 0) {
            present = true;
            break;
          }
        }
        if (!present) lane.setOptionLabel(lane.optionCount, label);
      }
    }
    
    void upgradeSynthSoundLanes(MiniAcid& engine, SynthPattern& pattern, int voiceIndex) {
      for (TB303ParamId id : {TB303ParamId::Oscillator, TB303ParamId::FilterType}) {
        upgradeSoundLane(pattern.automation[static_cast<int>(id)], engine.parameter303(id, voiceIndex), false);
      }
    }
    
    void copyAutomationLane(const AutomationLane* src, AutomationLane& dst) {
      dst.clear();
      if (!src) return;
      dst.enabled = src->enabled;
      if (src->optionCount > 0) {
        const char* labels[kAutomationMaxOptions]{};
        int limit = src->optionCount;
        if (limit > kAutomationMaxOptions) limit = kAutomationMaxOptions;
        for (int i = 0; i < limit; ++i) {
          labels[i] = src->optionLabelAt(i);
        }
        dst.setOptions(labels, limit);
      }
      if (src->nodeCount == 0) return;
      if (!dst.ensureCapacity(src->nodeCount)) return;
      AutomationNode* dst_nodes = dst.nodes();
      const AutomationNode* src_nodes = src->nodes();
      if (!dst_nodes || !src_nodes) return;
      for (int i = 0; i < src->nodeCount; ++i) {
        dst_nodes[i] = src_nodes[i];
      }
      dst.nodeCount = src->nodeCount;
        assert(expectedA != expectedB);
        for (size_t i = 0; i < expectedA.size(); ++i) {
            assert(a.process() == expectedA[i]);
            assert(b.process() == expectedB[i]);
        }
    }
    
    void render(MiniAcid& engine) {
        int16_t pcm[AUDIO_BUFFER_SAMPLES];
        engine.start();
        engine.generateAudioBuffer(pcm, AUDIO_BUFFER_SAMPLES);
    }
    }
    
    int main(int argc, char** argv) {
        assert(argc == 2);
        check_independent_voices();
        const auto folder = std::filesystem::path(argv[1]) / "zeroacid";
        std::filesystem::create_directories(folder);
    
        {
            SceneManager rev4;
            rev4.loadDefaultScene();
            auto& synth = rev4.editCurrentSynthPattern(0);
            auto& osc = synth.automation[static_cast<int>(T::Oscillator)];
            const char* labels[] = {"saw", "sqr", "supr"};
            osc.setOptions(labels, 3);
            node(osc, 2);
            node(synth.automation[static_cast<int>(T::FilterType)], 255);
            auto& kit = rev4.editCurrentDrumPattern().automation[static_cast<int>(D::DrumEngine)];
            node(kit, 0);
            assert(kit.ensureCapacity(2));
            kit.nodeCount = 2;
            kit.nodes()[1] = {8, 255};
            std::string serialized = rev4.dumpCurrentScene();
            const std::string field = ",\"filterType\":0";
            for (auto pos = serialized.find(field); pos != std::string::npos; pos = serialized.find(field)) {
                serialized.erase(pos, field.size());
            }
            std::ofstream(folder / "legacy.adv") << serialized;
        }
    
        SceneSession initial;
        MiniAcid engine(SAMPLE_RATE, &initial);
        engine.init();
        assert(engine.getAvailableDrumEngines() == (std::vector<std::string>{"808", "909", "606", "808 Early"}));
        assert(engine.parameter303(T::Oscillator).optionCount() == 6);
        assert(engine.parameter303(T::FilterType).optionCount() == 4);
        engine.set303Parameter(T::FilterType, 3, 0);
        assert(engine.loadSceneByName("legacy"));
        assert(option(engine, T::FilterType, 0) == 0);
        render(engine);
        assert(option(engine, T::Oscillator, 0) == 2);
        assert(option(engine, T::FilterType, 0) == 2);
        assert(engine.currentDrumEngineName() == "808");
        const auto* legacyKit = engine.automationLaneDrum(D::DrumEngine);
        assert(legacyKit->optionCount == 4);
        assert(legacyKit->evaluate(0) == 0 && legacyKit->evaluate(4) == 1);
        assert(legacyKit->evaluate(8) == 2 && legacyKit->evaluate(15) == 2);
    
        engine.stop();
        engine.clearAutomationLane303(T::Oscillator, 0);
        engine.clearAutomationLane303(T::FilterType, 0);
        auto* drum = engine.editAutomationLaneDrum(D::DrumEngine);
        drum->clear();
        const char* kits[] = {"808", "909", "606", "808 Early"};
        drum->setOptions(kits, 4);
        node(*drum, 3);
    
        engine.set303Parameter(T::Oscillator, 3, 0);
        engine.set303Parameter(T::Oscillator, 5, 1);
        engine.set303Parameter(T::FilterType, 3, 0);
        engine.set303Parameter(T::FilterType, 0, 1);
        engine.setDrumEngine("808 Early");
        auto* osc = engine.editAutomationLane303(T::Oscillator, 0);
        const char* oscLabels[] = {"saw", "sqr", "supr", "juno", "analog", "pwm"};
        osc->setOptions(oscLabels, 6);
        node(*osc, 4);
        auto* filter = engine.editAutomationLane303(T::FilterType, 0);
        const char* filterLabels[] = {"lp", "bp", "hp", "AJR LP"};
        filter->setOptions(filterLabels, 4);
        node(*filter, 3);
        assert(engine.saveSceneAs("ajr"));
        assert(initial.flush() == SceneSession::Flush::Saved);
    
        SceneSession restored;
        MiniAcid reopened(SAMPLE_RATE, &restored);
        reopened.init();
        assert(reopened.currentSceneName() == "ajr");
        assert(option(reopened, T::Oscillator, 0) == 3 && option(reopened, T::Oscillator, 1) == 5);
        assert(option(reopened, T::FilterType, 0) == 3 && option(reopened, T::FilterType, 1) == 0);
        assert(reopened.currentDrumEngineName() == "808 Early");
        assert(has_label(*reopened.automationLane303(T::Oscillator), "analog"));
        assert(has_label(*reopened.automationLane303(T::FilterType), "AJR LP"));
        assert(has_label(*reopened.automationLaneDrum(D::DrumEngine), "808 Early"));
        render(reopened);
        assert(option(reopened, T::Oscillator, 0) == 4 && option(reopened, T::Oscillator, 1) == 5);
        assert(option(reopened, T::FilterType, 0) == 3 && option(reopened, T::FilterType, 1) == 0);
        assert(reopened.currentDrumEngineName() == "808 Early");
    }
    #!/usr/bin/env python3
    # SPDX-License-Identifier: MIT
    """Render matched parts using the compiled ajr-audition.cpp probe."""
    import array
    from pathlib import Path
    import subprocess
    import sys
    import wave
    
    probe, folder = (Path(arg).resolve() for arg in sys.argv[1:])
    folder.mkdir(parents=True, exist_ok=True)
    rate = 44100
    tracks = [
        ("01-saw", ("osc", 0, 0, 0)),
        ("02-square", ("osc", 1, 0, 0)),
        ("03-supersaw", ("osc", 2, 0, 0)),
        ("04-juno-saw", ("osc", 3, 0, 0)),
        ("05-dirty-analog-saw", ("osc", 4, 0, 0)),
        ("06-juno-pwm", ("osc", 5, 0, 0)),
        ("07-stock-lp-resonance-sweep", ("osc", 0, 0, 1)),
        ("08-ajr-lp-resonance-sweep", ("osc", 0, 3, 1)),
        ("09-stock-808-clap", ("hit", rate, 0, 7, 0)),
        ("10-early-808-clap", ("hit", rate, 1, 7, 0)),
        ("11-stock-808-clap-accent", ("hit", rate, 0, 7, 1)),
        ("12-early-808-clap-accent", ("hit", rate, 1, 7, 1)),
    ]
    
    def pcm(values, gain):
        samples = array.array("h", (round(max(-1.0, min(1.0, x * gain)) * 32767) for x in values))
        if sys.byteorder != "little":
            samples.byteswap()
        return samples.tobytes()
    
    with wave.open(str(folder / "zeroacid-ajr-comparison.wav"), "wb") as wav:
        wav.setparams((1, 2, rate, 0, "NONE", "not compressed"))
        offset = 0
        labels = []
        for label, args in tracks:
            samples = array.array("f", subprocess.check_output([str(probe), *map(str, args)]))
            # Fixed gain within the synth and drum groups; no per-option normalization.
            gain = 0.70 if args[0] == "osc" else 0.85
            wav.writeframes(pcm(samples, gain))
            duration = len(samples) / rate
            labels.append(f"{offset:.2f}\t{offset + duration:.2f}\t{label}")
            offset += duration + 0.25
            wav.writeframes(bytes(rate // 4 * 2))
    (folder / "zeroacid-ajr-comparison-labels.txt").write_text("\n".join(labels) + "\n")
    37:## ajrAcid sounds
    40:- From the default knob focus on a 303 Params page, press **Fn+C** five times to focus **FLT**. From **lp**, press **Fn+F** three times to select **AJR LP**. The other voice keeps its own filter. On desktop use Right and Up for those Fn arrows.
    41:- From **303A Params**, press **Fn+M** four times to reach drums, then **Alt+M** for the drum settings. From the initial setting, press **Fn+C** five times to focus **KIT** and **Fn+X** once to wrap from 808 to 808 Early. **808 Early** shares the seven common 808 voices and restores the earlier clap.
      processInternal(input, cutoffHz, resonance);
      return _hp;
    }
    
    // ajrAcid ajracid-20260116. The tagged signal path feeds the raw oscillator
    // to this filter; the experimental input drive and LP gain were unused.
    float AjrLowpass::process(float input, float cutoffHz, float resonance) {
      // tuning coefficient (chamberlin filter): f = 2*sin(pi*fc/fs); clamp to safe range
      float f = 2.0f * sinf(3.14159265f * cutoffHz / _sampleRate);
      if (!isfinite(f))
        f = 0.0f;
      if (f > 1.9f) f = 1.9f; // avoid extreme integrator gain
      if (f < 0.0f) f = 0.0f;
    
      // Larger q gives more damping.
      float r = resonance;
      if (r < 0.0f) r = 0.0f;
      if (r > 0.995f) r = 0.995f; // keep some margin from self-oscillation
      float q = 1.0f - (r * 0.96f); // r=0 -> q≈1.0 (flat), r≈1 -> q≈0.04 (high resonance)
      if (q < 0.01f) q = 0.01f;
    
      float hp = input - _lp - q * _bp;
      _bp += f * hp;
      _lp += f * _bp;
    
      _bp = tanhf(_bp * 1.1f);
      const float kStateLimit = 20.0f;
      if (_lp > kStateLimit) _lp = kStateLimit;
      if (_lp < -kStateLimit) _lp = -kStateLimit;
      if (_bp > kStateLimit) _bp = kStateLimit;
      if (_bp < -kStateLimit) _bp = -kStateLimit;
    
      return _lp;
    }
    zeroacid_0.2.1_rev5_arm64.deb: OK
    ✓ • 0ms

## Activity

    $ sed -n '1285,1334p;1220,1256p' third_party/miniacid/src/dsp/miniacid_engine.cpp; rg -n 'case DrumEngineType' third_party/miniacid/src/dsp/miniacid_engine.cpp; rg -n '808 Early|808 early' third_party/miniacid/src/dsp/miniacid_engine.cpp; cat tests/check-scenes.sh; cat tests/ajr-scene-probe.cpp |head -25; rg -n 'setOptions|optionCount' third_party/miniacid/src/ui/pages/drum_pattern_automation_page.cpp
        uint8_t value = lane.evaluate(t);
        DrumAutomationParamId paramId = static_cast<DrumAutomationParamId>(p);
        const Parameter& param = drumParameter(paramId);
        float paramValue = 0.0f;
        if (param.hasOptions()) {
          int options = param.optionCount();
          if (options <= 1) {
            paramValue = 0.0f;
          } else if (lane.hasOptions()) {
            int laneIndex = lane.clampOptionIndex(static_cast<int>(value));
            const char* laneLabel = lane.optionLabelAt(laneIndex);
            int mappedIndex = findOptionIndexByLabel(param, laneLabel);
            if (mappedIndex < 0) {
              if (laneIndex >= options) laneIndex = options - 1;
              mappedIndex = laneIndex;
            }
            paramValue = static_cast<float>(mappedIndex);
          } else {
            float norm = static_cast<float>(value) * kAutomationValueScale;
            // Legacy drum lanes stored normalized values and interpolated before
            // choosing between the three original kits.
            paramValue = norm * static_cast<float>(kLegacySoundOptionCount - 1);
          }
        } else {
          float minVal = param.min();
          float maxVal = param.max();
          float norm = static_cast<float>(value) * kAutomationValueScale;
          paramValue = minVal + norm * (maxVal - minVal);
        }
        int optionIndex = static_cast<int>(paramValue + 0.5f);
    #if MINIACID_PERF_TEST_DISABLE_DRUM_ENGINE_AUTOMATION
        if (paramId == DrumAutomationParamId::DrumEngine) {
          continue;
        }
    #endif
        if (paramId == DrumAutomationParamId::DrumEngine) {
          const char* label = param.optionLabelAt(optionIndex);
      samplesPerStep = sampleRateValue * 60.0 / (bpmValue * 4.0);
    }
    
    float MiniAcid::noteToFreq(int note) {
      return 440.0f * powf(2.0f, (note - 69) / 12.0f);
    }
    
    void MiniAcid::advanceStep() {
      int prevStep = currentStepIndex;
      currentStepIndex = (currentStepIndex + 1) % SEQ_STEPS;
    
      if (songMode_) {
        if (prevStep < 0) {
          songPlayheadPosition_ = clampSongPosition(sceneManager_.getSongPosition());
          sceneManager_.setSongPosition(songPlayheadPosition_);
          applySongPositionSelection();
        } else if (currentStepIndex == 0) {
          advanceSongPlayhead();
        }
      }
    #if !MINIACID_PERF_TEST_DISABLE_DRUM_AUTOMATION
      applyDrumAutomation(static_cast<float>(currentStepIndex));
    #endif
    
      // DEBUG: toggle drum kit every measure for testing
      /*
      if (prevStep >= 0 && currentStepIndex == 0) {
        drumCycleIndex_ = (drumCycleIndex_ + 1) % 3;
        if (drumCycleIndex_ == 0) {
          createDrumEngine(DrumEngineType::TR808);
          // printf("Switched to TR-808 drum kit\n");
        } else if (drumCycleIndex_ == 1) {
          createDrumEngine(DrumEngineType::TR909);
          // printf("Switched to TR-909 drum kit\n");
        } else {
          createDrumEngine(DrumEngineType::TR606);
          // printf("Switched to TR-606 drum kit\n");
        }
      }
      */
      int songPatternA = songPatternIndexForTrack(SongTrack::SynthA);
      int songPatternB = songPatternIndexForTrack(SongTrack::SynthB);
      int songPatternDrums = songPatternIndexForTrack(SongTrack::Drums);
    
      // 303 voices
      const SynthPattern& synthA = activeSynthPattern(0);
      const SynthPattern& synthB = activeSynthPattern(1);
      const SynthStep& stepA = synthA.steps[currentStepIndex];
      const SynthStep& stepB = synthB.steps[currentStepIndex];
      int note = stepA.note;
    786:    case DrumEngineType::Early808:
    787:    case DrumEngineType::TR808:
    790:    case DrumEngineType::TR909:
    793:    case DrumEngineType::TR606:
    805:    case DrumEngineType::Early808:
    808:    case DrumEngineType::TR808:
    811:    case DrumEngineType::TR909:
    814:    case DrumEngineType::TR606:
    23:const char* const kDrumEngineOptions[] = {"808", "909", "606", "808 Early"};
    755:  if (name == "808 early") {
    #!/usr/bin/env bash
    # SPDX-License-Identifier: MIT
    set -euo pipefail
    
    if [[ $# != 2 ]]; then
        echo 'Usage: bash tests/check-scenes.sh /path/to/original.json /path/to/rev3.adv' >&2
        exit 2
    fi
    
    repo="$(cd -- "$(dirname -- "$0")/.." && pwd)"
    scratch="$(mktemp -d)"
    trap 'rm -rf -- "$scratch"' EXIT
    source="$repo/third_party/miniacid"
    "${CXX:-c++}" -std=c++17 -O2 -I"$source" -I"$source/src/dsp" -I"$repo/src/model" \
        "$repo/tests/scene_storage_probe.cpp" "$repo/src/model/scene_session.cpp" \
        "$source"/src/dsp/*.cpp "$source"/{scenes,json_evented}.cpp -o "$scratch/probe"
    XDG_DATA_HOME="$scratch" "$scratch/probe" "$scratch" "$1" "$2"
    echo 'Scene load, import, retry, and recovery checks passed'
    // SPDX-License-Identifier: MIT
    #include "miniacid_engine.h"
    #include "scene_session.h"
    
    #include <cassert>
    #include <filesystem>
    #include <fstream>
    #include <string>
    #include <vector>
    
    namespace {
    using model::SceneSession;
    using T = TB303ParamId;
    using D = DrumAutomationParamId;
    
    void node(AutomationLane& lane, int value) {
        assert(lane.ensureCapacity(1));
        lane.nodeCount = 1;
        lane.enabled = true;
        lane.nodes()[0] = {0, static_cast<uint8_t>(value)};
    }
    
    bool has_label(const AutomationLane& lane, const std::string& name) {
        for (int i = 0; i < lane.optionCount; ++i) {
            if (const char* label = lane.optionLabelAt(i); label && name == label) return true;
    345:        int combo_h = row_h * combo_box_->optionCount();
    ✓ • 0ms

## Activity

    $ rg -n 'hasOptions|DrumEngine|optionCount' third_party/miniacid/src/dsp/miniacid_engine.cpp |tail -68; cat third_party/miniacid/src/dsp/filter.cpp |head -55; rg -n 'ajr-scene-probe|ajr-audition' CMakeLists.txt tests README.md; cmake --build --preset linux-x86-64-dbg; bash tests/compare-rates.sh .local/miniacid
    23:const char* const kDrumEngineOptions[] = {"808", "909", "606", "808 Early"};
    24:constexpr int kDrumEngineOptionCount = sizeof(kDrumEngineOptions) / sizeof(*kDrumEngineOptions);
    68:  int count = param.optionCount();
    82:  if (!lane.hasOptions()) {
    102:    const int count = std::min(param.optionCount(), kAutomationMaxOptions);
    105:    if (!lane.hasOptions()) return;
    118:  for (int i = kLegacySoundOptionCount; i < param.optionCount() && lane.optionCount < kAutomationMaxOptions; ++i) {
    121:    for (int j = 0; j < lane.optionCount; ++j) {
    128:    if (!present) lane.setOptionLabel(lane.optionCount, label);
    142:  if (src->optionCount > 0) {
    144:    int limit = src->optionCount;
    300:  createDrumEngine(DrumEngineType::TR808);
    313:  params[static_cast<int>(MiniAcidParamId::DrumEngine)] =
    314:    Parameter("eng", "", kDrumEngineOptions, kDrumEngineOptionCount, 0);
    498:    case DrumAutomationParamId::DrumEngine:
    499:      return params[static_cast<int>(MiniAcidParamId::DrumEngine)];
    515:      return params[static_cast<int>(MiniAcidParamId::DrumEngine)];
    749:std::vector<std::string> MiniAcid::getAvailableDrumEngines() const {
    750:  return {kDrumEngineOptions, kDrumEngineOptions + kDrumEngineOptionCount};
    753:void MiniAcid::setDrumEngine(const std::string& engineName) {
    756:    if (drumEngineName_ == kDrumEngineOptions[3]) return;
    757:    createDrumEngine(DrumEngineType::Early808);
    758:    drumEngineName_ = kDrumEngineOptions[3];
    761:    createDrumEngine(DrumEngineType::TR909);
    765:    createDrumEngine(DrumEngineType::TR606);
    769:    createDrumEngine(DrumEngineType::TR808);
    776:    params[static_cast<int>(MiniAcidParamId::DrumEngine)],
    779:    params[static_cast<int>(MiniAcidParamId::DrumEngine)].setValue(static_cast<float>(optionIndex));
    783:void MiniAcid::destroyDrumEngine() {
    786:    case DrumEngineType::Early808:
    787:    case DrumEngineType::TR808:
    790:    case DrumEngineType::TR909:
    793:    case DrumEngineType::TR606:
    800:void MiniAcid::createDrumEngine(DrumEngineType type) {
    802:  destroyDrumEngine();
    805:    case DrumEngineType::Early808:
    808:    case DrumEngineType::TR808:
    811:    case DrumEngineType::TR909:
    814:    case DrumEngineType::TR606:
    820:std::string MiniAcid::currentDrumEngineName() const {
    1179:    if (param.hasOptions()) {
    1180:      int options = param.optionCount();
    1183:      } else if (lane.hasOptions()) {
    1199:      if (lane.hasOptions()) {
    1200:        int maxIndex = lane.optionCount > 1 ? lane.optionCount - 1 : 0;
    1224:    if (param.hasOptions()) {
    1225:      int options = param.optionCount();
    1228:      } else if (lane.hasOptions()) {
    1251:    if (paramId == DrumAutomationParamId::DrumEngine) {
    1255:    if (paramId == DrumAutomationParamId::DrumEngine) {
    1259:          setDrumEngine(label);
    1261:          params[static_cast<int>(MiniAcidParamId::DrumEngine)].setValue(paramValue);
    1264:        setParameter(MiniAcidParamId::DrumEngine, paramValue);
    1314:      createDrumEngine(DrumEngineType::TR808);
    1317:      createDrumEngine(DrumEngineType::TR909);
    1320:      createDrumEngine(DrumEngineType::TR606);
    1488:  if (id == MiniAcidParamId::DrumEngine) {
    1493:      setDrumEngine(label);
    1519:  if (id == MiniAcidParamId::DrumEngine) {
    1524:      setDrumEngine(label);
    1669:  const auto drumId = DrumAutomationParamId::DrumEngine;
    1679:  const std::string& drumEngineName = sceneManager_.getDrumEngineName();
    1681:    setDrumEngine(drumEngineName);
    1739:  sceneManager_.setDrumEngineName(drumEngineName_);
    #include "filter.h"
    #include "rate_scaling.h"
    
    #include <math.h>
    
    ChamberlinFilterBase::ChamberlinFilterBase(float sampleRate)
        : _lp(0.0f), _bp(0.0f), _hp(0.0f) {
      setSampleRate(sampleRate);
    }
    
    void ChamberlinFilterBase::reset() {
      _lp = 0.0f;
      _bp = 0.0f;
      _hp = 0.0f;
    }
    
    void ChamberlinFilterBase::setSampleRate(float sr) {
      if (sr <= 0.0f) sr = 44100.0f;
      _sampleRate = sr;
      // Match the small-signal growth of the upstream saturating feedback per second.
      _saturationStep = (scaleDecay(1.3f, sr) - 1.0f) / (1.3f - 1.0f);
    }
    
    void ChamberlinFilterBase::processInternal(float input, float cutoffHz, float resonance) {
      float f = 2.0f * sinf(3.14159265f * cutoffHz / _sampleRate);
      if (!isfinite(f))
        f = 0.0f;
      float q = 1.0f / (1.0f + resonance * 4.0f);
      if (q < 0.06f)
        q = 0.06f;
    
      _hp = input - _lp - q * _bp;
      _bp += f * _hp;
      _lp += f * _bp;
    
      _bp += _saturationStep * (tanhf(_bp * 1.3f) - _bp);
    
      // Keep states bounded to avoid numeric blowups
      const float kStateLimit = 50.0f;
      if (_lp > kStateLimit) _lp = kStateLimit;
      if (_lp < -kStateLimit) _lp = -kStateLimit;
      if (_bp > kStateLimit) _bp = kStateLimit;
      if (_bp < -kStateLimit) _bp = -kStateLimit;
      if (_hp > kStateLimit) _hp = kStateLimit;
      if (_hp < -kStateLimit) _hp = -kStateLimit;
    }
    
    float ChamberlinFilterLp::process(float input, float cutoffHz, float resonance) {
      processInternal(input, cutoffHz, resonance);
      return _lp;
    }
    
    float ChamberlinFilterBp::process(float input, float cutoffHz, float resonance) {
      processInternal(input, cutoffHz, resonance);
      return _bp;
    tests/render-ajr-audition.py:3:"""Render matched parts using the compiled ajr-audition.cpp probe."""
    [0/2] Re-checking globbed directories...
    ninja: no work to do.
    metric                   upstream 22050   ZeroAcid 44100
    loop_s                         1.999819         2.000000
    automation_first_s             0.000000         0.000000
    automation_peak_s              0.994558         0.994558
    automation_peak_hz           978.588320       978.588320
    scene_rms                   4120.821990      4130.820860
    kick_s                         0.663129         0.663129
    pitch_hz                     220.004989       220.004989
    slide_s                        0.105669         0.108073
    echo_s                         0.124989         0.124989
    reflection_s                   0.022766         0.022766
    ✓ • 14.45s

## Activity

    $ p=$(mktemp -d); c++ -std=c++17 -Ithird_party/miniacid -Ithird_party/miniacid/src/dsp -Isrc/model tests/ajr-scene-probe.cpp src/model/scene_session.cpp build/linux-x86-64/Debug/libminiacid_engine.a -o "$p/check" && XDG_DATA_HOME="$p" "$p/check" "$p"; rg -n 'editAutomationLaneDrum|setOptions|setOptionLabel' third_party/miniacid/src/ui/{components,pages} |head -65; python3 - <<'PY'
        import wave,array
        p='dist/direct-download/zeroacid-ajr-comparison'
        with wave.open(p+'.wav') as w:
         a=array.array('h',w.readframes(w.getnframes()))
         for line in open(p+'-labels.txt'):
          x,y,n=line.split(); b=a[round(float(x)*44100):round(float(y)*44100)];print(n,max(map(abs,b)),sum(abs(v)==32767 for v in b))
        PY
    third_party/miniacid/src/ui/components/label_option.h:14:  void setOptions(std::vector<std::string> options);
    third_party/miniacid/src/ui/components/label_option.cpp:16:void LabelOptionComponent::setOptions(std::vector<std::string> options) {
    third_party/miniacid/src/ui/components/combo_box.cpp:30:void ComboBoxComponent::setOptions(std::vector<std::string> options) {
    third_party/miniacid/src/ui/pages/drum_pattern_automation_page.cpp:89:        return mini_acid_.editAutomationLaneDrum(static_cast<DrumAutomationParamId>(param_id));
    third_party/miniacid/src/ui/components/automation_lane_editor.cpp:156:    lane->setOptions(labels, count);
    third_party/miniacid/src/ui/components/combo_box.h:14:  void setOptions(std::vector<std::string> options);
    01-saw 11259 0
    02-square 11832 0
    03-supersaw 20176 0
    04-juno-saw 11045 0
    05-dirty-analog-saw 12266 0
    06-juno-pwm 11488 0
    07-stock-lp-resonance-sweep 11976 0
    08-ajr-lp-resonance-sweep 10130 0
    09-stock-808-clap 15398 0
    10-early-808-clap 22840 0
    11-stock-808-clap-accent 10889 0
    12-early-808-clap-accent 11449 0
    ✓ • 1.91s

## Activity

    $ sed -n '134,176p' third_party/miniacid/src/ui/components/automation_lane_editor.cpp; cat tests/ajr-audition.cpp|head -75; sed -n '37,44p' README.md
      }
      if (node_idx < 0) return false;
      for (int i = node_idx + 1; i < lane->nodeCount; ++i) {
        nodes[i - 1] = nodes[i];
      }
      if (lane->nodeCount > 0) {
        lane->nodeCount -= 1;
      }
      return true;
    }
    
    bool AutomationLaneEditor::addNodeAtCursor() {
      AutomationLane* lane = access_.editLane(param_id_);
      if (!lane) return false;
      const Parameter& param = access_.parameter(param_id_);
      if ((param.hasOptions() || lane->hasOptions()) && !lane->hasOptions()) {
        int count = param.optionCount();
        if (count > kAutomationMaxOptions) count = kAutomationMaxOptions;
        const char* labels[kAutomationMaxOptions]{};
        for (int i = 0; i < count; ++i) {
          labels[i] = param.optionLabelAt(i);
        }
        lane->setOptions(labels, count);
      }
      if (lane->nodeCount >= kAutomationMaxNodes) return false;
      if (!lane->ensureCapacity(lane->nodeCount + 1)) return false;
      AutomationNode* nodes = lane->nodes();
      if (!nodes) return false;
    
      int target_x = cursor_x_;
      uint8_t target_y = cursorValue();
      int same_count = 0;
      for (int i = 0; i < lane->nodeCount; ++i) {
        if (nodes[i].x == target_x) {
          if (nodes[i].y == target_y) return false;
          ++same_count;
        }
      }
      if (same_count >= 2) return false;
    
      int insert_pos = 0;
      while (insert_pos < lane->nodeCount && nodes[insert_pos].x < target_x) {
        ++insert_pos;
    // SPDX-License-Identifier: MIT
    #include "mini_tb303.h"
    #include "mini_drumvoices.h"
    
    #include <cstdio>
    #include <cstdlib>
    #include <cstring>
    
    constexpr int rate = 44100;
    
    void render_voice(int osc, int filter, bool sweep) {
        TB303Voice voice(rate);
        voice.setParameter(TB303ParamId::Oscillator, osc);
    #if !defined(AJR_TAG_REFERENCE)
        voice.setParameter(TB303ParamId::FilterType, filter);
    #endif
        voice.setParameter(TB303ParamId::MainVolume, 1.0f);
        voice.setParameter(TB303ParamId::Cutoff, 830.0f);
        voice.setParameter(TB303ParamId::EnvAmount, 460.0f);
        voice.setParameter(TB303ParamId::EnvDecay, 330.0f);
        voice.setParameter(TB303ParamId::Resonance, 0.40f);
    
        constexpr float notes[] = {110.0f, 164.8138f, 220.0f, 130.8128f};
        constexpr int noteFrames = rate * 2 / 5;
        for (int i = 0; i < 4 * noteFrames; ++i) {
            if (i % noteFrames == 0) voice.startNote(notes[i / noteFrames], (i / noteFrames) % 2 != 0, false);
            if (i % noteFrames == noteFrames * 4 / 5) voice.release();
            if (sweep) {
                voice.setParameter(TB303ParamId::Resonance, 0.05f + 0.8f * i / (4 * noteFrames - 1));
            }
            const float sample = voice.process();
            std::fwrite(&sample, sizeof(sample), 1, stdout);
        }
    }
    
    void render_hit(int sampleRate, bool early, int lane, bool accent) {
    #if defined(EARLY_REFERENCE)
        DrumSynthVoice drums(sampleRate);
    #elif defined(STOCK_REFERENCE)
        TR808DrumSynthVoice drums(sampleRate);
    #else
        TR808DrumSynthVoice drums(sampleRate, early ? TR808DrumSynthVoice::Clap::Early
                                                    : TR808DrumSynthVoice::Clap::Filtered);
    #endif
        using Kit = decltype(drums);
        constexpr void (Kit::*trigger[])(bool) = {
            &Kit::triggerKick, &Kit::triggerSnare, &Kit::triggerHat, &Kit::triggerOpenHat,
            &Kit::triggerMidTom, &Kit::triggerHighTom, &Kit::triggerRim, &Kit::triggerClap,
        };
        constexpr float (Kit::*process[])() = {
            &Kit::processKick, &Kit::processSnare, &Kit::processHat, &Kit::processOpenHat,
            &Kit::processMidTom, &Kit::processHighTom, &Kit::processRim, &Kit::processClap,
        };
        std::srand(12345);
        (drums.*trigger[lane])(accent);
        for (int i = 0; i < sampleRate / 2; ++i) {
            const float sample = (drums.*process[lane])();
            std::fwrite(&sample, sizeof(sample), 1, stdout);
        }
    }
    
    int main(int argc, char** argv) {
        if (argc == 5 && std::strcmp(argv[1], "osc") == 0) {
            render_voice(std::atoi(argv[2]), std::atoi(argv[3]), std::atoi(argv[4]));
        } else if (argc == 6 && std::strcmp(argv[1], "hit") == 0) {
            const int lane = std::atoi(argv[4]);
            if (lane < 0 || lane >= 8) return 2;
            render_hit(std::atoi(argv[2]), std::atoi(argv[3]), lane, std::atoi(argv[5]));
        } else {
            return 2;
        }
    }
    ## ajrAcid sounds
    
    - On **303A Params**, from **saw**, press **T** three times for **juno**. Press **T** again for **analog** and once more for **pwm**. **Shift+T** steps back. Press **Fn+M** twice for **303B Params** and choose a different oscillator there.
    - From the default knob focus on a 303 Params page, press **Fn+C** five times to focus **FLT**. From **lp**, press **Fn+F** three times to select **AJR LP**. The other voice keeps its own filter. On desktop use Right and Up for those Fn arrows.
    - From **303A Params**, press **Fn+M** four times to reach drums, then **Alt+M** for the drum settings. From the initial setting, press **Fn+C** five times to focus **KIT** and **Fn+X** once to wrap from 808 to 808 Early. **808 Early** shares the seven common 808 voices and restores the earlier clap.
    - Use **Ctrl+S** to keep the sound choices. Oscillator, filter, and kit lanes on the automation pages include the new choices. An older scene with no stored filter selector defaults to LP.
    
    ## Scene saves
    ✓ • 0ms

## Activity

    $ sed -n '23,75p' third_party/miniacid/src/dsp/mini_tb303.cpp; rg -n 'ensureCapacity|setOptions|MINIACID_AUTOMATION_POOL' third_party/miniacid/scenes.cpp |head -20; rg -n 'super|str(n?casecmp|cmp)' third_party/miniacid/src/dsp/miniacid_engine.cpp|head -20; rg -n 'filterType|oscType' .local/ajrAcid/scenes.h |tail -8
    } // namespace
    
    TB303Voice::TB303Voice(float sampleRate)
      : sampleRate(sampleRate),
        invSampleRate(0.0f),
        nyquist(0.0f),
        currentFilterTypeIndex(0),
        filter(ChamberlinFilterLp(sampleRate)) {
      setSampleRate(sampleRate);
      reset();
    }
    
    void TB303Voice::reset() {
      initParameters();
      phase = 0.0f;
      junoPhaseA = 0.0f;
      junoPhaseB = 0.5f;
      junoModPhase = 0.0f;
      for (int i = 0; i < kSuperSawOscCount; ++i) {
        float seed = (static_cast<float>(i) + 1.0f) * 0.137f;
        superPhases[i] = seed - floorf(seed);
      }
      freq = 110.0f;
      targetFreq = 110.0f;
      env = 0.0f;
      gate = false;
      accented = false;
      slide = false;
      amp = 0.3f;
      createFilter(0);
      std::visit([](auto& selected) { selected.reset(); }, filter);
    }
    
    void TB303Voice::setSampleRate(float sampleRateHz) {
      if (sampleRateHz <= 0.0f) sampleRateHz = 44100.0f;
      sampleRate = sampleRateHz;
      invSampleRate = 1.0f / sampleRate;
      nyquist = sampleRate * 0.5f;
      slideSpeed = scaleSmoothing(0.001f, sampleRate);
      std::visit([&](auto& selected) { selected.setSampleRate(sampleRate); }, filter);
    }
    
    void TB303Voice::startNote(float freqHz, bool accent, bool slideFlag) {
      slide = slideFlag;
    
      if (!slide) {
        freq = freqHz;
      }
      targetFreq = freqHz;
    
      gate = true;
      accented = accent;
      env = accent ? (currentFilterTypeIndex == kAjrFilterIndex ? 1.7f : 2.0f) : 1.0f;
    37:  bool ensureCapacity(AutomationLane& lane, int needed) {
    151:  if (!lane.ensureCapacity(lane.nodeCount + 1)) return false;
    339:bool AutomationLane::ensureCapacity(int needed) {
    340:  return automationPool().ensureCapacity(*this, needed);
    351:void AutomationLane::setOptions(const char* const* labels, int count) {
    71:    if (optionLabel && std::strcmp(optionLabel, label) == 0) {
    123:      if (saved && std::strcmp(saved, label) == 0) {
    78:  int oscType = 0;
    540:    if (!writeLiteral(",\"oscType\":")) return false;
    541:    if (!writeInt(synthParameters_[i].oscType)) return false;
    ✓ • 0ms

## Assistant

**Rev5 has the three AJR oscillators, the selectable AJR low-pass filter, and a distinct `808 Early` clap. I’d give Imp a focused verification and release round.** The main open question is whether AJR LP at 44.1 kHz retains the resonance character you heard on the ADV at 22.05 kHz.

I reran the upstream rate-comparison suite and the AJR scene probe. Both passed. The scene probe exercised independent voices, legacy sound selections, and save/reopen with different oscillators on A and B. The rev5 `.deb` checksum matched. I also inspected all 12 labeled sections of the comparison WAV: each contains signal, and none reaches the renderer’s clipping ceiling. I haven’t auditioned it on a physical Zero. [Scene probe](/home/rev/dev/zeroacid/tests/ajr-scene-probe.cpp) · [Comparison WAV](/home/rev/dev/zeroacid/dist/direct-download/zeroacid-ajr-comparison.wav) · [Track labels](/home/rev/dev/zeroacid/dist/direct-download/zeroacid-ajr-comparison-labels.txt)

**Three findings are worth handing back to Imp.**

1. **The AJR filter comparison misses the original playback rate.** AJR LP applies `tanh(bp * 1.1)` once per sample. At 44.1 kHz that feedback update runs twice as often as on the ADV. ZeroAcid’s stock filter already compensates for this kind of rate dependence. The AJR audition probe hard-codes 44.1 kHz even when compiled against the tagged fork, so agreement in that test cannot establish fidelity to the released ADV sound. The audible size of the difference still needs measurement. [Filter implementations](/home/rev/dev/zeroacid/third_party/miniacid/src/dsp/filter.cpp) · [Audition probe](/home/rev/dev/zeroacid/tests/ajr-audition.cpp)
2. **A legacy drum automation lane has an edit-time compatibility edge case.** If the shared node pool lacks room to expand an old normalized kit lane, migration leaves it in legacy form. Playback has a fallback for that case. Opening the editor and adding a node, however, installs option labels *before* checking capacity and leaves the existing normalized values in place. Even a failed insertion can change how the old nodes are interpreted. That deserves a regression using a nearly full scene. [Migration and playback](/home/rev/dev/zeroacid/third_party/miniacid/src/dsp/miniacid_engine.cpp:81) · [Editor insertion](/home/rev/dev/zeroacid/third_party/miniacid/src/ui/components/automation_lane_editor.cpp:145)
3. **The release artifacts are ahead of the repeatable verification workflow.** The AJR probes exist, but I had to compile the scene probe manually. The direct-download directory contains a rev5 binary and a rev4 source archive. A matching source snapshot and one documented verification command would make this build much easier to reproduce. [AJR tests](/home/rev/dev/zeroacid/tests) · [Release artifacts](/home/rev/dev/zeroacid/dist/direct-download)

### Prompt for Imp

> Review and finish the rev5 AJR sound integration in the current ZeroAcid working tree. Preserve the existing oscillator and filter IDs, scene compatibility, Zero keymap, and `808 Early` kit. The previous review independently passed the stock rate suite and AJR scene probe. Focus this round on the following gaps.
>
> **1. Validate AJR LP against the released ADV sound.** Extend the audition probe to accept a sample rate for synth renders. Build the reference from `.local/ajrAcid` tag `ajracid-20260116` (`8253209182c2db620ce703db85b43b6c21fe6a33`) and render at its original 22,050 Hz. Render ZeroAcid at 44,100 Hz using the same notes, gate times, cutoff, resonance, envelope, gain, and accent pattern. Include a low-resonance phrase, a high-resonance sweep, and a note release where the filter tail is easy to hear. Compare at matched wall-clock times and a common playback rate. Report levels, resonance behavior, and tail duration with short A/B clips.
> >
> > Investigate the per-sample nonlinear feedback in `AjrLowpass::process`. The stock filter already accounts for rate-dependent feedback. If the native-rate comparison shows a material mismatch, correct the AJR path and show before/after measurements. Keep the tagged behavior at 22,050 Hz and confirm that stock LP/BP/HP still pass their existing checks. If the current AJR implementation already matches closely, retain it and document the evidence.
>
> **2. Make legacy kit automation safe to edit under memory pressure.** Construct a legacy scene with a normalized drum-kit lane whose migration needs more nodes than the shared pool has available. Record the selected kit at every step. Load it, attempt to add a node through the actual automation editor, then play, save, and reopen. A failed edit must preserve the lane representation, nodes, and all 16 kit selections. If capacity can subsequently be freed, verify that a successful edit converts the lane consistently and that `808 Early` is selectable. Fix the mutation order or share a transactional conversion routine as appropriate. Add this regression alongside the existing legacy scene checks.
>
> **3. Make the AJR checks runnable from a clean checkout.** Provide one documented command that builds and runs the AJR scene checks and regenerates the labeled audition. Build assertion-based probes with assertions enabled, or use checks that also execute in Release. Keep scratch scenes in a temporary data directory. The normal app build should work without either `.local` reference checkout. State which optional comparisons require those references.
>
> **4. Verify the controls and deliver matching artifacts.** In the desktop simulator’s clickable Zero keypad, follow the README sequence for `juno`, `analog`, `pwm`, `AJR LP`, and `808 Early`. Save, quit, relaunch, and check both voices and the kit. If a documented press count or focus assumption is wrong, correct it. Produce a distinctly revisioned arm64 package for changed code, its checksum, a matching source snapshot, and updated comparison audio and labels. Report physical Zero results separately. If no device is available, give me the shortest on-device sequence to hear the AJR filter A/B and the stock versus Early clap.

## User

Imp is working on that prompt now. While it does, let's work on improving the UI. The ADV has a much smaller screen running at a lower resolution than the Zero, requiring a simple UI. We have a lot more to work with on the Zero, so let's modernize it. I want it to have a flat, modern look with an appealing aesthetic using a dark mode color sceme with aesthetic pastels used as the color highlights. I like the readability of the bitmap font, but the font also seems rather ugly. What about the Dina font, which might allow us some larger sizes? Give me a prompt for Imp when it's done to improve the UI and make it more visually appealing.

## Assistant

I’ll look at the current rendering and font paths and check which Dina sizes are available, so the prompt gives Imp a design that fits the Zero’s screen.

## Activity

    $ cat third_party/miniacid/src/ui/ui_colors.h |head -95; rg -n 'font|Font' src/view/canvas_gfx.cpp |head -45; ls screenshot |tail -12; rg -n 'fontHeight|textWidth|kTitleHeight' third_party/miniacid/src/ui/miniacid_display.cpp|head -30
    #pragma once
    
    #include "display.h"
    
    inline constexpr IGfxColor COLOR_WHITE = IGfxColor(0xFFFFFF);
    inline constexpr IGfxColor COLOR_BLACK = IGfxColor(0x000000);
    inline constexpr IGfxColor COLOR_GRAY = IGfxColor(0x202020);
    inline constexpr IGfxColor COLOR_LIGHT_GRAY = IGfxColor(0x303030);
    inline constexpr IGfxColor COLOR_LIGHTER_GRAY = IGfxColor(0x808080);
    inline constexpr IGfxColor COLOR_DARKER = IGfxColor(0x101010);
    inline constexpr IGfxColor COLOR_WAVE = IGfxColor(0x00FF90);
    inline constexpr IGfxColor COLOR_PANEL = IGfxColor(0x181818);
    inline constexpr IGfxColor COLOR_ACCENT = IGfxColor(0xFFB000);
    inline constexpr IGfxColor COLOR_SLIDE = IGfxColor(0x0090FF);
    inline constexpr IGfxColor COLOR_303_NOTE = IGfxColor(0x00606F);
    inline constexpr IGfxColor COLOR_STEP_HILIGHT = IGfxColor(0xFFFFFF);
    inline constexpr IGfxColor COLOR_DRUM_KICK = IGfxColor(0xB03030);
    inline constexpr IGfxColor COLOR_DRUM_SNARE = IGfxColor(0x7090FF);
    inline constexpr IGfxColor COLOR_DRUM_HAT = IGfxColor(0xB0B0B0);
    inline constexpr IGfxColor COLOR_DRUM_OPEN_HAT = IGfxColor(0xE3C14B);
    inline constexpr IGfxColor COLOR_DRUM_MID_TOM = IGfxColor(0x7DC7FF);
    inline constexpr IGfxColor COLOR_DRUM_HIGH_TOM = IGfxColor(0x9AE3FF);
    inline constexpr IGfxColor COLOR_DRUM_RIM = IGfxColor(0xFF7D8D);
    inline constexpr IGfxColor COLOR_DRUM_CLAP = IGfxColor(0xFFC1E0);
    inline constexpr IGfxColor COLOR_LABEL = IGfxColor(0xCCCCCC);
    inline constexpr IGfxColor COLOR_MUTE_BACKGROUND = IGfxColor::Purple();
    inline constexpr IGfxColor COLOR_GRAY_DARKER = IGfxColor(0x202020);
    inline constexpr IGfxColor COLOR_KNOB_1 = IGfxColor::Orange();
    inline constexpr IGfxColor COLOR_KNOB_2 = IGfxColor::Cyan();
    inline constexpr IGfxColor COLOR_KNOB_3 = IGfxColor::Magenta();
    inline constexpr IGfxColor COLOR_KNOB_4 = IGfxColor::Green();
    inline constexpr IGfxColor COLOR_KNOB_5 = IGfxColor::Blue();
    inline constexpr IGfxColor COLOR_KNOB_6 = IGfxColor::Red();
    inline constexpr IGfxColor COLOR_KNOB_CONTROL = IGfxColor::Yellow();
    inline constexpr IGfxColor COLOR_STEP_SELECTED = IGfxColor::Orange();
    inline constexpr IGfxColor COLOR_PATTERN_SELECTED_FILL = IGfxColor::Blue();
    inline constexpr IGfxColor WAVE_COLORS[] = {
      COLOR_WAVE,
      IGfxColor::Cyan(),
      IGfxColor::Magenta(),
      IGfxColor::Yellow(),
      IGfxColor::White(),
    };
    inline constexpr int NUM_WAVE_COLORS = static_cast<int>(sizeof(WAVE_COLORS) / sizeof(WAVE_COLORS[0]));
    4:#include "fonts/Adafruit5x7.h"
    136:            y += kFont5x7GlyphHeight;
    140:        const auto& bitmap = kFont5x7[c - 0x20];
    146:        cursor += kFont5x7GlyphWidth;
    158:            line += adafruit_5x7::kFont5x7GlyphWidth;
    164:int CanvasGfx::fontHeight() const {
    165:    return adafruit_5x7::kFont5x7GlyphHeight;
    app-simulator-dark-darwin.png
    app-simulator-light-darwin.png
    darwin_screenshot.png
    linux_screenshot.png
    win_screenshot.png
    zeroacid-bass-editor.png
    zeroacid-bass-rev3.png
    zeroacid-drums-rev3.png
    zeroacid-playing-light.png
    zeroacid-song-editor.png
    zeroacid-song-rev3.png
    zeroacid-stopped-dark.png
    77:    hint_->setBoundaries(Rect(x, y, w, gfx.fontHeight()));
    113:    int text_width = textWidth(gfx, buf);
    214:    int kTitleHeight = 11;
    215:    auto title_h = kTitleHeight;
    216:    auto headerRect = Rect(content_x, content_y, content_w, kTitleHeight);
    227:    int pagesHintWidth = textWidth(gfx_, "[< 0/0 >]");
    265:      int indicator_y = headerRect.y + (kTitleHeight - indicator_size) / 2;
    290:    int x = (gfx_.width() - textWidth(gfx_, text)) / 2;
    297:  const int line = gfx_.fontHeight() + 3;
    ✓ • 0ms

## Activity

    Searched the web for Dina bitmap font official 8 9 10 point license donationcoder Dina font Jorgen

## Assistant

**I’d use Dina and give the extra pixels to the things you read while playing:** the selected note, parameter value, kit name, and transport state. Going from 240×135 to 320×170 gives ZeroAcid about **68% more pixels**, but only 35 extra rows. A larger font everywhere would spend that space quickly. Dina is a good fit because it has native bitmap sizes in 6, 8, 9, and 10 pt, with bold faces at the larger sizes. Its author specifically designed it to distinguish characters like `0/O` and `1/I/l`. The 2.93 distribution includes BDF sources suitable for conversion to the app’s canvas renderer. [Dina 2.93 release and font details](https://www.donationcoder.com/forum/index.php?topic=36049.0)

### Prompt for Imp

> After finishing the current audio verification round, redesign ZeroAcid’s instrument UI for the **320×170 Cardputer Zero**. I want a flat, modern dark interface with restrained pastel highlights, crisp Dina bitmap typography, and clear feedback while playing. Build this on the latest working tree, including the AJR sounds and Zero keyboard mappings.
>
> **Start with the bass pattern editor and drum sequencer.** Capture a before screenshot of each, then implement the new design on those two pages first. They present different challenges: a bass step needs a readable note, accent, and slide; the drum grid needs eight lanes and sixteen steps visible together. Use both pages to settle the typography, spacing, and state indicators, then carry those decisions through the rest of the instrument.
>
> **Use Dina at native bitmap sizes.** Bring in the official Dina 2.93 BDF assets needed for the chosen faces, preserve the author’s notice, and bundle the required glyph data so a clean Linux or Zero install renders identically. The existing `CanvasGfx` draws, measures, and advances everything using the Adafruit 5×7 constants. Update those paths together so each face has an accurate width, baseline, and line height. Audit fixed-height assumptions such as the 11-pixel page header. Compare native Dina sizes in actual 320×170 screenshots: try compact regular for drum labels and hints, a more readable regular face for notes and controls, and bold for the active value or page title. Choose by measured pixel fit. Check strings like `C#4`, `100 BPM`, `AJR LP`, and `808 Early`. [Dina source](https://www.donationcoder.com/forum/index.php?topic=36049.0)
>
> **Give color a consistent musical meaning.** Start with deep charcoal `#171922`, a slightly lighter panel `#232632`, warm off-white text `#ECEAF0`, and muted lavender-gray labels `#A9A9BB`. Try lavender `#C5B5F4` for bass A, powder blue `#A9CAEF` for bass B, peach `#F2BC9F` for drums, mint `#9CDEC4` for playback, and rose `#F3A6B8` for recording. Treat these as starting colors and check them after RGB565 conversion. Use dark ink inside bright pastel fills. Keep idle cells quiet so active notes and hits are obvious. Centralize these roles and replace hard-coded primary colors in the page and component draw calls. The current palette is in `third_party/miniacid/src/ui/ui_colors.h`.
>
> **Make three states readable at a glance: what exists, what I’m editing, and what’s sounding.** On the bass grid, use a filled cell for a programmed note, a crisp outline or corner brackets for the edit cursor, and a slim mint playhead marker along the top edge. Give accent and slide distinct marks that can coexist. On drums, group the sixteen columns into four beats with subtle spacing or dividers. Keep all eight lane labels visible and align them to their rows. The critical case is a focused, accented hit under the moving playhead: I should still be able to identify all three states. Give muted parts a recognizable mark as well as reduced emphasis.
>
> **Spend space where the player looks.** Give the header a stable page title and compact transport area. Keep BPM and recording state stationary as values change. On the 303 parameter page, align the four primary controls with their physical `D/Z`, `F/X`, `G/C`, `H/V` columns. Give the focused control a clearly readable value and unit. On Song, distinguish the playing row from the edit cell even when they overlap. Carry the same styling into automation, waveform, Project, contextual help, dialogs, and save/record notifications. Use simple surfaces, alignment, and whitespace; reserve strong outlines for keyboard focus. Keep contextual hints short enough that the grid stays dominant.
>
> **Verify it as a playing instrument.** Use the existing LVGL canvas and input routes. Exercise the simulator through its Zero keypad while playback runs: edit a bass note, toggle a drum accent, change to AJR LP and 808 Early, edit automation, open help, and start/stop recording. Look for clipped text, ambiguous focus, shifting labels, and overlays that hide the selected value. Compare redraw time and audio missing-frame counts with the pre-redesign build under the same busy scene. The editor currently draws while holding the engine lock, so cache glyphs or static drawing work if the new design increases contention.
>
> **Deliver an installable visual review.** Provide the new arm64 `.deb` and checksum, native-resolution before/after images for bass and drums, and current screenshots of 303 Params, Song, and an automation or Project dialog. Include one screenshot where focus and playhead coincide, and one with recording active. Report the Dina faces and actual pixel metrics you chose, what you verified in the simulator, and what still needs judgment on the physical LCD. My first device check will be whether I can find the playhead, read the selected note, and tell which drum lanes are muted while the pattern runs.

## User

ajrAcid had quite a few extra features for duplicating rows, transposition, rotating patterns. Have we ported those features over? If not - give me a prompt to port them over to zeroAcid.

## Assistant

I’ll compare the tagged ajrAcid pattern handlers with ZeroAcid’s current keyboard routes, including what happens when a step grid has focus.

## Activity

    $ rg -in 'transpos|rotat|duplicate|last.note|half|alt\+d|alt\+f' README.md third_party/miniacid/src/ui/{pages/*pattern*cpp,pages/drum_sequencer_page.cpp,help_dialog_frames.h} |head -95; rg -n 'case .[dcfv].|event.alt|event.repeat' third_party/miniacid/src/ui/miniacid_display.cpp|head -50
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:109:  void transposePattern(int semitoneDelta);
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:110:  void rotatePattern(int stepDelta);
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:120:  int last_note_;
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:138:    last_note_(-1) {
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:327:  if (last_note_ < MiniAcid::kMin303Note) return false;
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:329:    int delta = last_note_ - MiniAcid::kMin303Note;
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:344:    last_note_ = note;
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:348:void NotesPatternEditPage::transposePattern(int semitoneDelta) {
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:360:void NotesPatternEditPage::rotatePattern(int stepDelta) {
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:537:      transposePattern(1);
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:541:      transposePattern(-1);
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:545:      rotatePattern(1);
    third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:549:      rotatePattern(-1);
    47:  if (event.alt)
    352:    if (event.alt && !event.ctrl && !event.meta &&
    460:    if (event.alt)
    482:    if (lowerKey == 'k' && !(event.alt || event.ctrl || event.meta))
    488:    if (lowerKey == 'l' && !(event.alt || event.ctrl || event.meta))
    558:  if (event.repeat && !canRepeat(event)) return true;
    ✓ • 0ms

## Activity

    $ for f in pattern_edit_page drum_sequencer_page; do for src in fork zero; do if [[ $src == fork ]]; then git -C .local/ajrAcid show ajracid-20260116:src/ui/pages/$f.cpp; else cat third_party/miniacid/src/ui/pages/$f.cpp; fi | rg -in -C 2 'transposePattern\(|rotatePattern\(|duplicate|copyFirst|shiftDrum|shiftPattern|last.entered' |tail -100; done; done
    249-}
    250-
    251:void PatternEditPage::transposePattern(int semitoneDelta) {
    252-  if (semitoneDelta == 0) return;
    253-  const int8_t* notes = mini_acid_.pattern303Steps(voice_index_);
    --
    261-}
    262-
    263:void PatternEditPage::rotatePattern(int delta) {
    264-  if (delta == 0) return;
    265-  int current_notes[SEQ_STEPS];
    --
    316-}
    317-
    318:void PatternEditPage::copyFirstHalfToSecondHalf() {
    319-  int current_notes[SEQ_STEPS];
    320-  bool current_accent[SEQ_STEPS];
    --
    556-  }
    557-  case 'g': { // transpose up by semitone
    558:    transposePattern(+1);
    559-    return true;
    560-  }
    561-  case 'b': { // transpose down by semitone
    562:    transposePattern(-1);
    563-    return true;
    564-  }
    565-  case 'h': { // forward/right rotation
    566:    rotatePattern(+1);
    567-    return true;
    568-  }
    569-  case 'n': { // backward/left rotation
    570:    rotatePattern(-1);
    571-    return true;
    572-  }
    573-  case '\'': { // copy steps 0-7 into 8-15
    574:    copyFirstHalfToSecondHalf();
    575-    return true;
    576-  }
    107-  bool setStepNoteFromRemembered(int step);
    108-  void captureRememberedNote(int step);
    109:  void transposePattern(int semitoneDelta);
    110:  void rotatePattern(int stepDelta);
    111-
    112-  IGfx& gfx_;
    --
    346-}
    347-
    348:void NotesPatternEditPage::transposePattern(int semitoneDelta) {
    349-  if (semitoneDelta == 0) return;
    350-  const int8_t* notes = mini_acid_.pattern303Steps(voice_index_);
    --
    358-}
    359-
    360:void NotesPatternEditPage::rotatePattern(int stepDelta) {
    361-  if (stepDelta == 0) return;
    362-  int delta = stepDelta % SEQ_STEPS;
    --
    535-    char lowerKey = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
    536-    if (lowerKey == 'd') {
    537:      transposePattern(1);
    538-      return true;
    539-    }
    540-    if (lowerKey == 'c') {
    541:      transposePattern(-1);
    542-      return true;
    543-    }
    544-    if (lowerKey == 'f') {
    545:      rotatePattern(1);
    546-      return true;
    547-    }
    548-    if (lowerKey == 'v') {
    549:      rotatePattern(-1);
    550-      return true;
    551-    }
    184- void withAudioGuard(const std::function<void()>& fn);
    185-
    186: void rotatePattern(int delta);            // +1 = forward/right, -1 = backward/left
    187: void transposePattern(int instrumentDelta); // +1 = up, -1 = down (voice cycling)
    188: void copyFirstHalfToSecondHalf();
    189-
    190- MiniAcid& mini_acid_;
    --
    413-
    414-// === New helpers ===
    415:void DrumSequencerMainPage::rotatePattern(int delta) {
    416- if (delta == 0) return;
    417- bool current_hits[NUM_DRUM_VOICES][SEQ_STEPS];
    --
    481-}
    482-
    483:void DrumSequencerMainPage::transposePattern(int instrumentDelta) {
    484- if (instrumentDelta == 0) return;
    485- bool current_hits[NUM_DRUM_VOICES][SEQ_STEPS];
    --
    540-}
    541-
    542:void DrumSequencerMainPage::copyFirstHalfToSecondHalf() {
    543- bool current_hits[NUM_DRUM_VOICES][SEQ_STEPS];
    544- bool current_accents_v[NUM_DRUM_VOICES][SEQ_STEPS];
    --
    755- // === Updated shortcuts ===
    756- case 'h': { // forward/right rotation
    757:  rotatePattern(+1);
    758-  return true;
    759- }
    760- case 'n': { // backward/left rotation
    761:  rotatePattern(-1);
    762-  return true;
    763- }
    764- case 'g': { // transpose instruments up
    765:  transposePattern(+1);
    766-  return true;
    767- }
    768- case 'b': { // transpose instruments down
    769:  transposePattern(-1);
    770-  return true;
    771- }
    772- case '\'': { // copy steps 0-7 into 8-15
    773:  copyFirstHalfToSecondHalf();
    774-  return true;
    775- }
    ✓ • 0ms

## Activity

    $ rg -in 'rotate|shift|transpose|copy|duplicate|alt|accent' third_party/miniacid/src/ui/pages/drum_sequencer_page.cpp |head -48; git -C .local/ajrAcid show ajracid-20260116:src/ui/pages/drum_sequencer_page.cpp | sed -n '491,535p'; rg -n 'struct DrumPatternSet|accents\[' third_party/miniacid/scenes.h |head -20; rg -n 'case .d.|case .g.|case .r.' src/app/desktop_virtual_keypad.cpp|head
    45:    std::function<void(int step)> onToggleAccent;
    67:    if (ui_event.y >= layout.accent_y && ui_event.y < layout.accent_bottom) {
    68:      if (callbacks_.onToggleAccent) {
    69:        callbacks_.onToggleAccent(step);
    93:    const bool* accents = mini_acid_.patternDrumAccentSteps();
    101:    gfx.drawText(layout.bounds_x, layout.accent_y, "ACC");
    117:      if (accents[step]) {
    119:        gfx.fillRect(mid - 2, layout.accent_y + 4, 5, 2, COLOR_DRUM);
    120:        gfx.fillRect(mid - 1, layout.accent_y + 3, 3, 4, COLOR_DRUM);
    122:        gfx.fillRect(cx + 2, layout.accent_y + 5, tileWidth - 4, 1, COLOR_DIVIDER);
    125:        gfx.fillRect(cx, layout.accent_y, tileWidth, 2, COLOR_PLAY);
    135:        if (hit && accents[step]) {
    161:    int accent_y = 0;
    162:    int accent_h = 0;
    163:    int accent_bottom = 0;
    164:    int accent_gap = 0;
    184:    layout.accent_h = 10;
    185:    layout.accent_gap = 1;
    186:    if (layout.bounds_h < (NUM_DRUM_VOICES * 3 + layout.accent_h + layout.accent_gap)) {
    187:      layout.accent_h = 3;
    188:      layout.accent_gap = 1;
    190:    layout.accent_y = layout.bounds_y;
    191:    layout.accent_bottom = layout.accent_y + layout.accent_h;
    193:    layout.grid_y = layout.bounds_y + layout.accent_h + layout.accent_gap;
    194:    layout.grid_h = layout.bounds_h - (layout.accent_h + layout.accent_gap);
    428:  callbacks.onToggleAccent = [this](int step) {
    430:    withAudioGuard([&]() { mini_acid_.toggleDrumAccentStep(step); });
    578:      case MINIACID_APP_EVENT_COPY: {
    594:        const bool* accents = mini_acid_.patternDrumAccentSteps();
    596:          g_drum_pattern_clipboard.pattern.accents[i] = accents[i];
    620:        const bool* current_accents = mini_acid_.patternDrumAccentSteps();
    631:            if (current_accents[i] != src.accents[i]) {
    632:              mini_acid_.setDrumAccentStep(i, src.accents[i]);
    726:      withAudioGuard([&]() { mini_acid_.toggleDrumAccentStep(step); });
    768:    gfx.drawText(x + 72, body_y, "Enter Hit  W Accent");
    991:  Rect bounds = getBoundaries().copy();
      mini_acid_.patternOpenHatSteps(),
      mini_acid_.patternMidTomSteps(),
      mini_acid_.patternHighTomSteps(),
      mini_acid_.patternRimSteps(),
      mini_acid_.patternClapSteps()
     };
     const bool* acc_src[NUM_DRUM_VOICES] = {
      mini_acid_.patternKickAccentSteps(),
      mini_acid_.patternSnareAccentSteps(),
      mini_acid_.patternHatAccentSteps(),
      mini_acid_.patternOpenHatAccentSteps(),
      mini_acid_.patternMidTomAccentSteps(),
      mini_acid_.patternHighTomAccentSteps(),
      mini_acid_.patternRimAccentSteps(),
      mini_acid_.patternClapAccentSteps()
     };
     for (int v = 0; v < NUM_DRUM_VOICES; ++v) {
      for (int i = 0; i < SEQ_STEPS; ++i) {
        current_hits[v][i] = hits_src[v][i];
        current_accents_v[v][i] = acc_src[v][i];
      }
     }
     bool target_hits[NUM_DRUM_VOICES][SEQ_STEPS];
     bool target_accents_v[NUM_DRUM_VOICES][SEQ_STEPS];
     for (int v = 0; v < NUM_DRUM_VOICES; ++v) {
      int srcVoice;
      if (instrumentDelta > 0) {
        srcVoice = (v + 1) % NUM_DRUM_VOICES; // up: content from next voice wraps into current
      } else {
        srcVoice = (v - 1 + NUM_DRUM_VOICES) % NUM_DRUM_VOICES; // down: content from previous voice
      }
      for (int i = 0; i < SEQ_STEPS; ++i) {
        target_hits[v][i] = current_hits[srcVoice][i];
        target_accents_v[v][i] = current_accents_v[srcVoice][i];
      }
     }
     withAudioGuard([&]() {
      for (int v = 0; v < NUM_DRUM_VOICES; ++v) {
        for (int i = 0; i < SEQ_STEPS; ++i) {
          if (current_hits[v][i] != target_hits[v][i]) {
            mini_acid_.toggleDrumStep(v, i);
          }
          bool desiredAccentV = target_accents_v[v][i] && target_hits[v][i];
          if (current_accents_v[v][i] != desiredAccentV) {
            mini_acid_.setDrumAccentStep(v, i, desiredAccentV);
    131:struct DrumPatternSet {
    134:  bool accents[DrumPattern::kSteps]{};
    596:        if (!writeBool(bank.patterns[p].accents[i])) return false;
    191:        case 'd':
    ✓ • 0ms

## Assistant

**Partially.** Both bass editors already support whole-pattern transposition and rotation. The missing pieces are **half-pattern duplication on bass and drums**, plus **rotation and instrument-row shifting on drums**.

| ajrAcid operation | ZeroAcid bass patterns | ZeroAcid drum patterns |
|---|---|---|
| Transpose up/down | `Alt+D` / `Alt+C` moves notes up/down one semitone | Missing. In ajrAcid this moves hits up/down one instrument row, with wraparound. |
| Rotate right/left | `Alt+F` / `Alt+V` moves the pattern one step | Missing |
| Duplicate first half into second half | Missing | Missing. Existing copy/paste copies the **whole pattern**. |

I checked the current page handlers against tag `ajracid-20260116`. One important difference is that ZeroAcid uses **one shared drum accent per step**, while the fork’s transform code addresses accents per voice. That affects how Imp should port the drum operations. This was a source review; I didn’t exercise the shortcuts on hardware. [Bass handlers](/home/rev/dev/zeroacid/third_party/miniacid/src/ui/pages/pattern_edit_page.cpp:535) · [Drum handlers](/home/rev/dev/zeroacid/third_party/miniacid/src/ui/pages/drum_sequencer_page.cpp:578) · [Drum pattern model](/home/rev/dev/zeroacid/third_party/miniacid/scenes.h:131)

### Prompt for Imp

> Finish the ajrAcid pattern-editing shortcuts in the current ZeroAcid working tree. Use `git show ajracid-20260116:src/ui/pages/pattern_edit_page.cpp` and the corresponding `drum_sequencer_page.cpp` in `.local/ajrAcid` as behavioral references. Integrate with the current Zero UI and scene model.
>
> **Keep the existing bass transforms.** Both 303 pattern pages already use `Alt+D/C` for whole-pattern semitone up/down and `Alt+F/V` for time rotation right/left. Verify those operations on both voices, including rests, slides, accents, note-range boundaries, and step 16 wrapping to step 1. Reuse those bindings for the analogous drum operations so a player can learn one set of gestures.
>
> **Add half-pattern duplication on bass and drums.** Copy steps **1–8 over steps 9–16** of the currently edited pattern, leaving the source half intact. On bass, copy the complete note/rest, accent, and slide state. On drums, copy all eight hit rows and the shared accent row, including empty steps so old destination hits disappear. Perform the operation directly so the player’s copy/paste clipboard survives. Use **`Alt+R`** as the proposed Zero shortcut for “repeat first half,” after checking current bindings for collisions. Keep the fork’s apostrophe as an alias if it is unclaimed in these editors. Show the action in help as **`1–8 → 9–16`** or an equally clear label supported by the font.
>
> **Add both drum transforms.** `Alt+F/V` rotates the entire 16-step drum pattern right/left with wraparound. Move every hit row and the shared accent row together. `Alt+D/C` shifts all hit content up/down one instrument row with wraparound, preserving its time position. “Up” moves snare content into kick and wraps kick content into clap. Keep the shared accent row in place for this vertical operation. Preserve kit choice, mutes, automation lanes, song assignments, other patterns, and the edit cursor.
>
> **Make the commands predictable while playing.** Apply each transform as one edit through the existing engine access path so playback sees a complete pattern. Match the current bass editor’s focus and repeat behavior for corresponding commands. Duplication should fire once per press. Scope the shortcuts to the main note and drum pattern editors; verify that scene-name entry, help dialogs, automation, and drum settings retain their own controls. Add the shortcuts to contextual help and the README without crowding the performance screen.
>
> **Verify with an asymmetric pattern.** Put distinct notes or hits on steps 1, 8, 9, and 16, with different accents and slides. Check duplication overwrites the destination exactly. Check that right then left restores the original, as does drum-row up then down. Verify another pattern and the other 303 voice are untouched. Exercise the actual Zero keypad route in the simulator during playback, then save, quit, and reopen to confirm the transformed pattern persists. Deliver the updated arm64 `.deb`, checksum, and a short physical-keyboard audition sequence.

## User

Imp has finished with it's last change. Next, let's discuss feasibility of some new features I'd like to add:

1. USB Audio Out: from the Zero to another device
2. USB MIDI In Support: Support recieving MIDI events that play notes and use MIDI CC messages to change the settings of all synth parameters via a USB MIDI connect. I'm thinking 303 #1 will recieve on Channel 1, 303 #2 on Channel 2, Drums on Channel 10.
3. USB MIDI Out support
4. Setup page: I'd like a setup page that allows us to configure MIDI settings and other parameters. Toggle MIDI Input on/off, toggle MIDI Outut on/off, change what channel each synth and drum track sends and recieves from, toggle USB Audio Out on/off.
5. Support a config file that allows us to configure hotkeys; this will be handy as a reference to users. We should store a default in /etc and copy it to the user's homedirectory. I'm thinking we call it .zeroacid.conf
6. The original miniAcid supported the use of the M5Stack 8Encoder - which connects via Grove/i2c to control synth parameters for the two 303 engines.

If these are all feasibile - give me a prompt for Imp to implement.

## Assistant

I’ll check the Zero’s USB roles and Grove interface against the current app, since sending audio to a computer and sending it to a USB audio interface require different hardware support.

## Activity

    $ rg -n 'config|pulse|render|try_render' src/app/app.cpp src/platform/pattern_playback.cpp |head -40; cat .local/miniacid/miniacid_encoder8.cpp|head -95; rg -n 'enum class TB303ParamId|startNote|release|advanceStep' third_party/miniacid/src/dsp/{mini_tb303.h,miniacid_engine.cpp}|head -25; ls .cache/sdk_bsp-src/usr/include/alsa 2>/dev/null |head
    src/platform/pattern_playback.cpp:71:void render(void* source, Uint8* output, int bytes) {
    src/platform/pattern_playback.cpp:86:            requested.callback = render;
    src/platform/pattern_playback.cpp:118:void render(ma_device* device, void* output, const void*, ma_uint32 frames) {
    src/platform/pattern_playback.cpp:125:        const ma_backend backend = ma_backend_pulseaudio;
    src/platform/pattern_playback.cpp:126:        auto context = ma_context_config_init();
    src/platform/pattern_playback.cpp:127:        context.pulse.pApplicationName = "ZeroAcid";
    src/platform/pattern_playback.cpp:133:        auto config = ma_device_config_init(ma_device_type_playback);
    src/platform/pattern_playback.cpp:134:        config.sampleRate = SAMPLE_RATE;
    src/platform/pattern_playback.cpp:135:        config.playback.format = ma_format_s16;
    src/platform/pattern_playback.cpp:136:        config.playback.channels = 1;
    src/platform/pattern_playback.cpp:137:        config.periodSizeInFrames = kPeriodFrames;
    src/platform/pattern_playback.cpp:138:        config.periods = 3;
    src/platform/pattern_playback.cpp:139:        config.pulse.pStreamNamePlayback = "ZeroAcid";
    src/platform/pattern_playback.cpp:140:        config.dataCallback = render;
    src/platform/pattern_playback.cpp:141:        config.pUserData = &queue;
    src/platform/pattern_playback.cpp:142:        ma_result result = ma_device_init_ex(&backend, 1, &context, &config, &device_);
    src/platform/pattern_playback.cpp:218:                    !pattern_.try_render(block.data(), block.size())) break;
    src/app/app.cpp:9:#include "application_config.h"
    src/app/app.cpp:63:std::string writable_config_path() {
    src/app/app.cpp:67:    if (const char* xdg_config_home = std::getenv("XDG_CONFIG_HOME")) {
    src/app/app.cpp:68:        const std::filesystem::path root(xdg_config_home);
    src/app/app.cpp:76:            return (root / ".config" / "zeroacid" / "zeroacid.conf").string();
    src/app/app.cpp:233:    const std::string user_config_path = writable_config_path();
    src/app/app.cpp:234:    std::string loaded_config_path = APP_CONFIG_FILE;
    src/app/app.cpp:235:    if (user_config_path != APP_CONFIG_FILE) {
    src/app/app.cpp:237:        if (std::filesystem::is_regular_file(user_config_path, filesystem_error)) {
    src/app/app.cpp:238:            loaded_config_path = user_config_path;
    src/app/app.cpp:242:    ApplicationConfig config;
    src/app/app.cpp:243:    std::string config_error;
    src/app/app.cpp:244:    if (load_application_config(loaded_config_path, config, config_error)) {
    src/app/app.cpp:245:        view_model.set_dark_mode(config.dark_mode);
    src/app/app.cpp:246:        LOG_INFO("loaded config: {} (dark_mode={})",
    src/app/app.cpp:247:                 loaded_config_path,
    src/app/app.cpp:248:                 config.dark_mode ? "yes" : "no");
    src/app/app.cpp:250:        LOG_WARN("failed to load config {}: {}; using defaults", loaded_config_path, config_error);
    #include <algorithm>
    #include <cmath>
    
    #include <M5Cardputer.h>
    
    #include "miniacid_encoder8.h"
    #include "display.h"
    
    namespace {
    
    static constexpr uint32_t LED_COLOR_CUTOFF = IGfxColor::Orange().color24();
    static constexpr uint32_t LED_COLOR_RESONANCE = IGfxColor::Cyan().color24();
    static constexpr uint32_t LED_COLOR_ENV_AMOUNT = IGfxColor::Magenta().color24();
    static constexpr uint32_t LED_COLOR_ENV_DECAY = IGfxColor::Green().color24();
    
    }  // namespace
    
    const Encoder8Miniacid::EncoderParam Encoder8Miniacid::kEncoderParams[Encoder8Miniacid::kEncoderCount] = {
        {TB303ParamId::Cutoff,    0, LED_COLOR_CUTOFF},
        {TB303ParamId::Resonance, 0, LED_COLOR_RESONANCE},
        {TB303ParamId::EnvAmount, 0, LED_COLOR_ENV_AMOUNT},
        {TB303ParamId::EnvDecay,  0, LED_COLOR_ENV_DECAY},
        {TB303ParamId::Cutoff,    1, LED_COLOR_CUTOFF},
        {TB303ParamId::Resonance, 1, LED_COLOR_RESONANCE},
        {TB303ParamId::EnvAmount, 1, LED_COLOR_ENV_AMOUNT},
        {TB303ParamId::EnvDecay,  1, LED_COLOR_ENV_DECAY},
    };
    
    Encoder8Miniacid::Encoder8Miniacid(MiniAcid& miniAcid)
        : sensor_(),
          sensor_initialized_(false),
          initial_values_sent_(false),
          miniAcid_(miniAcid) {}
    
    void Encoder8Miniacid::initialize() {
      sensor_initialized_ = sensor_.begin(&Wire, ENCODER_ADDR, G2, G1, 100000UL);
      initial_values_sent_ = false;
    }
    
    void Encoder8Miniacid::update() {
      if (!sensor_initialized_) return;
    
      if (!initial_values_sent_) {
        setInitialColors();
        initial_values_sent_ = true;
      }
    
      for (int i = 0; i < kEncoderCount; i++) {
        int inc_value = sensor_.getIncrementValue(i);
        if (inc_value != 0) {
          const EncoderParam& enc = kEncoderParams[i];
          miniAcid_.adjust303Parameter(enc.param, inc_value, enc.voice);
          setLedFromParam(i);
        }
      }
    }
    
    void Encoder8Miniacid::setInitialColors() {
      for (int i = 0; i < kEncoderCount; i++) {
        setLedFromParam(i);
      }
    }
    
    void Encoder8Miniacid::setLedFromParam(int encoderIndex) {
      if (encoderIndex < 0 || encoderIndex >= kEncoderCount) return;
      const EncoderParam& enc = kEncoderParams[encoderIndex];
      float norm = miniAcid_.parameter303(enc.param, enc.voice).normalized();
      uint32_t color = applyBrightness(enc.baseColor, norm);
      sensor_.setLEDColor(encoderIndex, color);
    }
    
    uint32_t Encoder8Miniacid::applyBrightness(uint32_t baseColor, float normalized) const {
      float clamped = std::clamp(normalized, 0.0f, 1.0f);
      static const float kLogNorm = 1.0f / static_cast<float>(std::log1p(9.0));
      float brightness = static_cast<float>(std::log1p(clamped * 9.0f)) * kLogNorm;
      uint8_t r = static_cast<uint8_t>(std::round(((baseColor >> 16) & 0xff) * brightness));
      uint8_t g = static_cast<uint8_t>(std::round(((baseColor >> 8) & 0xff) * brightness));
      uint8_t b = static_cast<uint8_t>(std::round((baseColor & 0xff) * brightness));
      return (static_cast<uint32_t>(r) << 16) |
             (static_cast<uint32_t>(g) << 8) |
             static_cast<uint32_t>(b);
    }
    third_party/miniacid/src/dsp/miniacid_engine.cpp:400:  voice303.release();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:401:  voice3032.release();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1321:void MiniAcid::advanceStep() {
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1372:    voice303.startNote(noteToFreq(note), accent, slide);
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1374:    voice303.release();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1377:    voice3032.startNote(noteToFreq(note2), accent2, slide2);
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1379:    voice3032.release();
    third_party/miniacid/src/dsp/miniacid_engine.cpp:1427:        advanceStep();
    third_party/miniacid/src/dsp/mini_tb303.h:11:enum class TB303ParamId : uint8_t {
    third_party/miniacid/src/dsp/mini_tb303.h:28:  void startNote(float freqHz, bool accent, bool slideFlag);
    third_party/miniacid/src/dsp/mini_tb303.h:29:  void release();
    ✓ • 0ms

## Activity

    Searched the web for site:docs.m5stack.com Cardputer Zero USB HOST OTG Grove I2C CM0 USB-C device, site:docs.kernel.org USB gadget UAC2 MIDI configfs gadget UDC, site:docs.m5stack.com Unit 8Encoder I2C address 0x41

## Assistant

**All six are feasible in principle.** The one I’d prototype on your Zero before promising it in a release is **sending digital audio and MIDI directly to a computer over one USB cable**. The Zero has the right physical device mode. The remaining question is whether the installed OS image exposes the required Linux USB audio and MIDI functions, and how they coexist with M5Stack’s ADB configuration. [M5Stack USB usage guide](https://docs.m5stack.com/en/compute/cardputerzero/usage) · [Linux USB gadget functions](https://docs.kernel.org/6.8/usb/gadget-testing.html)

The physical USB switch determines which setup you can use:

| What you want to connect | How the Zero operates | What ZeroAcid should do |
|---|---|---|
| A computer running a DAW | **Device mode**, through USB‑C2 | Present the Zero as an audio source and bidirectional MIDI instrument. The DAW should be able to send notes to ZeroAcid and record its master output over the same cable. |
| A USB MIDI keyboard, external synth, or USB audio interface | **Host mode**, through the Zero’s USB hub | Discover the attached MIDI ports or audio output and let the user select them in Setup. |
| M5Stack Unit 8Encoder | **Grove I²C**, independent of the USB data role | Restore the original eight-knob mapping. The Grove port must be in I²C mode with external power enabled. |

The switch physically disconnects the internal USB hub in device mode. A Setup toggle can enable an available route, but it can’t make the Zero host a USB keyboard through that hub while simultaneously acting as a USB peripheral for a computer. The Grove encoder is especially valuable here: it gives you hands-on control while USB‑C2 connects the instrument to a DAW. M5Stack documents the Grove supply as off by default and the 8Encoder’s I²C address as `0x41`. [Zero hardware and port routing](https://docs.m5stack.com/en/CardputerZero) · [ExtPort settings](https://docs.m5stack.com/en/compute/cardputerzero/usage) · [Unit 8Encoder](https://docs.m5stack.com/en/unit/Unit_8Encoder)

**The biggest app change is live MIDI playing.** ZeroAcid currently starts and releases its 303 voices from the pattern sequencer, and its audio producer is tied to playback. A MIDI keyboard should make sound with the transport stopped. That requires separating *the audio engine is rendering* from *the sequencer is advancing*. Getting this right also gives MIDI input, the encoder, and the UI one consistent way to change parameters. [Playback backend](/home/rev/dev/zeroacid/src/platform/pattern_playback.cpp) · [Sequencer and voice triggering](/home/rev/dev/zeroacid/third_party/miniacid/src/dsp/miniacid_engine.cpp:1321)

I’d use **1 / 2 / 10** as the factory receive **and** send channels. For drums, I’d give all eight lanes channel 10 by default, distinguish them by note number, and allow per-lane channel and note overrides. That gives you conventional drum-machine behavior out of the box and lets you drive several external instruments from one pattern. I’d also use your proposed **`~/.zeroacid.conf`** as the user-facing reference, with the packaged defaults in **`/etc/zeroacid.conf`**.

### Prompt for Imp

> Add external audio, MIDI, configurable hotkeys, and M5Stack Unit 8Encoder support to the current ZeroAcid working tree. Deliver this in the milestones below. The primary use case is **connecting a Zero to a computer with one USB cable, playing its synths from a DAW, and recording its digital master output in that DAW**. Also support a USB MIDI controller, external synth, or USB audio interface when the Zero is the USB host. Preserve the 44.1 kHz engine, live WAV recording, current Zero keymap defaults, and launcher workflow.
>
> **1. Prove the USB routes on the target image.** Identify the Zero image/kernel version and inspect USB role, available device controller, gadget functions, existing ADB ownership, ALSA MIDI ports, and audio endpoints. In device mode on USB‑C2, prototype a class-compliant USB Audio source and bidirectional USB MIDI 1.0 port. The decisive test is a computer receiving an identifiable ZeroAcid signal and exchanging MIDI with the Zero over the same cable. In host mode, separately test enumeration of an attached MIDI device and USB sound card. Record the working configuration and exact blockers by route. If a device or cable is unavailable, continue the app, virtual-port tests, and other routes, and supply a short hardware probe I can run.
> >
> > Prefer the image’s existing gadget manager where one exists. Keep the launcher app unprivileged. If device-mode provisioning requires an optional privileged helper or image change, isolate it, document how to restore the previous configuration, and preserve ADB where the image supports a composite configuration. Avoid silently taking over an active ADB gadget. Normal app installation should leave the existing USB role and system audio defaults alone.
>
> **2. Build Setup and the configuration contract.** Add a keyboard-operable Setup page using the current ZeroAcid visual style. Include independent MIDI In, MIDI Out, and USB Audio Out toggles, source/destination selection, send and receive channels for 303A and 303B, and drum routing. Default both directions to channels 1, 2, and 10 respectively. Give the drum section a channel-10 default plus per-lane receive/send channel and note-number overrides for all eight lanes. Show channel numbers as **1–16** throughout. Show both the saved preference and actual connection state, so a disconnected device is distinguishable from a disabled feature. Remember endpoint choices across relaunch and reconnect without depending on transient device numbers.
> >
> > Install a commented `/etc/zeroacid.conf`. On first launch, create `~/.zeroacid.conf` for the actual launcher user. Migrate settings from the existing XDG config when present, preserve existing user edits, and let newly introduced settings inherit packaged defaults. Save Setup changes atomically and preserve hotkey comments and unrelated settings. An invalid value should identify the offending setting and allow the rest of the file to load.
>
> **3. Make hotkeys genuinely configurable.** Give keyboard actions stable names and contexts such as global, bass grid, drum grid, automation, song, and dialog. Ship the current bindings as the commented defaults, including pattern duplication, rotation, and transposition. Route the physical keyboard and simulator through the same resolved action map. Use that map for help and on-screen hints. Detect conflicting bindings within a context while allowing a key to mean different things on different pages. Preserve text entry, modifiers, and action-specific repeat behavior. Verify by remapping a real edit action, restarting, and exercising it from the Zero keypad.
>
> **4. Implement live MIDI input.** Use Linux ALSA MIDI endpoints available on the target, with virtual ports for desktop verification. Receive Note On, Note Off, velocity-zero Note On, CC, and All Notes Off/All Sound Off. Let either 303 and all eight drums sound while the transport is stopped, without advancing the song or altering patterns. Keep each 303 monophonic. Use a documented held-note rule so releasing an older key cannot silence a newer held key. During sequencer playback, give a held external note predictable ownership of its voice and resume the sequence cleanly on release. Map velocity to a musically useful accent response and publish the drum note map.
> >
> > Inventory **every user-adjustable 303 parameter** and publish a stable CC table shared by both voice channels. Cover continuous controls, oscillator and filter selections including the AJR choices, volume, and voice-specific effect controls. Document the 0–127 mapping for stepped selectors so a DAW can select an exact sound. Feed CC, keyboard edits, encoder changes, and automation through the same parameter setters. Update the display when external controls move. Keep MIDI I/O and device enumeration off the audio and LVGL paths; handle disconnect and queue overflow without hanging notes.
>
> **5. Implement MIDI output from actual musical events.** Send sequenced bass notes and drum hits on their configured destinations and channels. Preserve rests, accents, gate lengths, slides, song-mode pattern changes, and mutes as far as MIDI 1.0 permits; document the slide convention. Schedule against the musical/audio timeline and account for the existing render-ahead queue so external instruments stay aligned with audible playback. Send parameter CCs for local control changes using the published map. Keep input echo off by default. On stop, mute, channel change, disable, unplug, or exit, release outstanding notes wherever the endpoint remains available. Clock sync and MIDI Thru can be separate future features.
>
> **6. Route the digital master to USB.** In device mode, send the post-mix master to the endpoint the computer sees as a recording input. In host mode, allow selection of an attached USB audio interface as the app’s playback destination. Keep conversion to the endpoint’s negotiated sample rate/channel count at the output boundary. Use one engine render for playback, USB output, and the WAV recorder. Make the local-monitor behavior explicit in Setup and restore the local output cleanly when USB is disabled or disconnected. Identify unsupported image capabilities or a wrong switch position in plain language.
>
> **7. Restore the Grove 8Encoder.** Use `.local/miniacid/miniacid_encoder8.cpp` and `UNIT_8ENCODER.*` as the behavior and register references. Port the transport to the Zero’s documented Grove I²C bus. Verify the bus, mux mode, external power, and unit identity before enabling writes. Encoders **1–4** control cutoff, resonance, envelope amount, and decay for 303A; **5–8** control the same parameters for 303B. Restore parameter LED feedback and keep it in sync when MIDI or the UI changes a value. Poll outside the audio/UI threads, back off when absent, and recover from a disconnect without blocking playback. Give Setup a clear encoder status. [Original encoder mapping](/home/rev/dev/zeroacid/.local/miniacid/miniacid_encoder8.cpp)
>
> **Acceptance and delivery.** Automate channel filtering, CC endpoints, drum note routing, overlapping monophonic notes, panic/reconnect, output note lifetimes, feedback-loop prevention, hotkey overrides, and config migration. Then qualify three physical setups separately: **(a)** DAW over USB‑C2 receiving audio and exchanging MIDI, **(b)** Zero hosting a USB MIDI controller or synth and routing to a USB audio interface, and **(c)** Grove encoder controlling both voices while audio is running. For the DAW test, play a note with transport stopped, sweep cutoff, then run a pattern and record its USB audio and outgoing MIDI together. Deliver the arm64 `.deb` and checksum, factory config, MIDI implementation chart, connection diagrams, and results labeled **host-tested**, **Zero-tested**, or **awaiting hardware**.

## User

Question for you while Imp works. I find the 16-step patterns to be very constrictive. Could we support 32, 64, or 128 step sequences?

## Assistant

Yes. **ZeroAcid could support 32-, 64-, and 128-step patterns while keeping the familiar 16-step grid.** At sixteenth-note resolution in 4/4, those are two-, four-, and eight-bar phrases. I’d make 16, 32, 64, and 128 selectable **per pattern**, with existing scenes opening at 16.

On the Zero, I’d keep **16 steps visible at once** and show a compact bar indicator such as `Bar 3/8 · Steps 33–48`. The important usability choice is to separate the **bar you’re editing** from the **bar that’s playing**. You should be able to work on bar 6 while bars 1–5 play without the screen jumping away. A follow-playhead option can handle hands-off playback.

The feature I’d pair with longer patterns is **double length and duplicate**. Take a 16-step groove you like, double it to 32 with the original copied into the second bar, then change the last two steps. Double again to 64 and add a fourth-bar fill. That workflow gets you from a loop to a phrase without entering four bars from scratch. It also gives the existing editing commands clear meanings: *duplicate first half* can stay local to the visible 16-step bar, while *double pattern* operates on the whole phrase.

The implementation is more involved than changing `SEQ_STEPS`. Pattern storage, playback wraparound, automation positions, scene serialization, song advancement, and the grid editor all currently depend on the 16-step model. **The design decision I’d settle first is how different track lengths interact.** My recommendation:

- **In pattern mode**, each track loops at its own length. A 16-step drum groove repeats four times underneath a 64-step bassline.
- **In song mode**, each arrangement row lasts for the longest pattern assigned to it; shorter tracks loop underneath. Existing all-16-step songs keep their timing.
- **In saved scenes**, store length explicitly and default a missing length to 16. Allocate extra step data only for patterns that use it. A sparse project shouldn’t pay the memory cost of making every slot 128 steps long.

I’d schedule this **after Imp’s MIDI work lands**. MIDI output and long patterns both touch the sequencer’s step and note-off timing. Once that foundation is stable, a strong first acceptance test is simple: **play a 64-step bassline over 16-step drums, put a distinctive note and automation change on step 64, then verify that both the audio and outgoing MIDI return cleanly to step 1.**

## User

Let's circle back to the longer patterns later. I'd like the 606, 808, and 909 drum machine models to be more realistic. I'd also like to add a new drum program - CR-78 emulation. I've placed samples of the 606, 808, 909, and CR-78 drum machines in ~/dev/zeroacid/.local/samples/ - please give me a prompt for Imp to implement better emulations of these classic drum machines in zeroAcid.

## Assistant

I’ll check which instruments the sample sets cover and how ZeroAcid maps its eight drum lanes, so Imp can tune against specific references.

## Activity

    $ du -h .local/samples --max-depth=2 |tail -55; rg --files --hidden .local/samples | head -115; rg -n 'kDrumEngineOptions|kLegacySoundOptionCount|upgradeSoundLane' third_party/miniacid/src/dsp/miniacid_engine.cpp; rg -n 'class TR|trigger[A-Z]|Early' third_party/miniacid/src/dsp/mini_drumvoices.h |head -55
    4.4M    .local/samples/606
    3.1M    .local/samples/808
    0    .local/samples/909/909_Audio Files
    6.5M    .local/samples/909
    1.2M    .local/samples/cr-78
    16M    .local/samples
    .local/samples/cr-78/cr-78_Tamb4.wav
    .local/samples/cr-78/cr-78_Tamb3.wav
    .local/samples/cr-78/cr-78_Tamb2.wav
    .local/samples/cr-78/cr-78_Tamb1.wav
    .local/samples/cr-78/cr-78_Snare_Cymbal.wav
    .local/samples/cr-78/cr-78_Snare_Bongo.wav
    .local/samples/cr-78/cr-78_Snare3.wav
    .local/samples/cr-78/cr-78_Snare2.wav
    .local/samples/cr-78/cr-78_Snare.wav
    .local/samples/cr-78/cr-78_Rim Shot.wav
    .local/samples/cr-78/cr-78_Perc_Hat.wav
    .local/samples/cr-78/cr-78_Kick_Perc.wav
    .local/samples/cr-78/cr-78_Kick_Hat.wav
    .local/samples/cr-78/cr-78_Kick_Cymbal.wav
    .local/samples/cr-78/cr-78_Kick_Cowbell2.wav
    .local/samples/cr-78/cr-78_Kick_Cowbell.wav
    .local/samples/cr-78/cr-78_Kick_Click.wav
    .local/samples/cr-78/cr-78_Kick3.wav
    .local/samples/cr-78/cr-78_Kick2.wav
    .local/samples/cr-78/cr-78_Kick1.wav
    .local/samples/cr-78/cr-78_Hi Hat_Metal.wav
    .local/samples/cr-78/cr-78_Hi Hat2.wav
    .local/samples/cr-78/cr-78_Hi Hat.wav
    .local/samples/cr-78/cr-78_Hat_Rim.wav
    .local/samples/cr-78/cr-78_Hat_Closed.wav
    .local/samples/cr-78/cr-78_Hat_Bongo2.wav
    .local/samples/cr-78/cr-78_Hat_Bongo.wav
    .local/samples/cr-78/cr-78_Guiro_Short.wav
    .local/samples/cr-78/cr-78_Guiro_Long2.wav
    .local/samples/cr-78/cr-78_Guiro_Long.wav
    .local/samples/cr-78/cr-78_Cymbal.wav
    .local/samples/cr-78/cr-78_Cowbell.wav
    .local/samples/cr-78/cr-78_Conga_Low.wav
    .local/samples/cr-78/cr-78_Bongo_Low.wav
    .local/samples/cr-78/cr-78_Bongo_High.wav
    .local/samples/909/909_Tom Mid Min Tune Max Decay.wav
    .local/samples/909/909_Tom Mid Mid Tune Mid Decay.wav
    .local/samples/909/909_Tom Mid Mid Tune Max Decay.wav
    .local/samples/909/909_Tom Mid Low Tune Min Decay.wav
    .local/samples/909/909_Tom Mid Low Tune Mid Decay.wav
    .local/samples/909/909_Tom Mid Low Tune Max Decay.wav
    .local/samples/909/909_Tom Mid High Tune Min Decay.wav
    .local/samples/909/909_Tom Mid High Tune Mid Decay.wav
    .local/samples/909/909_Tom Mid High Tune Max Decay.wav
    .local/samples/909/909_Tom Mid Accent Mid Tone Min Decay.wav
    .local/samples/909/909_Tom Mid Accent Mid Tone Mid Decay.wav
    .local/samples/909/909_Tom Mid Accent Mid Tone Max Decay.wav
    .local/samples/909/909_Tom Mid Accent Low Tone Min Decay.wav
    .local/samples/909/909_Tom Mid Accent Low Tone Mid Decay.wav
    .local/samples/909/909_Tom Mid Accent Low Tone Max Decay.wav
    .local/samples/909/909_Tom Mid Accent High Tone Min Decaywav.wav
    .local/samples/909/909_Tom Mid Accent High Tone Mid Decay.wav
    .local/samples/909/909_Tom Mid Accent High Tone Max Decay.wav
    .local/samples/909/909_Tom Low Min Tune Max Decay.wav
    .local/samples/909/909_Tom Low Mid Tune Mid Decay.wav
    .local/samples/909/909_Tom Low Mid Tune Max Decay.wav
    .local/samples/909/909_Tom Low Low Tune Min Decay.wav
    .local/samples/909/909_Tom Low Low Tune Mid Decay.wav
    .local/samples/909/909_Tom Low Low Tune Max Decay.wav
    .local/samples/909/909_Tom Low High Tune Min Decay.wav
    .local/samples/909/909_Tom Low High Tune Mid Decay.wav
    .local/samples/909/909_Tom Low High Tune Max Decay.wav
    .local/samples/909/909_Tom Low Accent Mid Tone Min Decay.wav
    .local/samples/909/909_Tom Low Accent Mid Tone Mid Decay.wav
    .local/samples/909/909_Tom Low Accent Mid Tone Max Decay.wav
    .local/samples/909/909_Tom Low Accent Low Tone Min Decay.wav
    .local/samples/909/909_Tom Low Accent Low Tone Mid Decay.wav
    .local/samples/909/909_Tom Low Accent Low Tone Max Decay.wav
    .local/samples/909/909_Tom Low Accent High Tone Min Decay.wav
    .local/samples/909/909_Tom Low Accent High Tone Mid Decay.wav
    .local/samples/909/909_Tom Low Accent High Tone Max Decay.wav
    .local/samples/909/909_Tom Hi Min Tune Max Decay.wav
    .local/samples/909/909_Tom Hi Mid Tune Mid Decay.wav
    .local/samples/909/909_Tom Hi Mid Tune Max Decay.wav
    .local/samples/909/909_Tom Hi Low Tune Min Decay.wav
    .local/samples/909/909_Tom Hi Low Tune Mid Decay.wav
    .local/samples/909/909_Tom Hi Low Tune Max Decay.wav
    .local/samples/909/909_Tom Hi High Tune Min Decay.wav
    .local/samples/909/909_Tom Hi High Tune Mid Decay.wav
    .local/samples/909/909_Tom Hi High Tune Max Decay.wav
    .local/samples/909/909_Tom Hi Accent Mid Tone Min Decay.wav
    .local/samples/909/909_Tom Hi Accent Mid Tone Mid Decay.wav
    .local/samples/909/909_Tom Hi Accent Mid Tone Max Decay.wav
    .local/samples/909/909_Tom Hi Accent Low Tone Min Decay.wav
    .local/samples/909/909_Tom Hi Accent Low Tone Mid Decay.wav
    .local/samples/909/909_Tom Hi Accent Low Tone Max Decay.wav
    .local/samples/909/909_Tom Hi Accent High Tone Min Decay.wav
    .local/samples/909/909_Tom Hi Accent High Tone Mid Decay.wav
    .local/samples/909/909_Tom Hi Accent High Tone Max Decay.wav
    .local/samples/909/909_Snare Mid Tuning Mid Tone Min Snap.wav
    .local/samples/909/909_Snare Mid Tuning Mid Tone Mid Snap.wav
    .local/samples/909/909_Snare Mid Tuning Mid Tone Max Snap.wav
    .local/samples/909/909_Snare Mid Tuning Low Tone Min Snap.wav
    .local/samples/909/909_Snare Mid Tuning Low Tone Mid Snap.wav
    .local/samples/909/909_Snare Mid Tuning Low Tone Max Snap.wav
    .local/samples/909/909_Snare Mid Tuning High Tone Min Snap.wav
    .local/samples/909/909_Snare Mid Tuning High Tone Mid Snap.wav
    .local/samples/909/909_Snare Mid Tuning High Tone Max Snap.wav
    .local/samples/909/909_Snare Low Tuning Mid Tone Min Snap.wav
    .local/samples/909/909_Snare Low Tuning Mid Tone Mid Snap.wav
    .local/samples/909/909_Snare Low Tuning Mid Tone Max Snap.wav
    .local/samples/909/909_Snare Low Tuning Low Tone Min Snap.wav
    .local/samples/909/909_Snare Low Tuning Low Tone Mid Snap.wav
    .local/samples/909/909_Snare Low Tuning Low Tone Max Snap.wav
    .local/samples/909/909_Snare Low Tuning High Tone Min Snap.wav
    .local/samples/909/909_Snare Low Tuning High Tone Mid Snap.wav
    .local/samples/909/909_Snare Low Tuning High Tone Max Snap.wav
    .local/samples/909/909_Snare High Tuning Mid Tone Min Snap.wav
    .local/samples/909/909_Snare High Tuning Mid Tone Mid Snap.wav
    .local/samples/909/909_Snare High Tuning Mid Tone Max Snap.wav
    .local/samples/909/909_Snare High Tuning Low Tone Min Snap.wav
    .local/samples/909/909_Snare High Tuning Low Tone Mid Snap.wav
    .local/samples/909/909_Snare High Tuning Low Tone Max Snap.wav
    .local/samples/909/909_Snare High Tuning High Tone Min Snap.wav
    .local/samples/909/909_Snare High Tuning High Tone Mid Snap.wav
    23:const char* const kDrumEngineOptions[] = {"808", "909", "606", "808 Early"};
    24:constexpr int kDrumEngineOptionCount = sizeof(kDrumEngineOptions) / sizeof(*kDrumEngineOptions);
    79:constexpr int kLegacySoundOptionCount = 3;
    81:void upgradeSoundLane(AutomationLane& lane, const Parameter& param, bool sampleLegacySteps) {
    100:  for (int i = kLegacySoundOptionCount; i < param.optionCount() && lane.optionCount < kAutomationMaxOptions; ++i) {
    116:    upgradeSoundLane(pattern.automation[static_cast<int>(id)], engine.parameter303(id, voiceIndex), false);
    296:    Parameter("eng", "", kDrumEngineOptions, kDrumEngineOptionCount, 0);
    732:  return {kDrumEngineOptions, kDrumEngineOptions + kDrumEngineOptionCount};
    738:    if (drumEngineName_ == kDrumEngineOptions[3]) return;
    740:    drumEngineName_ = kDrumEngineOptions[3];
    1745:      upgradeSoundLane(pattern.automation[static_cast<int>(drumId)], drumParameter(drumId), true);
    19:  virtual void triggerKick(bool accent = false) = 0;
    20:  virtual void triggerSnare(bool accent = false) = 0;
    21:  virtual void triggerHat(bool accent = false) = 0;
    22:  virtual void triggerOpenHat(bool accent = false) = 0;
    23:  virtual void triggerMidTom(bool accent = false) = 0;
    24:  virtual void triggerHighTom(bool accent = false) = 0;
    25:  virtual void triggerRim(bool accent = false) = 0;
    26:  virtual void triggerClap(bool accent = false) = 0;
    27:  virtual void triggerCymbal(bool accent = false) = 0;
    43:class TR808DrumSynthVoice : public DrumSynthVoice {
    45:  enum class Clap { Filtered, Early };
    50:  void triggerKick(bool accent = false) override;
    51:  void triggerSnare(bool accent = false) override;
    52:  void triggerHat(bool accent = false) override;
    53:  void triggerOpenHat(bool accent = false) override;
    54:  void triggerMidTom(bool accent = false) override;
    55:  void triggerHighTom(bool accent = false) override;
    56:  void triggerRim(bool accent = false) override;
    57:  void triggerClap(bool accent = false) override;
    58:  void triggerCymbal(bool accent = false) override;
    214:class TR909DrumSynthVoice : public DrumSynthVoice {
    220:  void triggerKick(bool accent = false) override;
    221:  void triggerSnare(bool accent = false) override;
    222:  void triggerHat(bool accent = false) override;
    223:  void triggerOpenHat(bool accent = false) override;
    224:  void triggerMidTom(bool accent = false) override;
    225:  void triggerHighTom(bool accent = false) override;
    226:  void triggerRim(bool accent = false) override;
    227:  void triggerClap(bool accent = false) override;
    228:  void triggerCymbal(bool accent = false) override;
    384:class TR606DrumSynthVoice : public DrumSynthVoice {
    390:  void triggerKick(bool accent = false) override;
    391:  void triggerSnare(bool accent = false) override;
    392:  void triggerHat(bool accent = false) override;
    393:  void triggerOpenHat(bool accent = false) override;
    394:  void triggerMidTom(bool accent = false) override;
    395:  void triggerHighTom(bool accent = false) override;
    396:  void triggerRim(bool accent = false) override;
    397:  void triggerClap(bool accent = false) override;
    398:  void triggerCymbal(bool accent = false) override;
    ✓ • 0ms

## Activity

    $ python3 - <<'PY'
        from pathlib import Path
        import collections
        for d in Path('.local/samples').iterdir():
         if d.is_dir():
          f=list(d.rglob('*.wav'));print(d.name,len(f),collections.Counter(x.stem.split('_')[-1].split()[0] for x in f).most_common(20), sorted(x.name for x in f)[:5])
        PY
        file "$(find .local/samples/606 -iname '*.wav' -print -quit)" "$(find .local/samples/808 -iname '*.wav' -print -quit)"; rg -n 'triggerCymbal|NUM_DRUM_VOICES' third_party/miniacid/src/dsp/miniacid_engine.cpp |head
    606 48 [('OD', 8), ('606Cymb01', 1), ('606Cymb02', 1), ('606Cymb03', 1), ('606Cymb04', 1), ('606Cymb05', 1), ('C01', 1), ('C02', 1), ('C03', 1), ('C04', 1), ('C05', 1), ('O01', 1), ('O02', 1), ('O03', 1), ('O04', 1), ('O05', 1), ('P01', 1), ('P02', 1), ('P03', 1), ('P04', 1)] ['606Cymb01.wav', '606Cymb02.wav', '606Cymb03.wav', '606Cymb04.wav', '606Cymb05.wav']
    808 65 [('808Kick12', 2), ('808Clap01', 1), ('808Clap02', 1), ('808Clave', 1), ('808Conga01', 1), ('808Conga02', 1), ('808Conga03', 1), ('808Conga04', 1), ('808Conga05', 1), ('808Cow', 1), ('C01', 1), ('C02', 1), ('C03', 1), ('C04', 1), ('C05', 1), ('O01', 1), ('O02', 1), ('O03', 1), ('808Kick01', 1), ('808Kick02', 1)] ['808Clap01.wav', '808Clap02.wav', '808Clave.wav', '808Conga01.wav', '808Conga02.wav']
    909 189 [('Kick', 54), ('Tom', 54), ('Snare', 53), ('Hat', 12), ('Ride', 6), ('Crash', 4), ('909', 2), ('Clap', 2), ('Rim', 2)] ['909_909 Crash Accent Mid Decay.wav', '909_909 Crash Accent Min Decay.wav', '909_Clap Accent.wav', '909_Clap.wav', '909_Crash Full Decay.wav']
    cr-78 35 [('Cymbal', 3), ('Low', 2), ('Cowbell', 2), ('Bongo', 2), ('Rim', 2), ('Hi', 2), ('Hat', 2), ('High', 1), ('Long', 1), ('Long2', 1), ('Short', 1), ('Bongo2', 1), ('Closed', 1), ('Metal', 1), ('Kick1', 1), ('Kick2', 1), ('Kick3', 1), ('Click', 1), ('Cowbell2', 1), ('Perc', 1)] ['cr-78_Bongo_High.wav', 'cr-78_Bongo_Low.wav', 'cr-78_Conga_Low.wav', 'cr-78_Cowbell.wav', 'cr-78_Cymbal.wav']
    .local/samples/606/606Cymb01.wav: RIFF (little-endian) data, WAVE audio, Microsoft PCM, 24 bit, mono 44100 Hz
    .local/samples/808/808Clap01.wav: RIFF (little-endian) data, WAVE audio, Microsoft PCM, 24 bit, mono 44100 Hz
    1017:  if (voiceIndex >= NUM_DRUM_VOICES) return NUM_DRUM_VOICES - 1;
    1405:    if (drumsActive) for (int lane = 0; lane < NUM_DRUM_VOICES; ++lane)
    1425:    //drums->triggerCymbal(stepAccent);
    ✓ • 0ms

## Assistant

I’d give Imp two sound-design targets: **make the existing 606, 808, and 909 more recognizable when playing the same beat**, and **give the CR-78 its own percussion identity**. For the CR-78, I’d put the güiro and tambourine on the grid. A kit that maps every slot to the closest 808 equivalent would miss two of the most useful sounds in your recordings.

I found **337 WAV files**: 48 for the 606, 65 for the 808, 189 for the 909, and 35 for the CR-78. The 909 set is particularly useful because many filenames identify tuning, decay, tone, snap, and accent. The CR-78 set includes both isolated instruments and combinations such as `Kick_Cowbell` and `Hat_Bongo`. Those give Imp separate references for designing a voice and judging how voices sit together. [Reference recordings](/home/rev/dev/zeroacid/.local/samples)

### Prompt for Imp

> Improve ZeroAcid’s **606, 808, and 909 drum synthesis** using the recordings in `.local/samples/`, and add **CR-78** as a fifth selectable kit. The goal is audible realism at the Zero’s native 44.1 kHz: recognizable attack, pitch movement, decay, metallic texture, accent response, and balance when several voices play together. Use the recordings as development references. Ship self-contained emulations that build and run without `.local/samples/`. Keep this round focused on drums and their existing controls.
>
> **1. Capture the baseline before changing the DSP.** Render dry, isolated hits from all three current kits, both normal and accented, and render the same short groove through each. Use the actual ZeroAcid engine with drum effects bypassed or neutral. Keep the render settings and reference filenames so you can repeat the comparison. Inspect the WAV headers, align attacks, and distinguish isolated hits, layered hits, processed variants, and duplicate takes. Use representative middle settings for the default sound. Use the extremes to understand the instrument’s range.
>
> **2. Tune each voice against evidence you can hear and measure.** For kicks and toms, compare initial pitch, settled pitch, pitch-sweep time, attack, and body decay. For snares and claps, compare the tonal body, noise balance, burst spacing, and tail. For hats and cymbals, compare the attack spectrum, metallic peaks, and how brightness falls away. Check closed/open-hat interaction and rapid retriggers through the sequencer. Where the recordings include matched accent pairs, compare how accent changes the hit’s shape and timbre as well as its level. Use consistent gain for within-kit accent comparisons; independently normalizing every hit would erase useful evidence.
> >
> > Give each machine an individual pass. Use the 606’s clean numbered takes to establish its baseline and treat explicitly processed takes separately. Use the 808’s multiple kicks, hats, and claps to choose a coherent stock kit. For the 909, exploit the labeled controls: for example, compare snares at the same tuning and tone across snap settings, then compare accent at matched settings. Keep a brief per-kit record of the most audible mismatch you found, the DSP change you made, and which recording supports it. Preserve the separate historical **`808 Early`** clap; its contrast with the stock clap is intentional.
>
> **3. Build the CR-78 as a first-class kit.** Implement it through the current `DrumSynthVoice` interface. My preferred eight sequencer lanes, in order, are **Kick, Snare, Closed Hat, Cymbal, Low Bongo, High Bongo, Güiro, Tambourine**. This keeps kick, snare, hat, and pitched-percussion patterns useful when switching kits while exposing the CR-78’s distinctive voices. Use the isolated `Kick1–3`, snare, hat, cymbal, bongo, `Guiro_Short/Long`, and `Tamb1–4` recordings to choose representative sounds. Use layered recordings as listening checks only. In particular, listen for the scrape and successive impulses of the güiro and the short metallic jingle of the tambourine; these should be recognizable in a groove.
> >
> > Show the CR-78 voice names in the **grid, mute strip, help, and applicable MIDI mapping display**. Compact labels like `LB`, `HB`, `GUI`, and `TAM` are fine with full names in help. Follow the current MIDI routing policy and preserve users’ custom note/channel assignments when switching kits. Document the eight-lane mapping and any reference instruments omitted from this kit.
>
> **4. Preserve projects and kit automation.** Keep `808`, `909`, `606`, and `808 Early` at their current IDs and append `CR-78`. Trace every path that selects a kit: engine construction and destruction, Drum Settings, automation labels, scene serialization, reload, and applicable MIDI controls. Verify that an older scene still selects its original kit at every automation step and that a new scene can switch into and out of CR-78 during playback. Preserve pattern hits, shared accents, mutes, effects, recording, and per-lane routing. The existing kits are intentionally being retuned; identify the audible changes in the release notes.
>
> **5. Make the audition easy to judge.** Deliver two short, labeled comparisons. First, make a **local review reel** with `reference → previous model → revised model` for representative voices, and `reference → new model` for CR-78. Keep levels comparable and include timestamps and exact source filenames. Second, make a **synth-only reel** suitable for sharing: play the same two-bar groove through all four machine models, then add a short CR-78 phrase featuring the bongos, güiro, and tambourine. Keep reference recordings and reference-containing audio out of the distributable package. Include a command to regenerate the local reel from my sample directory.
>
> **6. Verify performance and deliver a device build.** Run the existing timing, scene, and AJR regression checks. If an old test encodes a drum characteristic being deliberately retuned, replace that expectation with one supported by the reference and explain the change. Stress-test simultaneous hits, accented sixteenths, open-hat retriggers, kit automation, and live recording alongside both 303s. Check for non-finite output, clipping in the master mix, clicks on kit changes, stuck tails, and audio underruns. Keep allocation, sample-file access, and analysis work off the audio thread.
> >
> > Deliver a distinctly revisioned arm64 `.deb` and checksum, the listening reels and labels, the CR-78 lane map, and a short keyboard audition sequence. Report desktop results and physical Zero results separately. **My acceptance test is to load one familiar beat, cycle 606 → 808 → 909, hear the machine change without touching the mix, switch to CR-78, and program a recognizable güiro-and-bongo fill directly from the Zero.**
