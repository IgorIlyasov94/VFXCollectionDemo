# Scenes:
1. Lux
   - Videos:
     - [Youtube](https://youtu.be/lSkk2uAjdrc)
     - [Rutube](https://rutube.ru/video/e41acf59de59c13a7cbe326c16503031/)
     - [Google Disc link](https://drive.google.com/file/d/1vL5Pkqf78buZF3NNQJAeUb32qu0VyzOc/view?usp=sharing)
   - Features:
     - Vegetation & Terrain Systems
     - GPU Particle System
     - Volumetric Fog
     - PBR Lighting
     - Particle Light Sources
2. Whiteroom
   - Videos:
     - [Youtube](https://youtu.be/twZF7KL1O94)
     - [Rutube](https://rutube.ru/video/08fae74b128067984bc881a7ee7b7727/)
     - [Google Disc link](https://drive.google.com/file/d/1wHBU2VyU6wD8iJvzxDWZxKd_AqOue1eP/view?usp=sharing)
   - Features:
     - Full render scene on Raytracing Shader
     - FSR 3.1.1
3. Coming soon...

# Control:
1. SPACE - Switch to next scene
2. ALT+ENTER - Switch window/fullscreen mode

# Release build:
[VFXCollectionDemo.zip](https://drive.google.com/file/d/1OEseBouZJr3duPA14qVO1PDtwTo-0jP_/view?usp=sharing)

# Building from source:
1. Requirements
   - Windows 10/11 x64
   - Visual Studio 2022 with the "Desktop development with C++" workload, MSVC v143, Windows SDK and the "C++ ATL for latest v143 build tools" component
   - GPU with Direct3D 12 feature level 12_0 and Shader Model 6.5; the Whiteroom scene requires DXR (hardware raytracing)
2. Get the sources
   - Clone the repository.
3. Build
   - Open `VFXCollectionDemo/VFXCollectionDemo.sln`.
   - Select `Debug` or `Release` and the `x64` platform, then build the solution.
4. Run
   - Start from Visual Studio: the working directory is the project folder, which contains `Resources` and the required DLLs.
   - To run the executable from another folder, place `Resources`, `dxcompiler.dll`, `dxil.dll` and `amd_fidelityfx_dx12.dll` next to it.
   - The first launch is slower because shaders are compiled and cached in `*.hlslCACHE` files.
   - The Debug build enables the Direct3D 12 debug layer, which requires the Windows "Graphics Tools" optional feature.
