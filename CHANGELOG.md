# Changelog

All notable changes to **Zyrox Launcher** are documented in this file.

## [2.10.3] — 2026-12-30

### Polished & Improved (UI/UX, Accessibility & New-User Clarity)
- **Settings & Copy Fixes:** Removed profanity from experimental header, fixed VSync copy-paste subtitle, fixed broken `$%1l` format specifier in `migration_progress_space`, clarified destructive controller reset subtitle, changed `disableServerBlocklist` default to `false`, removed duplicate `force_english` / notification preferences from `pref_misc.xml`, fixed `dialog_per_version_control` `inputType` & added spinner labels, and bumped `dialog_app_update` button heights.
- **Design System & Readability:** Deepened dark translucent scrims across glass buttons, cards, docks, action tiles, and danger badges (`btn_zyrox_*`, `bg_zyrox_*`) for stronger WCAG contrast over bright animated video frames; raised `zyrox_touch_min` to `48dp`; lifted sub-`12sp` typography across `styles.xml` and `ZyroxStudioUi`; added `state_focused` / `state_enabled="false"` states; added accessibility metadata and `sp` scaling to `SkinCharacterPreviewView`.
- **Home, Onboarding & Auth A11y:** Applied all 4 display cutout / system bar safe-zone edges in `MainMenuFragment`, fixed 3 incorrect `contentDescription` labels, raised touch targets on account/vault rows and custom controls toolbar, made `dialog_zyrox_login` and `fragment_local_login` responsive on portrait phones, added selectable state + plain-English copy to Onboarding wizard, and added beginner helper subtitles to `fragment_profile_type.xml`.
- **Studios & Mod Store UX:** Wrapped `ServerManager`, `WorldManager`, and `DownloadCenter` top bars in `HorizontalScrollView`; defaulted `AiFriendFragment` to the **Chat** tab with friendly labels (`AI Setup`, `Join World`, `Chat`); added delete confirmations for Servers and Logs; renamed technical jargon (`Host Room`, `Join Code`, `Settings`, `Check & Clean Up`, `Java & Drivers`, `Reset`); hid duplicate Store filter chips and unconfigured CurseForge pill; and simplified `fragment_instance_editor.xml` labels.

## [2.10.2] — 2026-12-30

### Fixed & Hardened (Multi-Agent Deep Audit)
- **Native / JNI:** Fixed `abort_wait.c` `FUTEX_WAKE` hang on JVM exit, `affinity.c` stack buffer overflow/underflow, `jre_launcher.c` double `DestroyJavaVM` / `SIGSEGV` `SIG_IGN` / unreleased `jvm_path`, `native_library_hook.c` uninitialized `RegisterNatives` fallthrough, `elf_hinter.c` bounds checks, AWT thread-local `JNIEnv*` / `NewGlobalRef` / `render_loop_thread` local-ref leak / RGB bounds / `vm_wait_mutex` init, `stdio_is.c` mutex & VLA replacement, `utils.c` allocation/leak fixes, and `java_exec_hooks.c` `snprintf` bounds.
- **Security & Dependencies:** Defaulted Node.js AI Friend bridge to `127.0.0.1`, scoped `microsoft_auth_prompt`, hardened `custom_env.txt` parsing & blocked loader/JVM env overrides in `JREUtils`, enforced `versionCode` downgrade protection & stricter GitHub URL validation in `AppUpdateChecker`, added canonical path checks in `MultiRTUtils` & `RuntimeDriverStoreDialog`, and upgraded `commons-compress` (`1.27.1`) and `commons-io` (`2.18.0`).
- **AI Friend & Bridge:** Fixed unhandled `openLocalZyroxTunnel` rejection, concurrent `summon`/`dismiss` races, pre-spawn `end` leak, `BotActionExecutor` timer/listener leaks, UTF-8 byte-level NDJSON/chunked HTTP decoding, CRLF bearer-token sanitization, mid-string `<think>` stripping, world-chat owner hijack protection, dedicated bridge reader thread, and `AiFriendFragment` / `AiFriendOverlayController` lifecycle guards.
- **Data Integrity & Networking:** Fixed `DataMigrator` 2 GiB free-space check, `SpeedCalculator` `NaN` poisoning, `DownloaderTask` unchecked-exception hang, `Content-Range` validation, atomic swap replacements (`DownloadFileTask`, `WorldManager`, `ServerListManager`), `AWTActivity` null guards & stream close, `OptiFineDownloadTask` timed wait loop, `ApiHandler` JSON body serialization, and `ZyroxRoomBridge` peer-slot reservation.
- **UI, Crashes & Lint:** Fixed `ScreenshotGalleryFragment` `FileProvider` authority (`.fileprovider`), `NotificationUtils`, `Gamepad`, `LayoutSanitizer`, `ControlLayout`, `CropperUtils`, `RegionDecoderCropBehaviour`, `SearchModFragment`, `QuickSettingSideDialog`, and resolved all 8 Android Lint errors (`NewApi` API-21 compat + `StringFormatInvalid`).

## [2.10.1] — 2026-11-28

### Fixed
- **AI Friend Studio launch crash (`NetworkOnMainThreadException`):** opening the *Local GGUF* brain pane no longer runs a raw loopback `Socket.connect()` on the UI thread during `onCreateView`. `LlamaCppRuntimeBridge` now short-circuits loopback probes on the Android main looper (and catches `RuntimeException` as a safety net), while the `Engine:` diagnostic renders a placeholder and fills in from a background worker. Regression-covered by `loopbackLlamaProbe_neverThrowsAndReportsReachabilityStrictly`.

## [2.10.0] — 2026-11-28

### Added
- **Zyrox AI Friend Studio (`AiFriendFragment`):** 4-tab Starlight × Liquid Glass workspace (*AI Brain*, *World & Bot Bridge*, *Persona & Safety*, *Test & Live Console*) accessible from the launcher shell and Server Manager.
- **3 AI Brain Modes (`AiFriendManager`):**
  1. **Free Anonymous Internet Router (`FREE_ANONYMOUS`, default):** Zero-account, zero-API-key multi-endpoint router across verified public endpoints (*Kilo AI Gateway*, *OVHcloud AI Endpoints*, *Pollinations Free*, *VLM Run Alpha Gateway*, and *AI Horde*) with per-route cooldown tracking, live `/models` discovery, and automatic failover.
  2. **Free API Key & Gateway Mode (`ONLINE_API`):** 21 OpenAI-compatible presets (*OpenRouter :free*, *Groq*, *Google Gemini*, *Cerebras*, *Sambanova*, *Mistral*, *Cloudflare Workers AI*, *GitHub Models*, *NVIDIA NIM*, *Chutes*, *Hugging Face*, *Pollinations Keyed*, *OmniRoute Local Gateway*, and custom endpoints) with Android Keystore AES-256-GCM API key encryption (`AccountTokenCipher`) and HTTP 429 model cascade.
  3. **Local Offline GGUF Engine (`LOCAL_GGUF`):** Device RAM tier advisor (`GgufRamAdvisor`), curated Q4_K_M `.gguf` catalog + SAF file import (`GgufModelManager`), binary GGUF header parser + `libzyrox_llama.so` JNI bridge (`LlamaCppRuntimeBridge`), and automatic model unload before JVM launch.
- **In-Game AI HUD & Companion Bot Bridge (`AiFriendOverlayController`, `CompanionBotBridgeClient`, `tools/ai-friend-bridge/`):** Opt-in draggable `🤖 AI` pill + Quick Command card with 1-tap Brain & Role switchers, structured `{say, action}` parser (`AiResponseParser`), and NDJSON-over-TCP Mineflayer bot bridge for LAN worlds, saved `servers.dat` servers, and Zyrox `ZYX1-` rooms.

### Security & Tests
- Extended `LogRedactor` to scrub `sk-or-*`, `gsk_*`, `csk-*`, `nvapi-*`, `hf_*`, and `bridgeAuthToken` secrets from diagnostics and logs.
- Added `AiFriendFeatureTest` JUnit 4 suite and Node worker protocol tests (`tools/ai-friend-bridge`).

## [2.9.0] — 2026-11-26

### Added
- **Minecraft backdrops:** *Snowy Peaks* (Home) and *Diamond Forge* (Loading) are seamless 1080p30 loops with first-frame posters. The two clips total 14.8 MB and replace 36 MB of non-Minecraft clips. Sources and licenses are listed in `docs/BACKDROP_CREDITS.md`.
- **Settings → Miscellaneous:** pick the Home and Loading backdrop, set a dim level (0–70 %) that keeps text readable, and choose whether the backdrop pauses to save battery.
- A weekly on-device smoke test (`android-smoke.yml`) cold-starts the app on an API 34 emulator.

### Changed
- **Smooth playback:** the first live video frame fades in over the poster (260 ms; instant with reduced motion), and loops end on the frame before frame 0, so playback never visibly jumps.
- **Battery & heat aware:** the backdrop video and live glass blur hold a still frame while Battery Saver is on or the device is thermally throttling (SEVERE or worse). Glass blur is also never applied inside scrolling list rows.
- **Backups:** backup stamps have millisecond precision and only ever increase, archive names never overwrite an existing file, and ordering is by stamp rather than file mtime (`InstanceBackupService`, `InstanceContentManager`).

### Security
- **App updates fail closed:** an update archive is trusted only if its signing certificates match the installed app. Unreadable signatures are rejected on API 28+, and key rotation is checked against the signer set (`AppUpdateChecker`).

### Tests
- New suites: `AppUpdateTrustTest`, `SdkLevelAwareSecurityTest`, `InstanceBackupOrderingTest`, `ZyroxBackdropsTest`, and `DownloaderHttpFakeTest` (in-process HTTP fake).
- API-level branches can now be tested: `SdkLevel` lets host tests pin API 26, 31, or 34 instead of always seeing `SDK_INT == 0`.
- No more `Thread.sleep` in tests, and metadata tests use fixed clocks. Assertions that read Java source text were replaced by behavior tests plus CI wiring guards.
- CI publishes a JaCoCo unit-test coverage report.

## [2.8.0] — 2026-11-26

### Security
- **Rapid Start integrity gap closed:** cached files are no longer trusted by byte size alone. A file is skipped only if a `.zyrox.verified` sidecar marker shows it previously passed SHA-1 verification and its size/last-modified time haven't changed since (`CheckFileOnDiskTask`, `CompleteMetadataTask`, `Downloader`).
- **Account token vault fails closed (API 23+):** if Keystore encryption fails, the vault drops and regenerates a corrupted key once, then stores the `"0"` sentinel (re-login required). It no longer falls back to writing the token in plaintext (`AccountTokenCipher`).

### Fixed
- **Download retries are now a bounded loop:** a failure deep in the retry chain could be caught by an earlier attempt and restart the retry budget. Progress accounting is rolled back exactly once per attempt, truncated bodies are retried, and servers that ignore `Range` fall back to a full download without spending a retry (`DownloadFileTask`).
- **Downloader coordination:** a signal-driven progress loop replaces the 40 ms sleep-poll, the metadata pool honors the thread setting, and a per-path lock stops concurrent batches from writing the same `.part` file. The part-file directory is resolved lazily rather than captured before storage init.
- **Crash auto-fix safety:** culprit extraction no longer reads mod names from ordinary prose (`Exception in thread "main"`). Quarantine refuses ambiguous matches, never touches core/library jars, and never overwrites an existing `.disabled` copy (`ZyroxCrashAnalyzer`).
- **ExtraCore:** duplicate listener registration is ignored, per-key list creation is race-free, `setValue` can't NPE on a just-collected listener, and `consumeValue` is atomic.

### Changed
- Lint now gates CI through a baseline (`app_mojo/lint-baseline.xml`): new issues and security checks fail the build. The deprecated `lintOptions` blocks were merged into one `lint {}` block.
- The deprecated `Environment.getExternalStorageDirectory()` is isolated in one documented helper, used only on API < 29.
- README/SECURITY now describe Rapid Start accurately. Removed a stale `mojolauncher.ru` link from `README_RU.md`.

### Tests
- Added `AccountTokenCipherTest`, `CheckFileOnDiskTaskTest`, `DownloadQueueManagerTest`, `ZyroxCrashAnalyzerAutoFixTest`, and `ExtraCoreTest`.

## [2.0.0] — 2026-11-16

### Highlights
Major **Zyrox Launcher 2.0** architecture, security, design, and studio release — completely upgrading security transparency, archive/download reliability, instance/world/mod/skin/server/control studios, smart crash diagnostics, performance telemetry, and a full **Liquid Glass** button and in-game control redesign while preserving backward compatibility with existing accounts, instances, worlds, mods, renderers, runtimes, and custom control profiles.

### Added
- **Liquid Glass Button & In-Game Control System:**
  - `ZyroxLiquidGlassDrawable` and `ZyroxControlGlyphRenderer` rendering neutral frosted glass, concentric crystal-white specular rims, top/bottom light-bar capsules, cool ice-blue pressed/toggled states, and crisp `#FAFCFF` vector glyphs (`UP`, `DOWN`, `LEFT`, `RIGHT`, `CENTER`, `JUMP`, `GEAR`) and adaptive typography across `ControlButton`, `ControlSubButton`, `ControlDrawer`, `ControlJoystick`, `DrawerPullButton`, `MineButton`, `LauncherMenuButton`, and all launcher XML button/chip/toggle/nav drawables.
  - Full **Reduced Motion** (plus Android system animator scale respect) and **Low Visual Effects** modes in Settings.
- **Security & Trust Center (`security/` & `AboutSecurityFragment`):**
  - `LogRedactor` automatically scrubbing access/refresh tokens, JWTs, Bearer/XBL headers, OAuth query codes, emails, and UUIDs from launch logs, crash views, clipboard copies, and exported logs.
  - `AppTrustVerifier` inspecting live APK signing certificate SHA-256 fingerprint, version metadata, debuggable state, and installer origin with 1-tap clipboard copy and honest Play Protect guidance.
  - `ArchiveSecurity` enforcing canonical Zip-Slip containment, zip-bomb compression ratio guards, bounded extraction budgets, and SHA-1/SHA-256 checksum verification.
- **Unified Download & Cache Center (`DownloadQueueManager`, `NetworkPolicyHelper`, `DownloadCenterFragment`):**
  - HTTP Range resume for `.part` downloads, bounded exponential backoff, duplicate URL suppression, configurable worker concurrency, pause/resume/cancel queue controls, orphaned temp file cleaner, and live network/storage status.
- **Instance Studio 2.0 & Java Runtime Advisor (`InstanceManager`, `JavaRuntimeAdvisor`):**
  - Backward-compatible v2 instance schema with `.bak` auto-backup and `.corrupt` quarantine recovery, per-instance JVM RAM allocation, isolated cloning, health check & non-destructive repair, SHA-256 verified backup/restore, portable config JSON export/import, last-known-good renderer fallback, impact-aware delete confirmation, and non-hardcoded Java runtime compatibility guidance.
- **World Manager & Verified Backups (`WorldManager`, `WorldManagerFragment`):**
  - World discovery, `level.dat`/`session.lock`/thumbnail inspection, atomic ZIP + `.sha256` backups with automatic retention pruning, conflict-safe non-destructive restore, SAF export/import, and canonical-path-guarded deletion.
- **Mod Manager 2.0, Packs, Shaders, Datapacks & Configs (`ModMetadataParser`, `InstanceContentManager`, `ContentManagerFragment`):**
  - Zero-execution static parser for Fabric, Quilt, Forge, NeoForge, `mcmod.info`, and `pack.mcmeta`; duplicate mod ID & loader mismatch detection; `.disabled` toggles; mod state rollback snapshots; Modrinth SHA-1 update checker; and atomic config editing with `.bak` backups.
- **Skin Studio (`SkinStudioManager`, `SkinStudioFragment`):**
  - Strict `64×64` and `64×32` PNG validation, Classic (4px) / Slim (3px) arm detection and switching, dual-layer front/back character preview, local skin library, and authorized official `api.minecraftservices.com` HTTPS upload for Microsoft accounts.
- **Graphics Center, Performance HUD & Zyrox Guard Crash Analyzer (`diagnostics/`):**
  - Five user-confirmed graphics profiles (*Safe Compatibility*, *Balanced*, *Performance*, *Quality*, *Battery Saver*), GPU/GLES/Vulkan/RAM capability report with redacted copy, optional in-game `PerformanceHudOverlay` (real display Hz, frame interval ms, free RAM, thermal status, uptime), and deterministic `ZyroxCrashAnalyzer` with confidence scoring and safe recovery shortcuts.
- **Server Manager & Control Profiles (`ServerListManager`, `ServerPinger`, `ControlProfileManager`, `ServerManagerFragment`):**
  - Native binary NBT `servers.dat` read/write, favorites/groups sidecar, host/port/IPv6 validation, on-demand SLP 1.7+ status & latency ping, `--quickPlayMultiplayer` / `--server --port` quick-connect, JSON export/import, and named control layout clone/import/conflict auditing.
- **CI/CD & Automated Test Suite:**
  - Hardened 4-job SHA-pinned GitHub Actions pipeline (`security-sast`, `build-test-verify`, `sign-release`, `publish-release`) with automated secret/cleartext/permission scanning, JUnit test execution, Android Lint reporting, `apksigner` verification, and `SHA256SUMS.txt` generation.
  - Expanded JUnit 4 suite covering security redaction, archive/JSON resilience, instance studio, world backups, static mod metadata, crash analysis, runtime advice, server NBT/SLP, skin PNG validation, control auditing, and Liquid Glass glyph resolution.

### Fixed
- Redacted raw `launchArgs` logging in `GameRunner` so authentication tokens are never printed to logs.
- Fixed landscape Y-axis drag clamping in `ControlInterface` (previously clamped against parent width instead of height).
- Added bounds guards to JVM flag preprocessing in `JavaRunner` (`-p`, `--add-*`, `-cp`) and null safety to `RendererCache.releaseRendererCache()`.
- Replaced remaining legacy `"MojoLauncher"` window title, `"punjabilauncher"` log tag, and upstream `URL_HOME` references with accurate Zyrox Launcher values.
- Synced `layout/fragment_launcher.xml` and `layout-land/fragment_launcher.xml` while keeping the home updates card removed.

## [1.0.3] — Prior Release
- Dynamic official Mojang version metadata sync (`metadata/` package + 20 JUnit tests), animated `MinecraftLoadingLandscapeView` loading backdrop, and clean open-sky home screen layout.
