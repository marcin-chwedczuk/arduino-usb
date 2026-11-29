// IntelliSense-only stand-in for Unity's config header. Not used by real builds.
//
// unity.h includes "unity_config.h" (PIO defines UNITY_INCLUDE_CONFIG_H). When
// tests are built, PlatformIO generates the real one (output via putchar/Serial,
// flushing, default setUp/tearDown) and puts its folder FIRST on the include
// path, so that one wins. VS Code never sees the generated folder, so it falls
// back to this file, which is on the include path of every environment
// (see [env] in platformio.ini).
//
// Keep this file OUT of test/: PlatformIO treats a unity_config.h found in
// test/ (or a test's parent folders) as a custom config and then skips
// generating its own.

#ifndef UNITY_CONFIG_H
#define UNITY_CONFIG_H

#endif // UNITY_CONFIG_H
