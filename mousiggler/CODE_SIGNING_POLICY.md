# Code signing policy

Mousiggler is free and open source software (GNU GPL v3). This page describes how its Windows
binaries are built and signed.

> Free code signing provided by [SignPath.io](https://about.signpath.io/),
> certificate by [SignPath Foundation](https://signpath.org/).
>
> *Status: application to SignPath Foundation in preparation. Until it is accepted, released
> binaries are not signed.*

## What is signed

Every file published in a Mousiggler GitHub Release:

- `Mousiggler.exe`, portable edition (inside `Mousiggler_Portable_vX.Y.Z.zip`);
- `Mousiggler.exe`, installed edition, and its installer `Mousiggler_Setup_vX.Y.Z.exe`
  (inside `Mousiggler_Installer_vX.Y.Z.zip`).

The Microsoft Store edition (MSIX package) is not signed through SignPath: it is signed by
Microsoft when published in the Microsoft Store.

No third-party binaries are shipped: Mousiggler only links against Windows system libraries.
The installer is produced by [Inno Setup](https://jrsoftware.org/isinfo.php).

## How binaries are built and signed

1. All source code, icons and build scripts are in this public repository.
2. Binaries are built only by the GitHub Actions workflow
   [`mousiggler-release.yml`](../.github/workflows/mousiggler-release.yml), on GitHub-hosted runners.
   No binary built on a personal computer is ever signed.
3. The unsigned binaries are uploaded as workflow artifacts and submitted to SignPath.io, which
   verifies their origin (repository, commit, workflow) before signing.
4. Every signing request is manually approved by an approver (see below).
5. The private key is held by SignPath; the project never has access to it.

Product name (`Mousiggler`) and version are embedded in each executable's version information
and match the release tag `mousiggler-vX.Y.Z`.

## Team roles

| Role | Members |
|---|---|
| Committers and reviewers | [Jean-Michel EZES](https://github.com/jihemezes) |
| Approvers | [Jean-Michel EZES](https://github.com/jihemezes) |

All team members use multi-factor authentication on GitHub and SignPath.

## Privacy policy

Full text: [PRIVACY.md](PRIVACY.md).

This program will not transfer any information to other networked systems unless specifically
requested by the user or the person installing or operating it.

In detail:

- Mousiggler makes no network connection at all.
- The only network-related action is the **Support me on Ko-fi** menu item, which opens
  https://ko-fi.com/jihemezes in the user's default web browser when the user clicks it.
- The portable edition writes nothing to disk or to the registry.
- The installed edition stores its settings locally in `%APPDATA%\Mousiggler\Mousiggler.ini` and,
  only if the user enables it, a start-with-Windows entry under
  `HKCU\Software\Microsoft\Windows\CurrentVersion\Run`. Both are removed on uninstall.

## System changes

- The installer installs for the current user only (`%LOCALAPPDATA%\Programs\Mousiggler`) and
  never requires administrator rights. Start-with-Windows and the desktop shortcut are opt-in
  (unchecked by default).
- Uninstall from Windows **Settings > Apps > Installed apps**, or with the *Uninstall Mousiggler*
  shortcut in the Start menu.

## Reporting a problem

Please open an issue in this repository.
