# c00l_OS

A standalone x86-64 operating-system project inspired by the supplied c00lgui and classic Windows-era references.

**Not a website, browser simulation, or Linux distribution.** Linux is only the build environment. The output is a separately compiled freestanding kernel in a bootable ISO.

## Build the ISO
Open this repository in GitHub Codespaces, then use **Actions → Build c00l_OS ISO → Run workflow**. The workflow compiles the kernel, assembles a bootable BIOS/UEFI ISO, and uploads `c00l-os-iso`. Download the artifact from the completed workflow run. No manual Linux commands are required.

## Current milestone
The first milestone is a Limine-bootable kernel with a framebuffer desktop-shell prototype. This is the foundation, not a claim that the full browser, drivers, or every app is already implemented.

## Planned native features
- First-boot username, password, and customization wizard.
- Red/black desktop, taskbar, windows, custom cursor and system sounds.
- Working Notepad, Minesweeper, Terminal, file manager, and settings.
- Dedicated native web browser (requires networking, TLS, HTML/CSS rendering, fonts, image decoding, and eventually JavaScript).
- Persistent filesystem and audio support.

See [docs/ROADMAP.md](docs/ROADMAP.md) for milestones. Features are marked complete only after they work inside the OS.
