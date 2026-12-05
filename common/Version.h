#pragma once

// Two independent versions, bumped separately. Keep them numeric with no "v"
// prefix: the build/packaging scripts parse the quoted strings with
// sed/Select-String/CMake regexes that require a digit right after the quote;
// the display sites (editor credit, manifest.json) add their own "v".
//
// LANMIC_FW_VERSION: firmware info reply and OTA check; build_firmware.sh
// syncs it into site/firmware/manifest.json.
// LANMIC_VST_VERSION: VST3 project VERSION, editor credit, and the
// make_pkg.sh / make_installer.ps1 installer versions and file names.
#define LANMIC_FW_VERSION "1.1.3"
#define LANMIC_VST_VERSION "1.1.1"
