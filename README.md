# Kronos-Engine

# Installation
In Linux distributions you can open your terminal and execute the commands below.(every distrubution may need some change for the package manager and permission)

you will need the gcc compilation suite, using Linux distro you can use:
Debian:<br>
  <code>sudo apt install build-essential</code>
  
this will download the basic suit in order to build the project

Also install:<br>
  <code>sudo apt install scons</code>

if you are using Linux distrubution you can install the following packages with the command below:
Debian:<br>
  <code>sudo apt install libglfw3-dev libglfw3 libassimp-dev libstb-dev libstb0 libglm-dev</code>
 
<h2>imgui</h2>
you will need to download imgui from the github source yourself and add it in the dependency folder, rename the folder to imgui or the build system won't be able to find the dependency

will use git submodule in the future to automatically download the dependencies

The same libraries can be found in windows using MSYS. Using visual studio is not supported by default, although the setup is not difficult.

# Compilation
In order to compile, you will need SCons in order to build from the SConstruct

For compilation you will need certain libraries in order to work:
1) <a href=https://www.glfw.org/>GLFW</a>
2) <a href=https://github.com/assimp/assimp>Assimp</a>
3) <a href=https://github.com/nothings/stb>stb</a>
4) <a href=https://github.com/g-truc/glm>GLM</a>
5) <a href=https://github.com/ocornut/imgui>imgui</a>

Working on some futures in order to reduce needed libraries to link.

In order to build the project after installing all the necessary libraries, you must run the following command:<br>
  <code>scons</code>

# Build type
for the <code> --build="value" </code> option you can use the following:
<li>prod - for release build</li>
<li>size - for optimizing size build</li>
<li>ex-size - for extreme size optimazation build</li>
<li>fast - for optimized build, using O3 optimazation set</li>
<li>ex-fast - for extreme optimazation build, using Ofast optimazation set</li>

By default it will build in debug mode.

# Linker
for the <code> --linker="value" </code> option you can choose the following:
<li>mold - use the mold linker</li>
<li>lld - use clang's lld linker</li>
<li>gold - use gcc's gold linker</li>

by default it uses the gcc bfd linker.

# Compiler
for the <code> --compiler="value" </code> option you can choose the following:
<li>clang - use the clang compiler</li>

by default it uses the gcc compiler.

# Additional Options
Use the <code> --strict </code> to tread all warnings as errors.
Use the <code> --asm </code> to export the assembly code (needs additional setup for proper use).


If you need to use multiple jobs to build the project then add the following argument:
<code>scons -jn</code>
Example to run on 8 seperated threads:
<code>scons -j8</code>

change the number of jobs you need to build faster

# Build command example
<code> scons -j8 --compiler=clang --linker=lld --strict </code>

After build you will find the executable in the build directory, each build type has as a prefix it's own directory, by example: for --build=prod it creates a directory with the name of build_production, for debug it's named build_debug.<br>

# Optional
You can generate documentation for the project using doxygen:<br>
Debian:<br>
  <code>sudo apt install doxygen</code><br>
  to execute:<br>
  <code>doxygen doxygen-config</code><br>

you can find the generated html in: DOCS/html/index.html of the project directory.
