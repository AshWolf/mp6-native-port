"""Mario Party 7 modules built from the MP7 decomp (local mod, starlit-src/mp7).

They use MP6 headers ("common" flavor): MP7's engine is MP6's, slightly extended. Each dir under
mp7/rel is one REL namespace ("mp7" + first 4 chars), compiled through its module.c.
"""
import os

import native_namespace

NATIVE_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MODULES = ("m778Dll",)
# The build passes -w, which would hide a call to a function MP6 does not have.
REL_FLAGS = ["-D_FDLIBM_H", "-include", "math.h", "-Werror=implicit-function-declaration"]


def units():
    out = []
    for module in MODULES:
        mod_dir = os.path.join(NATIVE_ROOT, "mp7", "rel", module)
        sources = [os.path.join(mod_dir, f) for f in ("main.c", "module.c")]
        flags = native_namespace.namespace_flags(sources, "mp7" + module[:4], extra_names=("ObjectSetup",)) + REL_FLAGS
        out.append((os.path.join(mod_dir, "module.c"), flags, f"mp7_{module}_module.o", "common"))
    return out
