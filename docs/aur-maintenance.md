# AUR Maintenance Guide (`notepad-plus-plus-linux-bin`)

> **Linux-only fork notice:** This repository and its releases target Linux only. For the original Windows Notepad++ application, visit [notepad-plus-plus.org](https://notepad-plus-plus.org/).

Last updated: 2026-02-15

This guide covers ongoing maintenance for the AUR package:

- package: `notepad-plus-plus-linux-bin`
- AUR repo: `ssh://aur@aur.archlinux.org/notepad-plus-plus-linux-bin.git`
- source files in this repo: `packaging/aur/notepad-plus-plus-linux-bin/`

## CI automation option

This repository includes `Publish AUR Package` workflow:

- file: `.github/workflows/aur-publish.yml`
- triggers:
  - on published non-prerelease GitHub releases
  - manual `workflow_dispatch` with a tag input

Required repository secrets:

1. `AUR_SSH_PRIVATE_KEY` (private key for your AUR account)
2. `AUR_SSH_KEY_PASSPHRASE` (optional; only if key is encrypted)

Notes:

- Automation works best with a dedicated CI key for AUR publishing.
- If you keep a passphrase-protected key, the workflow can still load it using
  the `AUR_SSH_KEY_PASSPHRASE` secret.
- If neither secret is configured, the workflow fails early and no publish is attempted.

## Prerequisites

1. AUR account has an uploaded SSH public key.
2. Local SSH config points AUR host to the intended key:

```sshconfig
Host aur.archlinux.org
  User aur
  IdentityFile ~/.ssh/aurkey
  IdentitiesOnly yes
```

3. Auth check succeeds:

```bash
ssh -T aur@aur.archlinux.org
```

Expected output includes:
`Welcome to AUR, <username>!`

## Release bump workflow

1. Update package version/checksum in:
   - `packaging/aur/notepad-plus-plus-linux-bin/PKGBUILD`
2. Regenerate metadata:

```bash
cd packaging/aur/notepad-plus-plus-linux-bin
makepkg --printsrcinfo > .SRCINFO
```

3. Verify sources and local package build:

```bash
makepkg --verifysource
makepkg -f --nodeps --noconfirm
```

4. Remove generated build artifacts before commit (`pkg/`, `src/`, built package archives).
5. Commit and push this repository (GitHub) first.

## Publish to AUR

Use a clean temp directory containing only publish files:

```bash
tmpdir="$(mktemp -d)"
cp packaging/aur/notepad-plus-plus-linux-bin/PKGBUILD "$tmpdir"/
cp packaging/aur/notepad-plus-plus-linux-bin/.SRCINFO "$tmpdir"/
cp packaging/aur/notepad-plus-plus-linux-bin/notepad-plus-plus-linux-bin.install "$tmpdir"/
cp packaging/aur/notepad-plus-plus-linux-bin/README.md "$tmpdir"/

cd "$tmpdir"
git init
git add PKGBUILD .SRCINFO notepad-plus-plus-linux-bin.install README.md
git commit -m "notepad-plus-plus-linux-bin: bump to <version>"
git branch -M master
git remote add origin ssh://aur@aur.archlinux.org/notepad-plus-plus-linux-bin.git
git push -u origin master
```

## Post-publish checks

1. AUR package page reflects new `Version`/`Last Updated`.
2. AUR sources list includes expected tarball for new tag.
3. Install test on Arch/Manjaro:

```bash
yay -S notepad-plus-plus-linux-bin
```
