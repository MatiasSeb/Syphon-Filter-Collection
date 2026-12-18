"""Revisa que el paquete traiga todas las fuentes que psxrecomp le pide a CMake.

El instalador del jugador corre cmake sobre psxrecomp/runtime/runtime.cmake. Si ese
archivo nombra una fuente que no viene en el zip, la instalación falla con
"Cannot find source file" (issue #1, v0.3.0 y v0.3.1: faltaba hd_texture_dump.cpp,
que crea nuestro parche y que `git ls-files` no veía).

    python tools/check_package.py dist/SyphonFilterCollection/psxrecomp

Sale con código 1 y la lista de lo que falta si algo no está.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

# ${PSXRECOMP_ROOT}/ruta/archivo.ext, solo fuentes y cabeceras.
SOURCE_REF = re.compile(
    r"\$\{PSXRECOMP_ROOT\}/([A-Za-z0-9_./+-]+\.(?:c|cc|cpp|cxx|h|hh|hpp|inl|S|s|rc))\b"
)
CMAKE_FILES = ("runtime/runtime.cmake",)


def referenced_sources(root: Path) -> set[str]:
    refs: set[str] = set()
    for rel in CMAKE_FILES:
        text = (root / rel).read_text(encoding="utf-8", errors="replace")
        refs.update(SOURCE_REF.findall(text))
    return refs


def missing_sources(root: Path) -> list[str]:
    return sorted(r for r in referenced_sources(root) if not (root / r).is_file())


def main(argv: list[str]) -> int:
    if len(argv) != 2:
        print(__doc__.strip().splitlines()[0])
        print("uso: check_package.py <carpeta psxrecomp del paquete>")
        return 2
    root = Path(argv[1])
    for rel in CMAKE_FILES:
        if not (root / rel).is_file():
            print(f"!! falta {rel} en {root}")
            return 1
    refs = referenced_sources(root)
    missing = missing_sources(root)
    if missing:
        print("!! fuentes que runtime.cmake pide y que no vienen en el paquete:")
        for m in missing:
            print(f"   psxrecomp/{m}")
        return 1
    print(f"fuentes de psxrecomp: {len(refs)} nombradas en CMake, todas en el paquete")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
