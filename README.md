# A beginner's way to Vulkan

Tutorial used: [OGLDEV](https://www.youtube.com/playlist?list=PLA0dXqQjCx0RntJy1pqje9uHRF1Z5vZgA)

Probably like my 3rd or 4th time trying to learn vulkan, I am well determined this time!
Thanks to all the people with the free resources out there to learn, it helps, it really does, especiall for someone who can barely read documentation without a headache

## Cloning the project
```
git clone --recursive https://github.com/SavvyNotFound/Nutty.git
```

## Building

Goto the cloned folder
```
cd Nutty
```

### Linux / Mac (requires bash or sth)
```sh
./scripts/Linux-Generate.sh
```

### Windows (Untested)
```bat
\scripts\Win-Generate.bat
```
(Or you can manually double click the `.bat` file within scripts folder)

### Manually
Replace ##BUILD-TYPE## with the version you want, `DEBUG`, `RELEASE`, or `DIST`(Untested as of right now)
```sh
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=##BUILD-TYPE##
```

## Compiling
From project root, run:
Argument in [] are optional.
```sh
cmake --build build [--parallel]
```

# Goals

* Get a proper renderer capable of proper 2D rendering.
* Build a game on the 2D renderer.
* Expand 2D to 3D renderer.
