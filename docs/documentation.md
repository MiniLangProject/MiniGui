# Documentation and release checks

The reference is built from `MiniGuiLib/` and `tools/` with
[MiniDoc 0.5.0](https://github.com/MiniLangProject/MiniDoc/releases/tag/v0.5.0).
Use the matching [MiniLang 1.3.49 standard library](https://github.com/MiniLangProject/MiniLangCompilerML/tree/v1.3.49/std).
The compiler itself is only needed to compile applications, run the runtime
tests or package the generators.

## Reproduce the API reference

From a full source checkout on Windows, use PowerShell 7, Git, Python 3.11+
on `PATH` and the GitHub CLI. The example uses a sibling compiler checkout
at `v1.3.49`. Set `MINILANG_ROOT` to the directory containing `std/` if
using an extracted compiler distribution.

```powershell
New-Item -ItemType Directory -Force build | Out-Null
gh release download v0.5.0 -R MiniLangProject/MiniDoc -p MiniDoc-0.5.0-windows-x64.zip -D build
$zip = "build/MiniDoc-0.5.0-windows-x64.zip"
if ((Get-FileHash $zip).Hash -ne "8422bb20e936d2deab4c2959f6e7545b51daeeb8112c531cf600db706a66d527") { throw "Unexpected MiniDoc archive" }
Expand-Archive $zip build/minidoc
$env:MINIDOC_EXE = (Resolve-Path build/minidoc/minidoc.exe).Path
$env:MINILANG_ROOT = (Resolve-Path ../MiniLangCompilerML).Path
./tools/generate_minidoc.ps1 -Target all -Check
```

`-Check` generates fresh HTML and Markdown in a temporary directory, including
graphs, search indexes and manifests. It compares all files with the committed
reference, accepting LF or CRLF line endings. Generation normalizes the
trailing decimal points that the Windows build sometimes prints for integer
graph coordinates and zero complexity averages. On a clean SDK extraction,
`BUILD_INFO.json` provides the API revision. Git history is needed in a source
checkout. Both the SDK and the repository include the generation script.

To update the reference after changing API inputs, first commit the source
changes. MiniDoc reports the last Git revision affecting `MiniGuiLib`, the
generator sources or `minidoc.toml`. Regenerate after rebasing source commits.
Run the following commands and commit the resulting `docs/api` changes.

```powershell
./tools/generate_minidoc.ps1
./tools/generate_minidoc.ps1 -Check
```

Use `-Target windows-x64`, `-Target linux-x64` or `-Target minux-x64` for
a single reference. `-MiniDoc` and `-CompilerRoot` override the environment.
For the same checks from Linux, extract the Linux MiniDoc 0.5.0 archive and
run the Python entry point with the paths to the binary and compiler root.

```sh
python3 tools/api_docs.py --minidoc "$MINIDOC_EXE" --compiler-root "$MINILANG_ROOT" --target all --check
```

## What the checks measure

- MiniDoc preprocesses every project source separately for each platform.
  Cross-target documentation runs do not execute the target binaries.
  The runtime, CLI and all Modern modules are included, even outside the
  entry point's import graph. The 0.7.1 reference covers 36 files.
- Keep `//!` file summaries and `///` declaration comments next to their
  declarations. Describe each parameter with `@param`. Use `@returns` for
  typed results and describe dynamic results in the body. Explain ownership,
  errors and units when relevant.
- The [configuration](../minidoc.toml) includes implementation details.
  New implementation helpers carry an “Internal helper” summary and native
  bindings use the `Native ABI` group. MiniDoc omits `@internal` declarations
  from its coverage calculation even when it renders them. Preserve the
  existing public measurement scope when adding documentation.
- `Metrics.md` must report a nonempty numerator equal to the denominator.
  `Files.md` must list all project sources. `--strict` rejects warnings.
  External dependencies, examples, tests and native C/C++ sources are
  outside the API metric.
- The [workflow](https://github.com/MiniLangProject/MiniGui/actions/workflows/docs.yml)
  runs a separate strict diagnostics pass, compares the full output, then
  checks links and search destinations. Only verified main builds deploy
  the landing page, screenshots and HTML references to
  [GitHub Pages](https://minilangproject.github.io/MiniGui/).

For a local web preview from a checkout, use a fresh output directory.
Serving over HTTP enables the search index in browsers that block local
file requests.

```sh
python -B tools/build_pages.py build/site
python -m http.server 8000 --bind 127.0.0.1 --directory build/site
```

## Test the runtime

Run from the source checkout. The full Windows regression suite requires the
sibling Python compiler, Python 3.14 and the Windows native build tools. It
runs the packaging check as well. See [platform dependencies](platforms.md)
and [presentation tests](PRESENTATION.md#working-example-and-reproduction).

```powershell
$mlc = (Resolve-Path ../MiniLangCompilerML/build/mlc_win64.exe).Path
./tests/presentation/run.ps1 -Compiler $mlc -StandardLibrary $env:MINILANG_ROOT
./tests/minigui/run_minigui_tests.ps1 -SelfCompiler $mlc
./tests/minigui/run_cross_platform_tests.ps1 -LinuxDistro Ubuntu
```

On Linux, set `MLC` to a native compiler executable and `MINILANG_STD` to
the directory containing `std/`. The GTK suite uses Xvfb.

```sh
bash tests/presentation/run.sh
bash tests/minigui/run_linux_tests.sh "$MLC"
```

The [Linux screenshot](images/presentation-linux.png) shows the presentation
example after the F5 shortcut under Xvfb. The [MinUX screenshot](images/presentation-minux.png)
shows its initial client frame captured from the MinUX desktop protocol in a
guest. The [chart gallery](images/charts.png) renders the SVG from
`tests/presentation/chart_gallery.ml2`. These captures illustrate particular
states. Test the desktop integration separately on the intended systems.

## Prepare the SDK

From the repository on Windows, build all native bridges with the
[platform prerequisites](platforms.md#native-dependencies). This example
uses an Ubuntu WSL distribution and a MinUX SDK at `../../MinUX`.
Set `$mlc` and `MINIDOC_EXE` as above.

```powershell
./native/windows/build.ps1
wsl.exe -d Ubuntu --exec bash native/linux/build.sh
wsl.exe -d Ubuntu --exec python3 -B tools/build_minux_native.py --minux-root ../../MinUX
./tools/package-release.ps1 -Compiler $mlc -IncludeLinux -IncludeMinux
Get-FileHash dist/MiniGui-0.7.1.zip -Algorithm SHA256
Get-Content dist/MiniGui-0.7.1.zip.sha256
```

The packaging script checks all three references against the compiler's
standard library before replacing its output. Verify the digest, unpack into
a fresh directory, check the native file hashes in `BUILD_INFO.json` and
run the [quick start](../README.md#run-your-first-window). The archive
includes the presentation tests and the client-area comparison utility.
Full source regression runners and the packaging script live in the repository.

Before publication, review `VERSION`, release notes and the changelog.
Creating a release tag and uploading the assets are separate publication steps.
