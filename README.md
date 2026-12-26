# Destruction

![Destruction loader interface on Windows](docs/preview.jpg)

Pin a game card and watch it swap places with the first card. Destruction is a standalone Dear ImGui interface with six illustrated cards, a product browser and a small video player.

## Try it

- Choose **Launch**, then try a pin on one of the first three cards.
- Open a product and play a silent preview. **Space** pauses or resumes playback, **F** toggles the large view and **Esc** returns to the previous screen.
- Select **Confirm local preview** to try the animated progress indicator.
- **Insert** hides or restores the interface. **Alt+F4** closes it.

Use fictional input only. Sign-in and launch actions are simulated locally. The interface runs offline and does not connect to games or change other processes.

## Build on Windows

Install **Visual Studio 2026** with **Desktop development with C++**, the x64 MSVC toolchain and a Windows SDK. Open [Destruction.sln](Destruction.sln), select **Release | x64** and press **Ctrl+F5**.

Keep the [data folder](framework/data) with the source. The build embeds its fonts, shaders and other resources in `bin/Release/Destruction.exe` so the executable can run on its own.

From PowerShell, run `.\build.ps1 -Test` in the repository root to build and run four offline tests of 3,000 frames each.

## Inside the project

- [Interface](framework/gui.cpp), [headers](framework/headers) and [widgets](framework/widgets) contain the screen logic and controls.
- [Library](framework/helpers/library.cpp) and [player](framework/helpers/player.cpp) handle the product cards and playback controls.
- [Review playback](framework/helpers/review.cpp) uses three embedded, silent animation loops. [Product settings](framework/settings/products.hpp) supply the sample data.
- [Entry point](framework/main.cpp), [Win32 host](framework/helpers/host.cpp) and [DirectX 11 renderer](framework/helpers/gpu.cpp) run the application.
- [Visual Studio project](framework/Destruction.vcxproj) uses [Project.props](framework/settings/Project.props) for the build paths. [Playback scripts](framework/tests) exercise the UI.

## Credits

Code Engine recreated the interface shown in [Past Owl’s Destruction showcase](https://www.youtube.com/watch?v=qT_wyfmN3Jk). The hangar, lantern gate and dune loops were rendered for this implementation. The game illustrations and cutouts belong to their respective owners. This project grants no redistribution rights for third-party artwork.

[Dear ImGui](thirdparty/imgui/LICENSE.txt) uses the MIT license. [Inter](framework/data/fonts/Inter-OFL.txt) uses the SIL Open Font License. Original designs and trademarks belong to their respective owners.
