# Contributing

Run `pwsh -File ./build.ps1` on Windows before opening a pull request. Keep changes to the game-thread wake hook small. Add regression cases under tests for eligibility, original function dispatch and field restoration. Test doubles belong only on the test include path.

For compatibility reports, include the ASA build, map, OS or Proton version, AsaApi version, plugin version, idle duration, reproduction steps and redacted counters. Keep full launch commands, credentials, player identifiers, raw saves and server logs private.

## Release checklist

- Check the pinned dependency commits and archive digest in build.ps1. Review upstream changes to field access and hook signatures.
- Run the Windows build and tests. Follow the [clone protocol](docs/experiment.md) and explicitly identify which tests were simulated.
- Verify plugin load, world save, restart and removal on a disposable server. Check for lookup errors and regressions in tick time.
- Update the manifest and compatibility notes. Tag the tested commit, package the exact tested DLL with its manifest, license and notices, and publish the archive checksum. Exclude API binaries, symbol caches, test harnesses and private data.
