# VS Code + WSL setup

## 1. One-time environment setup
1. In Windows PowerShell (admin): `winget install usbipd`
2. Install the **WSL** extension pack in VS Code (or just `Remote - WSL` — included
   in `.vscode/extensions.json`, VS Code will prompt you to install recommended
   extensions when you open this folder).
3. Clone this repo **inside the WSL filesystem** (e.g. `~/projects/self-balancing-robot`),
   not under `/mnt/c/...` — file I/O across the Windows/Linux boundary is much
   slower and PlatformIO's build cache in particular suffers for it.

## 2. Open the repo in VS Code via WSL
```bash
cd ~/projects/self-balancing-robot
code .
```
This launches VS Code in "WSL: Ubuntu" mode automatically (bottom-left green
indicator confirms it). Accept the prompt to install recommended extensions.

## 3. Flashing the ESP32 from WSL
USB devices aren't visible to WSL2 by default — forward them from Windows each
time you plug the board in:
```powershell
# Windows PowerShell, admin
usbipd list                          # find the ESP32's BUSID
usbipd bind --busid <BUSID>          # one-time per device
usbipd attach --wsl --busid <BUSID>  # do this each session
```
Then inside WSL: `ls /dev/ttyUSB*` should show the device.

## 4. Building and flashing with PlatformIO
Open the PlatformIO sidebar icon in VS Code (installed via extensions.json),
or use the integrated terminal:
```bash
cd firmware
pio run                 # build
pio run --target upload # flash
pio device monitor      # serial monitor at 115200 baud
```

## 5. Previewing the simulator
Right-click `simulator/index.html` → **Open with Live Server** (extension
already recommended), or just open the file directly in a browser.

## 6. Git workflow from VS Code
Use the built-in **Source Control** panel (`Ctrl+Shift+G`) for staging/committing,
and GitLens (recommended extension) for inline blame/history. First-time push:
```bash
git init
git add .
git commit -m "Initial commit: docs, firmware scaffold, simulator"
git branch -M main
git remote add origin https://github.com/<your-username>/self-balancing-robot.git
git push -u origin main
```
