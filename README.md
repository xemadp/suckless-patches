# suckless-patches

Patches for the [suckless](https://suckless.org/) suite, organized by program.

## st (simple terminal)

[Bidirectional text for st 0.9.3](st/) adds Persian and Arabic letter joining
and right-to-left rendering with FriBidi. Set `arabicfont` in `config.h`
to choose a separate Persian and Arabic font. The terminal keeps text in logical
order for copying.

See the [build and test instructions](st/README.md) for dependencies,
examples and limitations. Each patch targets the listed upstream release.
