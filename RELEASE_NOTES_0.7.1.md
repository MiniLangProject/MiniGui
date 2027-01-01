# MiniGui 0.7.1

Documentation and quality update for Windows, Linux and MinUX x64.
The SDK uses MiniLang 1.3.49 and MiniDoc 0.5.0. No migration of MSON files
or application code is required.

## What's included

- Structured documentation for the MSON generator, classic runtime and
  Modern modules, including native interfaces. Browse the
  [online reference](https://minilangproject.github.io/MiniGui/) or open
  `docs/api/html/index.html`, `docs/api/linux/html/index.html` or
  `docs/api/minux/html/index.html` offline.
- Updated [quick start](README.md), [MSON reference](docs/mson-reference.md)
  and [deployment guide](docs/platforms.md), with Linux and MinUX captures
  and an SVG chart example.
- Strict checks of the input inventory, coverage and generated files before
  packaging. The CI workflow checks pull requests and publishes the HTML
  from main after verification.
- SVG chart tooltips reserve extra horizontal space for bold titles.
  The chart gallery tests the width of the recorded tooltip.

## MiniDoc verification

| Target | Documented / total | Coverage | Warnings |
| --- | ---: | ---: | ---: |
| [Windows x64](docs/api/markdown/Metrics.md) | 5,339 / 5,339 | 100% | 0 |
| [Linux x64](docs/api/linux/markdown/Metrics.md) | 4,267 / 4,267 | 100% | 0 |
| [MinUX x64](docs/api/minux/markdown/Metrics.md) | 4,128 / 4,128 | 100% | 0 |

Counts cover all 36 MiniLang files in `MiniGuiLib` and `tools`, including
modules outside the CLI import graph. The three views overlap. Coverage
measures API documentation and does not imply runtime test coverage.

## Deployment

Verify `MiniGui-0.7.1.zip` against its adjacent SHA-256 file. Extract it,
choose the host generator under `tools` and provide a compiler and matching
standard library. On Linux, grant execute permission with `chmod +x tools/minigui`.
For MinUX, install `build/native/minux-x64/libminigui_minux.so` under `/lib`
and keep both font notices. The one-window limit, in-window dialogs and
window-local clipboard still apply.
