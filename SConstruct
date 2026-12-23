#!/usr/bin/env python
import os
import sys

from methods import print_error


libname = "inventory_system"
projectdir = "inventory-system"

localEnv = Environment(tools=["default"], PLATFORM="")

# Build profiles can be used to decrease compile times.
# You can either specify "disabled_classes", OR
# explicitly specify "enabled_classes" which disables all other classes.
# Modify the example file as needed and uncomment the line below or
# manually specify the build_profile parameter when running SCons.

# localEnv["build_profile"] = "build_profile.json"

customs = ["custom.py"]
customs = [os.path.abspath(path) for path in customs]

opts = Variables(customs, ARGUMENTS)
opts.Update(localEnv)

Help(opts.GenerateHelpText(localEnv))

env = localEnv.Clone()

if not (os.path.isdir("godot-cpp") and os.listdir("godot-cpp")):
    print_error("""godot-cpp is not available within this folder, as Git submodules haven't been initialized.
Run the following command to download godot-cpp:

    git submodule update --init --recursive""")
    sys.exit(1)

# Oldest Godot version supported by the builds. Newer versions are forward compatible.
if env.get("api_version") is None:
    env["api_version"] = "4.5"

env = SConscript("godot-cpp/SConstruct", {"env": env, "customs": customs})

env.Append(CPPPATH=["src/"])
sources = [
    Glob('src/*.cpp'),
    Glob('src/base/*.cpp'),
    Glob('src/constraints/*.cpp'),
    Glob('src/core/*.cpp'),
    Glob('src/craft/*.cpp'),
    ]

if env["target"] in ["editor"]:
    sources.append(Glob('src/editor/*.cpp'))
if env["target"] in ["editor", "template_debug"]:
    try:
        doc_data = env.GodotCPPDocData("src/gen/doc_data.gen.cpp", source=Glob("doc_classes/*.xml"))
        sources.append(doc_data)
    except AttributeError:
        print("Not including class reference as we're targeting a pre-4.3 baseline.")

# .dev doesn't inhibit compatibility, so we don't need to key it.
# .universal just means "compatible with all relevant arches" so we don't need to key it.
suffix = env['suffix'].replace(".dev", "").replace(".universal", "")
lib_filename = "{}{}{}{}".format(env.subst('$SHLIBPREFIX'), libname, suffix, env.subst('$SHLIBSUFFIX'))

libraryfile = "bin/{}/{}".format(env["platform"], lib_filename)
library = env.SharedLibrary(
    libraryfile,
    source=sources,
)

copy = env.Install("{}/addons/{}/bin/{}/".format(projectdir, projectdir, env["platform"]), library)

default_args = [library, copy]
Default(*default_args)
