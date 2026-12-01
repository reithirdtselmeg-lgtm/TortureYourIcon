# TORTURE YOUR ICON! (v1.1.0)

Geode mod for Geometry Dash (Android64). Full source rewrite with every feature from the original about.md implemented.

## Build (no PC setup needed)
1. Create a new GitHub repo and upload everything in this folder (keep the `.github` folder).
2. Open the **Actions** tab and run **Build Mod** (it also runs on every push).
3. When it finishes, download the **Build Output** artifact and take the `.geode` file.
4. Put the `.geode` into your Geode mods folder on the phone and restart GD.

## Local build
Install Geode CLI + SDK + Android NDK, then:
`geode build --platform android64`
