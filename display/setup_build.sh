#!/bin/bash

mkdir build
cd build
git clone https://github.com/raspberrypi/pico-sdk.git
cd pico-sdk
git submodule update --init
cd ..
cmake .. -DPICO_SDK_PATH=$(pwd)/pico-sdk