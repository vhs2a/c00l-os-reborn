# c00l_OS development roadmap

## Milestone 0 — Bootable foundation
- [x] Dedicated repository and project identity.
- [x] Limine boot configuration and freestanding x86-64 kernel.
- [x] Initial framebuffer desktop-shell prototype.
- [ ] Verify BIOS and UEFI boot in CI.

## Milestone 1 — Input and desktop
- [ ] GDT/IDT, exception reporting, memory management.
- [ ] PS/2 keyboard and mouse drivers.
- [ ] Window manager: focus, drag, resize, close.
- [ ] Custom cursor based on the supplied cursor reference.

## Milestone 2 — Applications and accounts
- [ ] First-boot username/password and personalization wizard.
- [ ] Notepad with editable buffer and file save/load.
- [ ] Native terminal and command interpreter.
- [ ] Playable Minesweeper.
- [ ] File manager, persistent filesystem, settings.

## Milestone 3 — Sound and hardware
- [ ] Audio driver and mixer.
- [ ] Integrate supplied bass, electronic ping, and fast-click WAV sounds.
- [ ] Storage, timer, and device discovery.

## Milestone 4 — Native browser
- [ ] Network device drivers, TCP/IP, DNS, TLS, HTTP.
- [ ] Native HTML/CSS layout and rendering.
- [ ] Font and image decoding; JavaScript engine later.

The ISO must boot independently of a host browser. A feature is complete only after it works inside the OS.
