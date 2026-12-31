

![Banner](images/readme_banner.png)

**Pokétch** is an electronic device featured in classic Nintendo DS games [**Pokémon Platinum**](https://en.wikipedia.org/wiki/Pok%C3%A9mon_Platinum), Diamond and Pearl.

**PokétchCore** is a platform-agnostic runtime designed to run the original **Pokétch** System outside of its native Nintendo DS environment.

## What's inside?
- `./src/poketch` - source code of Pokétch System, taken from [pret/pokeplatinum](https://github.com/pret/pokeplatinum/tree/main) decompilation project
- `./src/platinum` - provides core and game features required to run the System
- `./src/nitro` - provides DS-specific hardware features required to run the System
- `./src/rocket` - a lightweight software renderer for DS-style 2D graphics
- `./src/nitroblaster` - a sound engine for sequence-based SFX
- `./src/runtime.c` - runtime entry point providing `Runtime_Init()` and `Runtime_Update()`
- `./tests` - test application targeting windows

## What's working?
- Working 32-bit MinGW Windows build
- The System boots and loads all 25 apps without crashing
- All apps work as intended
- BG rendering works
- Sprite rendering works
- Animations work
- Touchscreen works
- Sound works

## What's not working?
- Pokémon Cries are not implemented yet
- Possibly has some memory leaks
- Some features are still partially stubbed
- Public API for providing mock game data is TBD
- Asset loading still relies on legacy nitro code and packaging
- Asset loading is only working on 32-bit builds
- BG renderer is missing mosaic support (though it's barely used anyway)
- Not yet tested on platforms other than Windows


## How to build?
The project uses CMake. Configure and build it using your preferred CMake workflow.

At this moment only 32-bit MinGW Windows builds are supported.

## Q/A

- **Q: Is the Pokétch System vanilla?** A: Mostly yes! As a proof-of-concept, I've kept the `./system` completely untouched (aside from a small UAF fix in `d4b3b5b`) until commit `74bcfff`, which produces a mostly feature-complete windows build. After that commit I started editing the `./system` too, mostly for code cleanup and refactoring, but there were no serious feature-breaking changes.


## Thanks to
- [pret](https://github.com/pret) - Pokémon Platinum decompilation
- [ntrtwl](https://github.com/ntrtwl) - NitroSDK and NitroSystem decompilation
