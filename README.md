# Universal Windows MicroShield v0.3 - GitHub Actions EXE builder

**The executable built by this workflow is untested and is NOT a micropatcher.** This release only displays OS version and read-only counts of selected autorun Registry values. It is not a vulnerability scanner, and cannot secure unsupported Windows machines.

## One-click upload on a Windows development PC
1. Install Git for Windows: https://git-scm.com/downloads/win
2. Install GitHub CLI: https://cli.github.com/
3. Sign into your GitHub account (the batch file opens `gh auth login` when needed).
4. Unzip this ZIP to a folder. Double-click **UPLOAD_TO_GITHUB.cmd** on your development PC.
5. The script creates a **public** repository called `Universal-Windows-MicroShield` and pushes the source and build workflow. It does NOT upload to Microsoft or access Microsoft internal code.
6. In GitHub, open the new repository -> **Actions** -> **Build MicroShield 32-bit Windows EXE**. The build automatically starts after the push. Alternatively use **Run workflow**.
7. When the build succeeds, open its run page, find **Artifacts**, and download `MicroShield-v0.3-Win32-UNTESTED`. Unzip it to get the EXE and its SHA-256 checksum.

## Command-line alternatives
From inside the unzipped folder (with Git and GitHub CLI installed):

    gh auth login
    UPLOAD_TO_GITHUB.cmd
    gh workflow run build.yml
    gh run list --workflow build.yml

The batch script expects a new folder/repository; it may need manual Git troubleshooting if the chosen repository name already exists or the user has restricted GitHub permissions.

## Compatibility and safety
- Build target: 32-bit Windows PE using MinGW-w64. Successful compilation DOES NOT show compatibility with Windows 95 or other legacy releases. The toolchain's startup code, DLL imports, subsystem version, and runtime must be separately inspected and tested.
- The executable has no actual memory micropatches, vulnerability database, rollback, antivirus functionality, or guaranteed protections.
- Run first in isolated, snapshotted virtual machines, not a production or internet-exposed legacy computer.
- The workflow builds on a hosted Ubuntu runner and uploads an artifact to GitHub; it cannot test legacy Windows automatically without separate test environments.
- Source and produced EXE are illustrative independent software, not an official Microsoft update.

## Sources
GitHub CLI repo creation: https://cli.github.com/manual/gh_repo_create
GitHub workflow artifacts: https://docs.github.com/en/actions/tutorials/store-and-share-data
Manual workflow run: https://docs.github.com/en/actions/how-tos/manage-workflow-runs/manually-run-a-workflow
