import shutil
import os

AddOption("--build", dest="build", type="string", nargs=1, action="store", help="Build using debug mode.")
AddOption("--linker", dest="linker", type="string", nargs=1, action="store", help="change linker to link with.")
AddOption("--compiler", dest="compiler", type="string", nargs=1, action="store", help="change compiler to build with.")
AddOption("--asm", dest="asm", action="store_true", help="export assembler instruction (to analyze generated assembly code, only works in debug).")
AddOption("--strict", dest="strict", action="store_true", help="Activate strict mode, compiler will forgive nothing.")

#c and cpp standards
c_std = ["-std=c17"]
cpp_std = ["-std=c++20"]


#Linker Flags
Link_Flags = ["-pthread"]



match(GetOption("build")):
    case "prod":
        #Build path
        Build_Path = "build_production"

        #Dep Flags
        Dep_Flags = ["-O2"]

        #Compiler Flags
        c_CCFlags = [
                "-O2",
                "-Wall",
                "-Wpedantic",
                "-Wextra",
                "-s"]

        #Compiler Flags
        cpp_CCFlags = ""

    case "size":
        Build_Path = "build_size"

        Dep_Flags = ["-Os"]

        c_CCFlags = [
            "-Os",
            "-Wall",
            "-Wpedantic",
            "-Wextra",
            "-s"]

    case "ex-size":
        Build_Path = "build_ex_size"

        Dep_Flags = ["-Oz"]

        c_CCFlags = [
            "-Oz",
            "-Wall",
            "-Wpedantic",
            "-Wextra",
            "-s"]

    case "fast":
        Build_Path = "build_fast"

        Dep_Flags = ["-O3"]

        c_CCFlags = [
            "-O3",
            "-Wall",
            "-Wpedantic",
            "-Wextra",
            "-s"]

    case "ex_fast":
        Build_Path = "build_ex_fast"

        Dep_Flags = ["-Ofast"]

        c_CCFlags = [
            "-Ofast",
            "-Wall",
            "-Wpedantic",
            "-Wextra",
            "-s"]

    case _:
        Build_Path = "build_debug"

        Dep_Flags = [
            "-Og",
            "-g",
            "-ggdb3"]

        c_CCFlags = [
            "-Og",
            "-g",
            "-Wall",
            "-Wpedantic",
            "-Wextra",
            "-ggdb3"]

        if GetOption("asm"):
            c_CCFlags += ["-S", "-fverbose-asm"]


if GetOption("strict"):
    c_CCFlags += ["-Werror", "-pedantic-errors"]


match(GetOption("linker")):
    case "mold":
        Linker = ["-fuse-ld=mold"]

    case "lld":
        Linker = ["-fuse-ld=lld"]

    case "gold":
        Linker = ["-fuse-ld=gold"]

    case _:
        #Linker type
        Linker = ["-fuse-ld=bfd"]


match(GetOption("compiler")):
    case "clang":
        #Compiler for c
        c_Compiler = "clang"
        #Compiler for cpp
        cpp_Compiler = "clang++"

    case _:
        #Compiler for c
        c_Compiler = "gcc"
        #Compiler for cpp
        cpp_Compiler = "g++"

cpp_CCFlags = c_CCFlags

#Dependency Environment build
c_Dep_Env = Environment()
c_Dep_Env["LINKFLAGS"] += Link_Flags + Linker
c_Dep_Env["CC"] = c_Compiler
c_Dep_Env["CXX"] = cpp_Compiler
c_Dep_Env["CCFLAGS"] = Dep_Flags + c_std

cpp_Dep_Env = c_Dep_Env.Clone()
cpp_Dep_Env["CCFLAGS"] = Dep_Flags + cpp_std

#Kronos Engine Environment build
Kronos_Env = Environment()
Kronos_Env.Tool('compilation_db')
Kronos_Env["LINKFLAGS"] += Link_Flags + Linker
Kronos_Env["CC"] = c_Compiler
Kronos_Env["CXX"] = cpp_Compiler
Kronos_Env["CCFLAGS"] = cpp_CCFlags + cpp_std

#Build Dependencies
DepObj = SConscript("Dep/SConstruct", exports = ['c_Dep_Env', 'cpp_Dep_Env'])

#Build source code
SourceObj = SConscript("Source/SConstruct", exports = ["Kronos_Env"])

#Link Dependency Objects and Source Objects to KronosEngine executable
Source = [
    DepObj,
    SourceObj]

#Find path of libraries needed to link
LibPath = [
    "Dep/GLFW/Lib"]

#Libraries the executable needs to link
Libs = [
    "dl",
    "X11",
    "wayland-client",
    "GL",
    "glfw3",
    "assimp"]



#Link All
Kronos_Env.Program(Build_Path + "/KronosEngine", Source, LIBS=Libs, LIBPATH=LibPath)

Kronos_Env.CompilationDatabase()

#Copy needed resource for program to access during runtime
if not os.path.exists(Build_Path + "/Resource"):
    shutil.copytree("./Resource", Build_Path + "/Resource")
else:
    shutil.rmtree(Build_Path + "/Resource")
    shutil.copytree("./Resource", Build_Path + "/Resource")
