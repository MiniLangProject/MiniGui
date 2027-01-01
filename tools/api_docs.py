# Copyright 2027 MiniLang Project
# SPDX-License-Identifier: Apache-2.0
"""Generate and verify all MiniGui API references with the same stable paths."""
import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
INPUTS = ("MiniGuiLib", "tools")
TARGETS = {"windows-x64": "", "linux-x64": "linux", "minux-x64": "minux"}
VERSION = "0.5.0"


def revision():
    # Keep the build identifier pinned to the last change to the API inputs, also after
    # committing generated files. SDK archives carry this revision separately.
    info = ROOT / "BUILD_INFO.json"
    if info.is_file():
        value = json.loads(info.read_text(encoding="utf-8-sig"))["apiRevision"]
    else:
        value = subprocess.check_output(
            ["git", "log", "-1", "--format=%H", "--", "minidoc.toml",
             "MiniGuiLib", "tools/*.ml", "tools/*.ml2"], cwd=ROOT, text=True
        ).strip()
    if not re.fullmatch("[a-f0-9]{40}", value):
        raise SystemExit("Cannot identify the API source revision.")
    return value


def stage(project, compiler):
    # MiniDoc records import paths. Use a fixed relative layout on every host.
    library = compiler / "std"
    if not library.is_dir():
        raise SystemExit(f"Missing standard library: {library}")
    shutil.copytree(library, project.parent / "MiniLangCompilerML/std")
    project.mkdir()
    shutil.copyfile(ROOT / "minidoc.toml", project / "minidoc.toml")
    sources = set()
    for folder in INPUTS:
        for path in (ROOT / folder).rglob("*"):
            if path.suffix not in (".ml", ".ml2") or not path.is_file():
                continue
            relative = path.relative_to(ROOT)
            if set(relative.parts) & {"build", "dist"} or relative.parts[:2] == ("tools", "tmp"):
                continue
            sources.add(relative.as_posix())
            (project / relative.parent).mkdir(parents=True, exist_ok=True)
            shutil.copyfile(path, project / relative)
    return sources


def generate(project, tool, target, sources, commit):
    out = Path("docs/api") / TARGETS[target]
    subprocess.run([tool, "--config", "minidoc.toml", "--target", target,
                    "-I", "../MiniLangCompilerML", "--strict", "--revision", commit,
                    "--html-out", (out / "html").as_posix(),
                    "--md-out", (out / "markdown").as_posix()], cwd=project, check=True)
    md = project / out / "markdown"
    files = (md / "Files.md").read_text(encoding="utf-8")
    measured = set(re.findall(r"^\| \[([^]]+)\]\(File-", files, re.MULTILINE))
    if sources != measured:
        raise SystemExit(f"{target}: source inventory mismatch: {sorted(sources ^ measured)}")
    metrics = (md / "Metrics.md").read_text(encoding="utf-8")
    match = re.search(r"^\| Overall \| (\d+) \| (\d+) \| 100% \|$", metrics, re.MULTILINE)
    if not match or int(match[1]) == 0 or match[1] != match[2]:
        raise SystemExit(f"{target}: incomplete documentation. See Metrics.md.")
    print(f"{target}: {match[1]}/{match[2]} items across {len(sources)} sources", flush=True)
    return [out / "html", out / "markdown"]


def contents(path):
    return {f.relative_to(path): f.read_bytes().replace(b"\r\n", b"\n")
            for f in path.rglob("*") if f.is_file()}


def canonicalize(files):
    # MiniDoc 0.5.0 on Windows sometimes prints integral SVG coordinates as
    # "491." and zero mean complexity as "0.". Linux prints "491" and "0".
    for path, data in files.items():
        if path.match("assets/graph-*.svg"):
            files[path] = re.sub(rb'(?<=\d)\.(?=[ ,"])', b"", data)
        elif path.name in ("Metrics.md", "metrics.html"):
            files[path] = data.replace(b"0 / 0. / 0", b"0 / 0 / 0")


def sync(project, output, check):
    destination = ROOT / output
    new = contents(project / output)
    canonicalize(new)
    old = contents(destination)
    if not new or Path(".minidoc-output") not in new:
        raise SystemExit(f"Missing generated files under {output}")
    changed = {p for p in new.keys() | old.keys() if new.get(p) != old.get(p)}
    if check:
        return [output / p for p in sorted(changed)]
    # Only retire files from MiniDoc's previous output manifest.
    managed = set(old.get(Path(".minidoc-output"), b"").decode("utf-8").splitlines())
    for path in old.keys() - new.keys():
        if path.as_posix() in managed:
            (destination / path).unlink()
        else:
            raise SystemExit(f"Unmanaged file in API reference: {destination / path}")
    for path, data in new.items():
        dest = destination / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes(data)
    return []


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--minidoc", required=True, type=Path)
    parser.add_argument("--compiler-root", required=True, type=Path)
    parser.add_argument("--target", choices=["all", *TARGETS], default="all")
    parser.add_argument("--check", action="store_true", help="compare without updating files")
    args = parser.parse_args()
    tool = args.minidoc.resolve(strict=True)
    help_text = subprocess.check_output([tool, "--help"], text=True, stderr=subprocess.STDOUT)
    if not help_text.startswith(f"MiniDoc {VERSION} "):
        raise SystemExit(f"MiniDoc {VERSION} required, found {help_text.splitlines()[0]}")
    targets = TARGETS if args.target == "all" else [args.target]
    with TemporaryDirectory(prefix="minigui-api-") as temp:
        project = Path(temp) / "MiniGui"
        sources = stage(project, args.compiler_root)
        commit = revision()
        outputs = []
        for target in targets:
            outputs.extend(generate(project, tool, target, sources, commit))
        changed = [p for output in outputs for p in sync(project, output, args.check)]
        if changed:
            raise SystemExit(f"{len(changed)} missing, stale or unexpected files. "
                             "Regenerate with MiniDoc 0.5.0 and MiniLang 1.3.49.\n"
                             + "\n".join(map(str, changed[:12])))


if __name__ == "__main__":
    main()
