# P1Change

## Overview
P1Change is a RedCore module for **New Super Mario Bros. U** allows changing P1's character to:
- Mario
- Luigi
- Yellow Toad
- Blue Toad

Also allows for:
- P2-4 to select Mario
- P1 to change characters in the Number of Players Menu*
- Saving and Loading per-player data

\* - WIP. Functionally works as intended, but visual bugs due to layout issues

## Roadmap
- Allow accessing Number of Players Menu from Gamepad
- Officially support NSLU
- Allow support for selecting Nabbit & Mario in NSMBU and NSLU respectively


## Compiling
Install [Tachyon](https://github.com/Zenith-Team/Tachyon) (requires [Node.js](https://nodejs.org/) v24+)
```yml
npm i -g --allow-remote=root https://github.com/Zenith-Team/Tachyon/releases/latest/download/tachyon.tgz
```
Build and run the project for your region (example with `US`)
```rb
tachyon pm install
tachyon compile US
tachyon launch US
```


## Credits
- [Swift](https://github.com/Swiftshine)
- The wonderful people over at [Zenith](https://discord.com/invite/PXM34tKQNj)
