

![Banner](images/readme_banner.png)

**Pokétch** is an electronic device featured in classic Nintendo DS games [**Pokémon Platinum**](https://en.wikipedia.org/wiki/Pok%C3%A9mon_Platinum), Diamond and Pearl.

**PokétchCore** is a platform-agnostic runtime designed to run the original **Pokétch** System outside of its native Nintendo DS environment.

## What's inside?
- `./system` - source code of Pokétch System, taken from [pret/pokeplatinum](https://github.com/pret/pokeplatinum/tree/main) decompilation project
- `./runtime/platinum` - provides core and game features required to run the System
- `./runtime/nitro` - provides DS-specific hardware features required to run the System
- `./runtime/core` - main runtime, featuring a lightweight renderer and a sound effect engine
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
- Asset loading is only working on 32-bit builds
- BG renderer is missing mosaic support (though it's barely used anyway)
- Not yet tested on platforms other than Windows


## How to build?
The project uses CMake. Configure and build it using your preferred CMake workflow.

At this moment only 32-bit MinGW Windows builds are supported.

## Q/A

- **Q: Is the Pokétch System vanilla?** A: Mostly! Commit `74bcfff` runs an almost completely unmodified copy of `./system` from `pret/pokeplatinum`, with one exception: `d4b3b5b`, that fixes a Use-After-Free error present in all apps. After this commit I will start editing the `./system`, mostly for code cleanup and refactoring, but nothing too serious.


## Thanks to
- [pret](https://github.com/pret) - Pokémon Platinum decompilation
- [ntrtwl](https://github.com/ntrtwl) - NitroSDK and NitroSystem decompilation
