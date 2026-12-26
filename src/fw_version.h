#pragma once
// Firmware version, semver (vMAJOR.MINOR.PATCH). Bump by hand when releasing:
// MINOR +1 for new features, PATCH +1 for bugfix-only, MAJOR for breaking
// changes. A beta of the next version gets a -beta.N suffix (v1.10.0-beta.1,
// -beta.2, ...); the web installer offers it as "Beta" while it is newer than
// the newest stable version. Must match the git tag pushed for the release
// (the tag push triggers the CI image build). Shown in the web dashboard and
// the boot log.
#define FW_VERSION "v1.10.0-beta.2"
