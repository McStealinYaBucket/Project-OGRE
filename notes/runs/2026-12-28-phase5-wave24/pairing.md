# Wave 24a: pairing by body and references (2026-12-27, late)

`tools/ida/pair_bodies.py` pairs functions no name can pair. Its rows are `reccmp/<t>-bodies.csv`, one more data source in reccmp-project.yml.

| | before | after |
|---|---|---|
| PLAYER progress / functions at 100% | 28.89% / 10,635 | **42.93% / 15,908** |
| STUDIO progress / functions at 100% | 26.27% / 9,999 | **39.03% / 15,066** |

- **No function that was at 100% is lost in PLAYER.** The gain is code our source already compiled: dynamic initializers (`??__E`), atexit destructors (`??__F`), and templates that ICF or a static name kept nameless. Every one is still compared by reccmp instruction by instruction; the tool only says which two bodies to compare.
- **Evidence:** the bodies are equal once address operands are taken out, and every reference agrees: strings by content, imports by name, RTTI descriptors and vftables by type name, pointers to strings by the string, functions and globals by their own pair. A pair needs to be the only possibility, or to have strictly more confirmed references than any other from both sides.
- **One rule is weaker, and counts for about 1,310 functions per target.** `boost/system/error_code.hpp` gives each object file its own three initializers (`posix_category`, `errno_ecat`, `native_ecat`), 12 bytes each. All copies are the same code, so which of our objects' copy goes with which original is arbitrary (link order); the number paired is the number our build has (438 objects of 530 in PLAYER, 428 of 506 in STUDIO).
- Run it after the `gen_reccmp_csv.py` rounds, on the same link and a `--json` run of it. It needs `<exe>.pdbview.tsv`.
- STUDIO was scored on the 7525899 link; its markers for items added since wait for the next build.
