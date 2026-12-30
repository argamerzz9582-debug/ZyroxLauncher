# ZyroxLauncher — Android Build & Test Environment Report

**Date:** 2026-12-30  
**Repository:** `argamerzz9582-debug/ZyroxLauncher` (`HEAD 42a48b6`, v2.10.1)  
**Environment:** Remote Linux container (`ubuntu 24.04`, `amd64`)

---

## 1. Installed Tool Versions

| Component | Configured Requirement | Installed & Verified | Location |
| :--- | :--- | :--- | :--- |
| **JDK** | JDK 17 (matches CI `actions/setup-java` Temurin 17) | **OpenJDK `17.0.21.1+2-1~24.04.1`** *(JDK 21 also present)* | `/usr/lib/jvm/java-17-openjdk-amd64` |
| **Gradle Wrapper** | `8.14.5` (`gradle-wrapper.properties`) | **Gradle `8.14.5`** (running on JDK 17) | `./gradlew` |
| **Android Gradle Plugin** | `8.11.1` (`app_mojo/build.gradle`) | **`8.11.1`** (resolved online & cached) | Gradle user cache |
| **Other Gradle Plugins** | `de.undercouch.download:5.6.0`, `org.ajoberstar.grgit:5.3.2`, `jacoco:0.8.12` | Resolved online & cached | Gradle user cache |
| **Android SDK (`ANDROID_HOME`)** | `compileSdk = 36`, `targetSdk = 36`, `minSdk = 21` | `platforms/android-34`, `android-35`, `android-36` | `/opt/android-sdk` |
| **Build-Tools** | Compatible with SDK 36 / AGP 8.11.1 | `33.0.2`, `34.0.0`, `35.0.0`, **`36.0.0`** | `/opt/android-sdk/build-tools` |
| **NDK** | `29.0.14206865` (`app_mojo/build.gradle:173`) | **`29.0.14206865`** | `/opt/android-sdk/ndk/29.0.14206865` |
| **CMake** | `>= 3.22.1` (`app_mojo/src/main/jni/CMakeLists.txt:2`) | **`3.22.1`** | `/opt/android-sdk/cmake/3.22.1` |
| **Node.js** | `>= 18.0.0` (`tools/ai-friend-bridge/package.json`) | Node.js (preinstalled) | `/opt/nvm/current/bin/node` |

Environment variables persisted idempotently in `~/.bashrc`:
- `JAVA_HOME=/usr/lib/jvm/java-17-openjdk-amd64`
- `ANDROID_HOME=/opt/android-sdk`
- `ANDROID_SDK_ROOT=/opt/android-sdk`
- `PATH="$JAVA_HOME/bin:$ANDROID_HOME/cmdline-tools/latest/bin:$ANDROID_HOME/platform-tools:$PATH"`

---

## 2. Missing Dependencies & Setup Gaps Resolved

1. **JDK 17 missing** (only JDK 21 was installed): installed `openjdk-17-jdk-headless` and pointed `JAVA_HOME` to it.
2. **Git submodules uninitialized** (`glfw`, `mojoexec`, `sdl`, `NoBlocklist` were empty directories): ran `git submodule update --init --recursive`:
   - `NoBlocklist` → `f4209d4755d6af6a19fedbe578313e29ebfc45ff`
   - `glfw` → `7a6c6ceb51f20cd0db84dec2914ac1a0237051f6`
   - `mojoexec` → `9ec4b836e93900135bad823eaac16ebc81cf6b98`
   - `sdl` → `c63845bd49c5a7667d1de0f6134f85ed1ccc8889`
3. **Android NDK, CMake, and build-tools 36.0.0 missing**: accepted SDK licenses and installed `ndk;29.0.14206865`, `cmake;3.22.1`, and `build-tools;36.0.0`.
4. **Offline AGP `8.11.1` cache blocker resolved**: resolved AGP `8.11.1` and all Maven Central / Google Maven / JitPack dependencies online, plus `app_mojo` remote asset downloads (JRE 8 archive and Caciocavallo JARs).

### Test Dependencies Audit
No missing test dependencies were required or added. All existing test imports match `app_mojo/build.gradle`:
- **JVM unit tests (`src/test`):** `junit:junit:4.13.2` (+ `unitTests.returnDefaultValues = true` and production libraries `gson`, `okhttp3`, `zxing`, `exp4j`). Neither Mockito nor Robolectric is imported anywhere in `src/test`.
- **Instrumentation tests (`src/androidTest`):** `junit:junit:4.13.2`, `androidx.test:core:1.6.1`, `androidx.test:runner:1.6.2`, `androidx.test.ext:junit:1.2.1`. Espresso is not imported in `src/androidTest`.

---

## 3. Commands Executed & Results

| # | Command | Mode | Exit | Result / Notes |
| :---: | :--- | :---: | :---: | :--- |
| 1 | `curl -fsSI https://dl.google.com/.../gradle-8.11.1.pom` (+ Maven Central, JitPack) | Online | `0` | All 3 repositories returned `HTTP/2 200`. |
| 2 | `sudo apt-get install -y openjdk-17-jdk-headless` | Online | `0` | Installed OpenJDK `17.0.21.1`. |
| 3 | `git submodule update --init --recursive` | Online | `0` | All 4 submodules checked out. |
| 4 | `yes \| sdkmanager --licenses && sdkmanager "ndk;29.0.14206865" "cmake;3.22.1" "build-tools;36.0.0"` | Online | `0` | NDK, CMake, and build-tools 36 installed. |
| 5 | `./gradlew --version` | Local | `0` | Gradle `8.14.5`, Launcher JVM `17.0.21.1`. |
| 6 | `./gradlew :app_mojo:tasks --all` | Online | `0` | **BUILD SUCCESSFUL in 40s** (resolved AGP `8.11.1`). |
| 7 | `./gradlew :app_mojo:testDebugUnitTest --stacktrace` | Online | Fails (expected) | **Ambiguous task name:** `app_mojo` has `runtime` product flavors (`full`, `noruntime`). Concrete candidates: `testFullDebugUnitTest`, `testNoruntimeDebugUnitTest`, `testFullProguardNoDebugUnitTest`, `testNoruntimeProguardNoDebugUnitTest`. |
| 8 | `./gradlew :app_mojo:testFullDebugUnitTest --stacktrace` | Online | `0` | **BUILD SUCCESSFUL in 45s** — **187/187 tests passed** (0 failed, 0 errors, 0 skipped across 34 suites). |
| 9 | `./gradlew :app_mojo:assembleFullDebug --stacktrace` | Online | `0` | **BUILD SUCCESSFUL in 1m 2s** — built `app_mojo/build/outputs/apk/full/debug/app_mojo-full-arm64-v8a-debug.apk` (**47 MB**) including NDK/CMake native build. |
| 10 | `./gradlew :app_mojo:lintFullDebug --stacktrace` | Online | Fails (app lint) | **Ran cleanly (144 tasks)**, generated `app_mojo/lint-baseline.xml` (not previously committed in repo) and aborted per Gradle baseline creation rule. **8 lint errors, 750 warnings** found (details below). |
| 11 | `./gradlew :app_mojo:testFullDebugUnitTest --offline` | **Offline** | `0` | **BUILD SUCCESSFUL** using cached dependencies. |
| 12 | `./gradlew :app_mojo:assembleFullDebug --offline` | **Offline** | `0` | **BUILD SUCCESSFUL in 1s** using cached dependencies & downloaded assets. |
| 13 | `npm --prefix tools/ai-friend-bridge test` | Local | `0` | **4/4 passed** (run during previous audit phase). |

---

## 4. Test & Lint Results (Environment vs. Application Findings)

### Unit Tests (`:app_mojo:testFullDebugUnitTest`)
- **Total:** 187 | **Passed:** 187 | **Failed:** 0 | **Errors:** 0 | **Skipped:** 0 | **Suites:** 34
- Note: These are host-JVM unit tests (`returnDefaultValues = true`). They do **not** validate physical-device behavior, Android framework rendering, native `.so` runtime behavior, or Minecraft launch.

### Debug APK Build (`:app_mojo:assembleFullDebug`)
- **Artifact:** `app_mojo/build/outputs/apk/full/debug/app_mojo-full-arm64-v8a-debug.apk` (**47 MB**)
- **Native warnings observed (non-fatal):**
  - `mojoexec/driver_helper/fake_dlfcn.c:173`: `%x` format specifier for `Elf64_Addr` (`unsigned long long`, should be `%llx`).
  - `glfw/src/android_window.c:225`: unused function `translate_android_action_button`.
  - `sdl/src/core/android/SDL_android.c:3074-3075`: unused variables `mid`, `context`.

### Android Lint (`:app_mojo:lintFullDebug`) — 8 Application Errors, 750 Warnings
Report path: `app_mojo/build/reports/lint-results-fullDebug.html`  
Text report: `app_mojo/build/intermediates/lint_intermediate_text_report/fullDebug/lintReportFullDebug/lint-results-fullDebug.txt`

The 8 lint errors are genuine **application code/resource issues** (not environment failures):
1. **`NewApi` (API 24 required, `minSdk` is 21):**
   - `app_mojo/src/main/java/git/artdeell/mojo/utils/DownloadUtils.java:235` — `URLConnection#getContentLengthLong()`
   - `app_mojo/src/main/java/git/artdeell/mojo/utils/DownloadUtils.java:347` — `URLConnection#getContentLengthLong()`
   - `app_mojo/src/main/java/git/artdeell/mojo/downloader/Downloader.java:500` — `URLConnection#getContentLengthLong()`
   - `app_mojo/src/main/java/git/artdeell/mojo/vulkan/DriverManager.java:246` — `Comparator#comparing(...)`
2. **`StringFormatInvalid` (unescaped `%` in translated strings):**
   - `app_mojo/src/main/res/values-af/strings.xml:40` (`mcl_setting_subtitle_resolution_scaler`)
   - `app_mojo/src/main/res/values-in/strings.xml:41` (`mcl_setting_subtitle_resolution_scaler`)
   - `app_mojo/src/main/res/values-es/strings.xml:41` (`mcl_setting_subtitle_resolution_scaler`)
   - `app_mojo/src/main/res/values-de/strings.xml:42` (`mcl_setting_subtitle_resolution_scaler`)

*(The generated `app_mojo/lint-baseline.xml` was removed after inspection so no unreviewed baseline is left untracked in the repository.)*

---

## 5. Offline Readiness

**Status: READY** for both unit tests and debug builds:
- `./gradlew :app_mojo:testFullDebugUnitTest --offline` → **PASS**
- `./gradlew :app_mojo:assembleFullDebug --offline` → **PASS**

*(Note: `assembleFullRelease` / `noruntime` flavors or a clean Gradle user home will require online resolution once before running offline.)*

---

## 6. Remaining Blockers & Notes

- **Ambiguous bare task names:** Always pass flavor-qualified tasks (`testFullDebugUnitTest`, `assembleFullDebug`, `lintFullDebug`, or `testFullReleaseUnitTest`, `assembleFullRelease`, `lintFullRelease` as in CI).
- **No local Android emulator / KVM smoke test executed:** Instrumentation tests (`app_mojo/src/androidTest/java/git/artdeell/mojo/LauncherSmokeTest.java`) were **not** run locally in this container; they run in CI via `.github/workflows/android-smoke.yml`.
- **No CurseForge API key set:** Gradle prints `BUILD: You have no CurseForge key, the curseforge api will get disabled !` (expected without `CURSEFORGE_API_KEY`).
- **Pre-existing CI lint baseline note:** `app_mojo/build.gradle` configures `baseline = file("lint-baseline.xml")`, which is not committed in git. CI works around this by passing `-Dlint.baselines.continue=true` to `lintFullRelease`.
- **Side-effect file from unit test:** Running `testFullDebugUnitTest` wrote an untracked `app_mojo/mojo_instance.json` file (likely from a test using a relative path). It was removed after verification to keep the working tree clean.
- **No physical-device / Minecraft runtime validation:** Only host-JVM unit tests, native compilation, debug APK packaging, and lint were executed.

---

## 7. Files Changed

- **Added:** `ANDROID_TEST_ENVIRONMENT_REPORT.md` (this report)
- **No application source, Gradle, dependency, or CI workflow files were modified.**
- **Existing CI workflows preserved intact:**
  - `.github/workflows/android.yml`
  - `.github/workflows/android-smoke.yml`

---

## 8. Existing CI Workflow Instructions

No new GitHub Actions workflow was needed because the repository already has two complete, working workflows using JDK 17 (`temurin`), Gradle `8.14.5`, and dependency caching (`gradle/actions/setup-gradle`):

1. **Primary CI & Release Pipeline (`.github/workflows/android.yml`):**
   - `security-sast`: MobSF scan + manifest/netconfig/supply-chain/wiring policy gates.
   - `build-test-verify`: downloads optional LTW/Mesa AARs, runs `:app_mojo:testFullReleaseUnitTest`, `:app_mojo:jacocoUnitTestReport`, `:app_mojo:lintFullRelease -Dlint.baselines.continue=true`, `:app_mojo:assembleFullRelease`, verifies 16 KB ELF alignment and uncompressed MP4 assets, and uploads reports & unsigned APK.
   - `sign-release` & `publish-release`: gated strictly to non-PR runs on `v3_openjdk` or `v*` tags using `ZYROX_KEYSTORE_*` secrets.
2. **Instrumentation / Emulator Smoke Tests (`.github/workflows/android-smoke.yml`):**
   - Runs weekly (Mondays 03:30 UTC), manually via `workflow_dispatch`, or on changes to `app_mojo/src/androidTest/**`.
   - Builds `:app_mojo:assembleFullDebug :app_mojo:assembleFullDebugAndroidTest` and executes `:app_mojo:connectedFullDebugAndroidTest` on an API 34 `google_apis` `x86_64` emulator, uploading `app_mojo/build/reports/androidTests/`.
