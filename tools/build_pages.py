# Copyright 2027 MiniLang Project
# SPDX-License-Identifier: Apache-2.0
"""Assemble the public subset of the SDK and verify links and search results."""
from html import unescape
import json
import os
from pathlib import Path
import re
import shutil
import sys
from urllib.parse import urlsplit

from api_docs import ROOT, TARGETS

DOCS = ROOT / "docs"


def verify(site):
    anchors = {}
    links = []
    for page in site.rglob("*.html"):
        data = page.read_text(encoding="utf-8")
        anchors[page] = set(re.findall(r' id="([^"]+)"', data))
        links.extend((page, unescape(link)) for link in re.findall(r'(?:href|src)="([^"]+)"', data))
    for index in site.rglob("search-index.json"):
        entries = json.loads(index.read_text(encoding="utf-8"))
        if not entries:
            raise SystemExit(f"Empty search index: {index}")
        links.extend((index, item["url"]) for item in entries)
        print(f"{index.relative_to(site)}: {len(entries)} entries")
    files = set(site.rglob("*"))
    for source, url in links:
        link = urlsplit(url)
        if link.scheme or link.netloc:
            continue
        target = Path(os.path.normpath(source.parent / link.path)) if link.path else source
        if target not in files or (link.fragment and link.fragment not in anchors.get(target, ())):
            raise SystemExit(f"Broken link from {source}: {url}")
    print(f"Checked {len(anchors)} HTML pages and their search indexes.")


def build(site):
    site.mkdir(parents=True, exist_ok=False)
    shutil.copyfile(DOCS / "index.html", site / "index.html")
    (site / "images").mkdir()
    for image in ("presentation-linux.png", "presentation-minux.png"):
        shutil.copyfile(DOCS / "images" / image, site / "images" / image)
    for target, folder in TARGETS.items():
        name = {"windows-x64": "Windows", "linux-x64": "Linux", "minux-x64": "MinUX"}[target]
        relative = Path("api") / folder / "html"
        dest = site / relative
        shutil.copytree(DOCS / relative, dest, ignore=shutil.ignore_patterns(".minidoc-output"))
        home = "../" * len(relative.parts) + "index.html#api"
        # Add a route back to the target picker without changing the SDK output.
        for page in dest.glob("*.html"):
            markup = page.read_text(encoding="utf-8")
            markup = markup.replace('href="index.html">MiniGui</a><nav>',
                                    f'href="index.html">{name}</a><nav><a href="{home}">Targets</a>')
            page.write_text(markup, encoding="utf-8")
        if not (dest / "search-index.json").is_file():
            raise SystemExit(f"Missing search index for {name}")
    verify(site)


if __name__ == "__main__":
    build(Path(sys.argv[1]).resolve())
