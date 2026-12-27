# SimCity 4 decompilation

This project rebuilds `SimCity 4.exe` (version 1.1.641) byte-identically from
decompiled C and C++ source. Every function is rewritten by hand (or by an
agent) until the original compiler, Visual C++ .NET 2003 with the game's
flags, emits the exact bytes of the shipped executable. Then the function is
integrated into the source tree, and the whole executable is rebuilt and
compared after every integration. The repository holds the sources, the
toolchain, and the progress data that the numbers below come from.

## Progress

|  | Bytes | Share | Functions |
| --- | ---: | ---: | ---: |
| **Game code integrated** | 3,409.5 KB of 4,328.3 KB | **78.77%** | 18,631 of 19,562 |
| Game code near or better | 4,005.1 KB | 92.53% | 19,240 |
| Whole executable integrated | 4,920.8 KB of 6,449.9 KB | 76.29% | 33,477 of 35,647 |

"Integrated" counts functions merged into the source tree plus 34.0 KB of exact matches waiting to be merged. "Near" means the rebuilt bytes differ only slightly from the original.

### By region and status

![Function bytes by region and status](docs/img/progress_regions.svg)

| Region | Functions | KB | Integrated | Near or better | Matched, not integrated KB | Near KB | Draft KB | Rough KB | Not started KB | Set aside KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Game code (0x407000-0x864B60) | 19,562 | 4,328.3 | 78.77% | 92.53% | 11.2 | 595.6 | 282.7 | 34.8 | 5.6 | 0.0 |
| Framework incl. Miles (0x864B60-0x9E0000) | 12,346 | 1,495.5 | 75.27% | 88.76% | 20.3 | 201.8 | 139.3 | 26.1 | 0.2 | 2.6 |
| Libraries and runtime (elsewhere) | 3,739 | 626.2 | 61.60% | 64.34% | 2.5 | 17.1 | 7.7 | 197.5 | 18.1 | 0.0 |

### Map of the binary

![Map of the binary](docs/img/progress_map.svg)

Every function of `.text` in address order, as wide as its code and coloured as in the tables above (green integrated, blue near, purple draft, orange rough, grey not started or set aside).

### Game code over time

![Integrated game code bytes over time](docs/img/progress_trend.svg)

Cumulative game-code bytes integrated, by the day each source file last changed (`work/burn/daily.tsv`; the first point is code with no dated source file). Latest: 3,409.5 KB (78.77%); this file is rebuilt by `work/burn/mk.py` and can trail the headline numbers above.

### Where the work is

Game code that is not integrated yet, by status (929.9 KB in all):

| Status | Meaning | Functions | of them >= 1 KB | KB | Share of remaining |
| --- | --- | ---: | ---: | ---: | ---: |
| Matched, not integrated | exact match found; only needs merging | 63 | 1 | 11.2 | 1.20% |
| Near | a few bytes off; usually the cheapest wins | 609 | 200 | 595.6 | 64.05% |
| Draft | compiles, larger differences | 262 | 89 | 282.7 | 30.40% |
| Rough | first pass, structure only | 53 | 10 | 34.8 | 3.75% |
| Not started | no attempt yet | 7 | 2 | 5.6 | 0.60% |

### By function size (game code)

Cells are functions / KB.

| Size | Functions | KB | Integrated % | Integrated | Matched, not integrated | Near | Draft | Rough | Not started |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| < 64 B | 7,458 | 188.1 | 99.62% | 7,405 / 187.1 | 29 / 0.3 | 6 / 0.2 | 3 / 0.1 | 10 / 0.3 | 5 / 0.1 |
| 64-255 B | 7,626 | 1,015.6 | 96.55% | 7,395 / 978.3 | 17 / 2.2 | 153 / 26.0 | 48 / 7.3 | 13 / 1.7 |  |
| 256-1023 B | 3,721 | 1,666.0 | 87.79% | 3,313 / 1,455.8 | 16 / 6.8 | 250 / 125.8 | 122 / 66.3 | 20 / 11.2 |  |
| 1-4 KB | 714 | 1,218.1 | 57.44% | 441 / 697.7 | 1 / 1.9 | 181 / 335.3 | 80 / 160.3 | 10 / 21.6 | 1 / 1.3 |
| > 4 KB | 43 | 240.6 | 33.00% | 14 / 79.4 |  | 19 / 108.3 | 9 / 48.6 |  | 1 / 4.2 |

### Top classes by remaining bytes

Class names come from the Mac build symbols (`work/gx/winmac.tsv`) or from real class names in the Windows symbols; they cover 52.04% of all function bytes, so this is a partial view.

| Class | Functions | KB | Integrated | Remaining KB | Near KB | Draft KB | Rough or not started KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `cSC4NetworkTool` | 106 | 76.4 | 55.99% | 33.6 | 19.3 | 14.3 | 0.0 |
| `cSC4TrafficSimulator` | 54 | 57.1 | 51.30% | 27.8 | 17.5 | 10.3 | 0.0 |
| `cSC4SubBudgetWindow` | 34 | 72.2 | 63.27% | 26.5 | 26.5 | 0.0 | 0.0 |
| `cSTETerrain` | 95 | 40.0 | 53.31% | 18.7 | 14.4 | 4.3 | 0.0 |
| `cSC4ViewInputControlQuery` | 90 | 59.7 | 71.39% | 17.1 | 7.7 | 9.4 | 0.0 |
| `cSTEOverlayManager` | 48 | 20.5 | 21.45% | 16.1 | 5.4 | 10.7 | 0.1 |
| `cSC4Watercraft` | 50 | 34.8 | 54.06% | 16.0 | 13.7 | 2.2 | 0.0 |
| `cSC4Helicopter` | 36 | 29.9 | 46.89% | 15.9 | 13.8 | 2.1 | 0.0 |
| `cSC4ParticlesEffect` | 19 | 21.6 | 30.37% | 15.0 | 15.0 | 0.0 | 0.0 |
| `cSTETerrainView3D` | 59 | 31.3 | 52.93% | 14.7 | 6.6 | 4.2 | 4.0 |
| `cSC4ZoneDeveloper` | 26 | 26.2 | 50.04% | 13.1 | 5.0 | 8.1 | 0.0 |
| `cSC4App` | 52 | 42.4 | 70.90% | 12.3 | 10.4 | 2.0 | 0.0 |
| `cHTMLDocument` | 71 | 25.7 | 54.87% | 11.6 | 11.3 | 0.3 | 0.0 |
| `cSC4WinMapView` | 28 | 20.3 | 45.95% | 11.0 | 4.4 | 6.6 | 0.0 |
| `cSC4ResidentialSimulator` | 88 | 33.7 | 68.30% | 10.7 | 5.0 | 5.7 | 0.0 |
| `cSC4MySim` | 64 | 27.3 | 62.65% | 10.2 | 5.3 | 4.9 | 0.0 |
| `cSC43DRender` | 51 | 25.0 | 62.28% | 9.4 | 4.1 | 5.3 | 0.0 |
| `cRZHTTPClient` | 19 | 14.3 | 35.26% | 9.2 | 2.3 | 0.0 | 6.9 |
| `cSC4Airplane` | 31 | 23.0 | 60.85% | 9.0 | 6.1 | 2.9 | 0.0 |
| `cSC4PathFinder` | 41 | 13.3 | 32.59% | 9.0 | 4.9 | 4.1 | 0.0 |
| `cSC4View3DWin` | 154 | 59.0 | 84.87% | 8.9 | 8.6 | 0.3 | 0.0 |
| `cSC4PlumbingSimulator` | 34 | 18.2 | 51.30% | 8.9 | 8.5 | 0.3 | 0.0 |
| `cSC4ModelBasedParticlesEffect` | 9 | 11.3 | 25.67% | 8.4 | 2.4 | 6.0 | 0.0 |
| `cSC4DispatchVehicleView` | 22 | 13.6 | 39.91% | 8.2 | 0.2 | 8.0 | 0.0 |
| `cGZWinGrid` | 76 | 24.0 | 66.64% | 8.0 | 3.9 | 4.1 | 0.0 |

<sub>Last updated 2026-12-27 (newest date in the progress data).</sub>

## Building

The build runs in a Windows container with the original compilers. See
[docs/setup.md](docs/setup.md) for setup, and for how to check one function.

## Contributing

Pick a function, match it, send it in:

    ./sc4 doctor                       # what this machine still needs (docs/setup.md)
    ./sc4 next                         # a random function from the easiest of a random queue
    ./sc4 check .local/work/<VA>/<VA>.cpp
    ./sc4 submit .local/work/<VA>/<VA>.cpp <VA>

Or point your coding agent at [AGENTS.md](AGENTS.md): it has everything an
agent needs to run that loop on its own. [CONTRIBUTING.md](CONTRIBUTING.md)
explains how work is shared (no claiming, separate submission files, one
integrator). On Windows use `sc4.cmd`.

<sub>The progress section is generated by `tools/mkreadme.py` from
`work/fndb.tsv` and `work/burn/daily.tsv` (`./sc4 readme`). Edit
`docs/README.tpl.md`, not `README.md`.</sub>
