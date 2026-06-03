# MCC Release Process

MCC releases are published from https://github.com/open76/mcc.

1. Update the version string in `src/driver/cli.c`.
2. Update `README.md`, `CHANGELOG.md` and `docs/ROADMAP.md`.
3. Confirm license metadata: `LICENSE` and `NOTICE`.
4. Run from a clean tree:

   ```sh
   make clean
   make
   make test
   make stage2
   make check
   make smoke
   make dist
   ```

5. Publish `dist/MCC-<version>.zip` and `dist/MCC-<version>.zip.sha256`.
6. Tag the release as `v<version>`.

The release archive must not contain build outputs, temporary files, generated
assembly or local editor state. The tree check fails if object/archive/executable
artifacts are found outside ignored build directories.
